// Single-pass static index exporter for Driver.exe (PC 1.04).
// Dumps flat JSONL indexes into the output directory without decompiling the full binary:
//   1. functions.jsonl        - all functions + metadata + first bytes
//   2. callgraph.jsonl        - direct call graph (callees & callers per function)
//   3. strings.jsonl          - defined strings + source/assert flags + xrefs
//   4. rtti_vtables.jsonl     - MSVC 32-bit RTTI TypeDescriptors, COLs, ClassHierarchies, vtables, slots, vptr writers
//   5. lua_registrations.jsonl- luaL_register / lua_pushcclosure / lua_setfield sites, luaL_Reg tables, wrapper callees
//   6. engine_offsets.jsonl   - all accesses/offsets off g_Engine (0x00FE7228) and GetEngine (0x0040A690)
//
// Run read-only with -noanalysis via ghidra/run-headless.ps1.
//@category DSF-RE

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.data.DataType;
import ghidra.program.model.lang.OperandType;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.*;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

public class ExportStaticIndex extends GhidraScript {

    private static final long IMAGE_BASE = 0x00400000L;
    private static final long VA_ENGINE_GLOBAL = 0x00FE7228L;
    private static final long VA_GET_ENGINE = 0x0040A690L;
    private static final long VA_LUA_STATE_GLOBAL = 0x0122B498L;
    private static final long VA_LUAL_REGISTER = 0x00602C60L;
    private static final long VA_LUAI_OPENLIB = 0x00601780L;
    private static final long VA_LUA_PUSHCCLOSURE = 0x00601540L;
    private static final long VA_LUA_SETFIELD = 0x005EF6D0L;
    private static final long VA_OPEN_SCRIPT_LOADER = 0x0065A810L;

    private Memory mem;
    private MemoryBlock textBlock;
    private long textStart, textEnd;
    private List<MemoryBlock> dataBlocks = new ArrayList<>();

    private static String esc(String s) {
        if (s == null) return "null";
        StringBuilder sb = new StringBuilder(s.length() + 2);
        sb.append('"');
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '\\': sb.append("\\\\"); break;
                case '"': sb.append("\\\""); break;
                case '\n': sb.append("\\n"); break;
                case '\r': sb.append("\\r"); break;
                case '\t': sb.append("\\t"); break;
                default:
                    if (c < 0x20 || c > 0x7E) sb.append(String.format("\\u%04x", (int) c));
                    else sb.append(c);
            }
        }
        sb.append('"');
        return sb.toString();
    }

    private static String hexVa(long va) {
        return String.format("0x%08X", va & 0xFFFFFFFFL);
    }

    private static String hexRva(long va) {
        return String.format("0x%06X", (va - IMAGE_BASE) & 0xFFFFFFFFL);
    }

    private boolean isCodeVa(long va) {
        return va >= textStart && va < textEnd;
    }

    private boolean isReadableDataVa(long va) {
        for (MemoryBlock b : dataBlocks) {
            long s = b.getStart().getOffset();
            long e = b.getEnd().getOffset();
            if (va >= s && va <= e) return true;
        }
        return false;
    }

    private long readU32(long va) {
        try {
            return mem.getInt(toAddr(va)) & 0xFFFFFFFFL;
        } catch (Exception e) {
            return -1L;
        }
    }

    private int readI32(long va) {
        try {
            return mem.getInt(toAddr(va));
        } catch (Exception e) {
            return 0;
        }
    }

    private String readCString(long va, int maxLen) {
        try {
            if (!isReadableDataVa(va)) return null;
            byte[] buf = new byte[maxLen];
            int got = mem.getBytes(toAddr(va), buf);
            int len = 0;
            while (len < got && buf[len] != 0) {
                int b = buf[len] & 0xFF;
                if (b < 0x09 || (b > 0x0D && b < 0x20) || b > 0x7E) return null;
                len++;
            }
            if (len == 0 || len == got) return null;
            return new String(buf, 0, len, StandardCharsets.US_ASCII);
        } catch (Exception e) {
            return null;
        }
    }

    private String readHexBytes(Address a, int n) {
        try {
            byte[] buf = new byte[n];
            int got = mem.getBytes(a, buf);
            StringBuilder sb = new StringBuilder(got * 2);
            for (int i = 0; i < got; i++) sb.append(String.format("%02X", buf[i] & 0xFF));
            return sb.toString();
        } catch (Exception e) {
            return "";
        }
    }

    private PrintWriter openWriter(File dir, String name) throws IOException {
        return new PrintWriter(new BufferedWriter(
            new OutputStreamWriter(new FileOutputStream(new File(dir, name)), StandardCharsets.UTF_8), 65536));
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File outDir = new File(args.length > 0 ? args[0] : "work/exports");
        outDir.mkdirs();

        mem = currentProgram.getMemory();
        for (MemoryBlock b : mem.getBlocks()) {
            if (b.isExecute() && b.getName().equals(".text")) {
                textBlock = b;
                textStart = b.getStart().getOffset();
                textEnd = b.getEnd().getOffset() + 1;
            }
            if (b.isInitialized() && b.isRead() && !b.isExecute() && !b.getName().equals(".rsrc")) {
                dataBlocks.add(b);
            }
        }
        if (textBlock == null) {
            for (MemoryBlock b : mem.getBlocks()) {
                if (b.isExecute()) {
                    textBlock = b;
                    textStart = b.getStart().getOffset();
                    textEnd = b.getEnd().getOffset() + 1;
                    break;
                }
            }
        }
        println(String.format("Text block: %s [0x%08X..0x%08X], dataBlocks=%d",
            textBlock != null ? textBlock.getName() : "none", textStart, textEnd, dataBlocks.size()));

        long t0 = System.currentTimeMillis();
        exportFunctionsAndCallGraph(outDir);
        println("Exported functions & callgraph in " + (System.currentTimeMillis() - t0) + "ms");

        long t1 = System.currentTimeMillis();
        exportStrings(outDir);
        println("Exported strings in " + (System.currentTimeMillis() - t1) + "ms");

        long t2 = System.currentTimeMillis();
        exportRttiAndVtables(outDir);
        println("Exported RTTI & vtables in " + (System.currentTimeMillis() - t2) + "ms");

        long t3 = System.currentTimeMillis();
        exportLuaRegistrations(outDir);
        println("Exported Lua registrations in " + (System.currentTimeMillis() - t3) + "ms");

        long t4 = System.currentTimeMillis();
        exportEngineOffsets(outDir);
        println("Exported Engine offsets in " + (System.currentTimeMillis() - t4) + "ms");

        long t5 = System.currentTimeMillis();
        exportNamedSymbols(outDir);
        println("Exported named Ghidra symbols in " + (System.currentTimeMillis() - t5) + "ms");

        println("ExportStaticIndex complete in " + (System.currentTimeMillis() - t0) + "ms");
    }

    private void exportFunctionsAndCallGraph(File outDir) throws Exception {
        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();

        Map<Long, Set<Long>> callersMap = new HashMap<>();
        Map<Long, Set<Long>> calleesMap = new HashMap<>();

        FunctionIterator it = fm.getFunctions(true);
        List<Function> funcs = new ArrayList<>();
        while (it.hasNext()) {
            funcs.add(it.next());
        }

        // Build call graph from call references
        for (Function f : funcs) {
            long fva = f.getEntryPoint().getOffset();
            Set<Long> callees = calleesMap.computeIfAbsent(fva, k -> new LinkedHashSet<>());
            AddressSetView body = f.getBody();
            ReferenceIterator rit = rm.getReferenceIterator(f.getEntryPoint());
            // Use instruction iterator over function body to find CALL refs accurately
            InstructionIterator iit = currentProgram.getListing().getInstructions(body, true);
            while (iit.hasNext()) {
                Instruction ins = iit.next();
                if (!ins.getFlowType().isCall() && !ins.getFlowType().isJump()) continue;
                for (Reference r : ins.getReferencesFrom()) {
                    if (r.getReferenceType().isCall() ||
                        (ins.getFlowType().isJump() && fm.getFunctionAt(r.getToAddress()) != null && !body.contains(r.getToAddress()))) {
                        long tva = r.getToAddress().getOffset();
                        if (tva != fva) {
                            callees.add(tva);
                            callersMap.computeIfAbsent(tva, k -> new LinkedHashSet<>()).add(fva);
                        }
                    }
                }
            }
        }

        try (PrintWriter fw = openWriter(outDir, "functions.jsonl");
             PrintWriter cw = openWriter(outDir, "callgraph.jsonl")) {
            for (Function f : funcs) {
                long va = f.getEntryPoint().getOffset();
                Set<Long> callees = calleesMap.getOrDefault(va, Collections.emptySet());
                Set<Long> callers = callersMap.getOrDefault(va, Collections.emptySet());
                String cc = f.getCallingConventionName();
                long size = f.getBody().getNumAddresses();
                String sig = f.getSignature().getPrototypeString();
                String fbytes = readHexBytes(f.getEntryPoint(), 8);

                fw.print("{\"va\":"); fw.print(esc(hexVa(va)));
                fw.print(",\"rva\":"); fw.print(esc(hexRva(va)));
                fw.print(",\"name\":"); fw.print(esc(f.getName()));
                fw.print(",\"size\":"); fw.print(size);
                fw.print(",\"calling_conv\":"); fw.print(esc(cc));
                fw.print(",\"is_thunk\":"); fw.print(f.isThunk());
                fw.print(",\"is_external\":"); fw.print(f.isExternal());
                fw.print(",\"param_count\":"); fw.print(f.getParameterCount());
                fw.print(",\"signature\":"); fw.print(esc(sig));
                fw.print(",\"callers_count\":"); fw.print(callers.size());
                fw.print(",\"callees_count\":"); fw.print(callees.size());
                fw.print(",\"bytes\":"); fw.print(esc(fbytes));
                fw.println("}");

                if (!callees.isEmpty() || !callers.isEmpty()) {
                    cw.print("{\"va\":"); cw.print(esc(hexVa(va)));
                    cw.print(",\"callees\":[");
                    boolean first = true;
                    for (long c : callees) {
                        if (!first) cw.print(',');
                        cw.print(esc(hexVa(c)));
                        first = false;
                    }
                    cw.print("],\"callers\":[");
                    first = true;
                    for (long c : callers) {
                        if (!first) cw.print(',');
                        cw.print(esc(hexVa(c)));
                        first = false;
                    }
                    cw.println("]}");
                }
            }
        }
    }

    private void exportStrings(File outDir) throws Exception {
        Listing listing = currentProgram.getListing();
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();

        try (PrintWriter sw = openWriter(outDir, "strings.jsonl")) {
            DataIterator dit = listing.getDefinedData(true);
            while (dit.hasNext()) {
                Data d = dit.next();
                if (!d.hasStringValue()) continue;
                Object valObj = d.getValue();
                if (!(valObj instanceof String)) continue;
                String s = (String) valObj;
                if (s.length() < 3) continue;

                long va = d.getAddress().getOffset();
                String lower = s.toLowerCase(Locale.ROOT);
                boolean isPath = lower.contains(".cpp") || lower.contains(".hpp") || lower.contains(".h")
                    || lower.contains("\\") || lower.contains(":/") || lower.contains(".lua");
                boolean isAssert = lower.contains("assert") || lower.contains("error")
                    || lower.contains("failed") || lower.contains("warning") || lower.contains("invalid");

                List<String> refEntries = new ArrayList<>();
                int totalRefs = 0;
                ReferenceIterator rit = rm.getReferencesTo(d.getAddress());
                while (rit.hasNext()) {
                    Reference r = rit.next();
                    totalRefs++;
                    if (refEntries.size() < 48) {
                        Function f = fm.getFunctionContaining(r.getFromAddress());
                        String fva = f != null ? hexVa(f.getEntryPoint().getOffset()) : "";
                        String fname = f != null ? f.getName() : "";
                        refEntries.add("{\"from\":" + esc(hexVa(r.getFromAddress().getOffset()))
                            + ",\"func\":" + esc(fva) + ",\"func_name\":" + esc(fname) + "}");
                    }
                }

                // Truncate very long strings to 512 chars to keep index lean
                String outStr = s.length() > 512 ? s.substring(0, 512) : s;
                sw.print("{\"va\":"); sw.print(esc(hexVa(va)));
                sw.print(",\"rva\":"); sw.print(esc(hexRva(va)));
                sw.print(",\"len\":"); sw.print(s.length());
                sw.print(",\"value\":"); sw.print(esc(outStr));
                sw.print(",\"is_path\":"); sw.print(isPath);
                sw.print(",\"is_assert\":"); sw.print(isAssert);
                sw.print(",\"xref_count\":"); sw.print(totalRefs);
                sw.print(",\"xrefs\":[");
                for (int i = 0; i < refEntries.size(); i++) {
                    if (i > 0) sw.print(',');
                    sw.print(refEntries.get(i));
                }
                sw.println("]}");
            }
        }
    }

    private void exportRttiAndVtables(File outDir) throws Exception {
        // Step 1: Scan all initialized non-exec blocks for MSVC RTTI TypeDescriptor names (".?AV", ".?AU", ".?AT")
        Map<Long, String> tdToName = new LinkedHashMap<>();
        for (MemoryBlock b : dataBlocks) {
            long start = b.getStart().getOffset();
            int len = (int) b.getSize();
            byte[] bytes = new byte[len];
            mem.getBytes(b.getStart(), bytes);
            for (int i = 8; i + 6 < len; i++) {
                if (bytes[i] == '.' && bytes[i + 1] == '?' && bytes[i + 2] == 'A'
                    && (bytes[i + 3] == 'V' || bytes[i + 3] == 'U' || bytes[i + 3] == 'T')) {
                    // TypeDescriptor starts 8 bytes before name (pVFTable, spare)
                    int end = i;
                    while (end < len && end - i < 256 && bytes[end] != 0) end++;
                    if (end > i + 6 && end < len) {
                        String rawName = new String(bytes, i, end - i, StandardCharsets.US_ASCII);
                        if (rawName.endsWith("@@")) {
                            long tdVa = start + i - 8;
                            long spare = readU32(tdVa + 4);
                            if (spare == 0) {
                                tdToName.put(tdVa, rawName);
                            }
                        }
                    }
                }
            }
        }
        println("Found " + tdToName.size() + " MSVC RTTI TypeDescriptors");

        // Step 2: Scan data blocks for CompleteObjectLocators pointing to known TypeDescriptors
        // COL layout (x86 MSVC): [0]=sig(0), [4]=offset, [8]=cdOffset, [12]=pTypeDescriptor, [16]=pClassDescriptor
        Map<Long, long[]> colMap = new LinkedHashMap<>(); // colVa -> {offset, cdOffset, tdVa, chdVa}
        for (MemoryBlock b : dataBlocks) {
            long start = b.getStart().getOffset();
            int len = (int) b.getSize();
            byte[] bytes = new byte[len];
            mem.getBytes(b.getStart(), bytes);
            for (int i = 0; i + 20 <= len; i += 4) {
                int sig = (bytes[i] & 0xFF) | ((bytes[i+1] & 0xFF) << 8) | ((bytes[i+2] & 0xFF) << 16) | ((bytes[i+3] & 0xFF) << 24);
                if (sig != 0) continue;
                long tdVa = (bytes[i+12] & 0xFFL) | ((bytes[i+13] & 0xFFL) << 8) | ((bytes[i+14] & 0xFFL) << 16) | ((bytes[i+15] & 0xFFL) << 24);
                if (!tdToName.containsKey(tdVa)) continue;
                long offset = (bytes[i+4] & 0xFFL) | ((bytes[i+5] & 0xFFL) << 8) | ((bytes[i+6] & 0xFFL) << 16) | ((bytes[i+7] & 0xFFL) << 24);
                long cdOffset = (bytes[i+8] & 0xFFL) | ((bytes[i+9] & 0xFFL) << 8) | ((bytes[i+10] & 0xFFL) << 16) | ((bytes[i+11] & 0xFFL) << 24);
                long chdVa = (bytes[i+16] & 0xFFL) | ((bytes[i+17] & 0xFFL) << 8) | ((bytes[i+18] & 0xFFL) << 16) | ((bytes[i+19] & 0xFFL) << 24);
                if (offset > 0x100000 || cdOffset > 0x100000) continue;
                if (!isReadableDataVa(chdVa)) continue;
                long chdSig = readU32(chdVa);
                long numBases = readU32(chdVa + 8);
                if (chdSig != 0 || numBases == 0 || numBases > 128) continue;
                colMap.put(start + i, new long[]{offset, cdOffset, tdVa, chdVa});
            }
        }
        println("Found " + colMap.size() + " CompleteObjectLocators");

        // Step 3: Scan data blocks for vtable meta pointers (vtable[-1] == colVa, vtable[0] in .text)
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();

        // Collect all COL VAs and vtable meta addresses first so we know where adjacent vtables stop
        Set<Long> vtableMetaVas = new HashSet<>();
        List<long[]> vtables = new ArrayList<>(); // {vtableVa, colVa}
        for (MemoryBlock b : dataBlocks) {
            long start = b.getStart().getOffset();
            int len = (int) b.getSize();
            byte[] bytes = new byte[len];
            mem.getBytes(b.getStart(), bytes);
            for (int i = 0; i + 8 <= len; i += 4) {
                long ptr = (bytes[i] & 0xFFL) | ((bytes[i+1] & 0xFFL) << 8) | ((bytes[i+2] & 0xFFL) << 16) | ((bytes[i+3] & 0xFFL) << 24);
                if (!colMap.containsKey(ptr)) continue;
                long slot0 = (bytes[i+4] & 0xFFL) | ((bytes[i+5] & 0xFFL) << 8) | ((bytes[i+6] & 0xFFL) << 16) | ((bytes[i+7] & 0xFFL) << 24);
                if (!isCodeVa(slot0)) continue;
                long metaVa = start + i;
                long vtableVa = metaVa + 4;
                vtableMetaVas.add(metaVa);
                vtables.add(new long[]{vtableVa, ptr});
            }
        }
        println("Found " + vtables.size() + " RTTI-backed vtables");

        try (PrintWriter rw = openWriter(outDir, "rtti_vtables.jsonl")) {
            // Track which TypeDescriptors got a vtable
            Set<Long> seenTds = new HashSet<>();
            for (long[] vt : vtables) {
                long vtableVa = vt[0];
                long colVa = vt[1];
                long[] col = colMap.get(colVa);
                long offset = col[0];
                long cdOffset = col[1];
                long tdVa = col[2];
                long chdVa = col[3];
                seenTds.add(tdVa);
                String mangled = tdToName.get(tdVa);

                // Parse base class hierarchy
                List<String> bases = new ArrayList<>();
                long numBases = readU32(chdVa + 8);
                long bcaVa = readU32(chdVa + 12);
                if (isReadableDataVa(bcaVa) && numBases <= 64) {
                    for (int bi = 0; bi < numBases; bi++) {
                        long bcdVa = readU32(bcaVa + bi * 4L);
                        if (!isReadableDataVa(bcdVa)) break;
                        long bTdVa = readU32(bcdVa);
                        int mdisp = readI32(bcdVa + 8);
                        String bName = tdToName.get(bTdVa);
                        if (bName != null) {
                            bases.add("{\"mangled\":" + esc(bName) + ",\"mdisp\":" + mdisp + "}");
                        }
                    }
                }

                // Walk vtable slots
                List<String> slots = new ArrayList<>();
                for (int si = 0; si < 256; si++) {
                    long slotAddr = vtableVa + si * 4L;
                    if (si > 0 && (vtableMetaVas.contains(slotAddr) || colMap.containsKey(slotAddr))) break;
                    long fnVa = readU32(slotAddr);
                    if (!isCodeVa(fnVa)) break;
                    // Also stop if there's an incoming data/code xref to slotAddr (indicates new vtable/symbol)
                    if (si > 0) {
                        ReferenceIterator srit = rm.getReferencesTo(toAddr(slotAddr));
                        if (srit.hasNext()) break;
                    }
                    Function f = fm.getFunctionAt(toAddr(fnVa));
                    String fname = f != null ? f.getName() : "";
                    slots.add("{\"idx\":" + si + ",\"va\":" + esc(hexVa(fnVa)) + ",\"rva\":" + esc(hexRva(fnVa)) + ",\"name\":" + esc(fname) + "}");
                }

                // Find vptr writers (xrefs to vtableVa from code)
                List<String> writers = new ArrayList<>();
                ReferenceIterator rit = rm.getReferencesTo(toAddr(vtableVa));
                Set<Long> seenWriterFuncs = new HashSet<>();
                while (rit.hasNext() && writers.size() < 48) {
                    Reference r = rit.next();
                    Function f = fm.getFunctionContaining(r.getFromAddress());
                    if (f == null) continue;
                    long fva = f.getEntryPoint().getOffset();
                    if (seenWriterFuncs.add(fva)) {
                        writers.add("{\"func_va\":" + esc(hexVa(fva)) + ",\"func_name\":" + esc(f.getName())
                            + ",\"at\":" + esc(hexVa(r.getFromAddress().getOffset())) + "}");
                    }
                }

                rw.print("{\"kind\":\"vtable\",\"vtable_va\":"); rw.print(esc(hexVa(vtableVa)));
                rw.print(",\"vtable_rva\":"); rw.print(esc(hexRva(vtableVa)));
                rw.print(",\"col_va\":"); rw.print(esc(hexVa(colVa)));
                rw.print(",\"td_va\":"); rw.print(esc(hexVa(tdVa)));
                rw.print(",\"mangled\":"); rw.print(esc(mangled));
                rw.print(",\"subobject_offset\":"); rw.print(offset);
                rw.print(",\"cd_offset\":"); rw.print(cdOffset);
                rw.print(",\"bases\":[");
                for (int i = 0; i < bases.size(); i++) { if (i > 0) rw.print(','); rw.print(bases.get(i)); }
                rw.print("],\"slot_count\":"); rw.print(slots.size());
                rw.print(",\"slots\":[");
                for (int i = 0; i < slots.size(); i++) { if (i > 0) rw.print(','); rw.print(slots.get(i)); }
                rw.print("],\"vptr_writers\":[");
                for (int i = 0; i < writers.size(); i++) { if (i > 0) rw.print(','); rw.print(writers.get(i)); }
                rw.println("]}");
            }

            // Also emit RTTI TypeDescriptors that had no discovered vtable (e.g. abstract/exception/data-only)
            for (Map.Entry<Long, String> e : tdToName.entrySet()) {
                if (seenTds.contains(e.getKey())) continue;
                rw.print("{\"kind\":\"type_descriptor_only\",\"td_va\":"); rw.print(esc(hexVa(e.getKey())));
                rw.print(",\"mangled\":"); rw.print(esc(e.getValue()));
                rw.println("}");
            }
        }
    }

    private List<Long> getDirectCallees(Function f) {
        List<Long> out = new ArrayList<>();
        if (f == null) return out;
        Set<Long> seen = new LinkedHashSet<>();
        InstructionIterator iit = currentProgram.getListing().getInstructions(f.getBody(), true);
        while (iit.hasNext()) {
            Instruction ins = iit.next();
            if (!ins.getFlowType().isCall() && !ins.getFlowType().isJump()) continue;
            for (Reference r : ins.getReferencesFrom()) {
                if (r.getReferenceType().isCall() ||
                    (ins.getFlowType().isJump() && !f.getBody().contains(r.getToAddress()))) {
                    long tva = r.getToAddress().getOffset();
                    if (isCodeVa(tva) && tva != f.getEntryPoint().getOffset()) seen.add(tva);
                }
            }
        }
        out.addAll(seen);
        return out;
    }

    private List<String> getReferencedStrings(Function f, int maxStrings) {
        List<String> out = new ArrayList<>();
        if (f == null) return out;
        Set<String> seen = new LinkedHashSet<>();
        InstructionIterator iit = currentProgram.getListing().getInstructions(f.getBody(), true);
        while (iit.hasNext() && out.size() < maxStrings) {
            Instruction ins = iit.next();
            for (Reference r : ins.getReferencesFrom()) {
                String s = readCString(r.getToAddress().getOffset(), 128);
                if (s != null && s.length() >= 2 && seen.add(s)) {
                    out.add(s);
                    if (out.size() >= maxStrings) break;
                }
            }
        }
        return out;
    }

    private void exportLuaRegistrations(File outDir) throws Exception {
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();

        try (PrintWriter lw = openWriter(outDir, "lua_registrations.jsonl")) {
            // 1. All callers of luaL_register (0x00602C60) and luaI_openlib (0x00601780)
            // cdecl: luaL_register(lua_State *L, const char *libname, const luaL_Reg *l)
            // cdecl: luaI_openlib(lua_State *L, const char *libname, const luaL_Reg *l, int nup)
            long[] regTargets = new long[]{VA_LUAL_REGISTER, VA_LUAI_OPENLIB};
            String[] regKinds = new String[]{"luaL_register", "luaI_openlib"};
            for (int rti = 0; rti < regTargets.length; rti++) {
            ReferenceIterator rit = rm.getReferencesTo(toAddr(regTargets[rti]));
            while (rit.hasNext()) {
                Reference ref = rit.next();
                if (!ref.getReferenceType().isCall() && !ref.getReferenceType().isJump()) continue;
                Address callSite = ref.getFromAddress();
                if (rti == 1 && callSite.getOffset() >= VA_LUAL_REGISTER && callSite.getOffset() < VA_LUAL_REGISTER + 0x20) continue;
                Function caller = fm.getFunctionContaining(callSite);

                // Walk backward up to 24 instructions collecting pushed immediates/addresses
                List<String> strCandidates = new ArrayList<>();
                List<Long> tableCandidates = new ArrayList<>();
                List<String> nearbyInsns = new ArrayList<>();
                Instruction ins = getInstructionBefore(callSite);
                for (int step = 0; step < 24 && ins != null; step++, ins = ins.getPrevious()) {
                    if (caller != null && !caller.getBody().contains(ins.getAddress())) break;
                    if (step < 12) nearbyInsns.add(ins.getAddress() + ": " + ins.toString());
                    // Check scalars and references on PUSH / MOV instructions
                    for (int op = 0; op < ins.getNumOperands(); op++) {
                        for (Object obj : ins.getOpObjects(op)) {
                            long val = -1;
                            if (obj instanceof Scalar) val = ((Scalar) obj).getUnsignedValue();
                            else if (obj instanceof Address) val = ((Address) obj).getOffset();
                            if (val <= 0 || !isReadableDataVa(val)) continue;
                            // Check if it looks like a luaL_Reg table: ptr0 -> string, ptr1 -> code
                            long p0 = readU32(val);
                            long p1 = readU32(val + 4);
                            String s0 = (p0 > 0) ? readCString(p0, 128) : null;
                            if (s0 != null && isCodeVa(p1)) {
                                if (!tableCandidates.contains(val)) tableCandidates.add(val);
                            } else {
                                String s = readCString(val, 128);
                                if (s != null && s.length() >= 1 && !strCandidates.contains(s)) {
                                    strCandidates.add(s);
                                }
                            }
                        }
                    }
                    // Also check references from instruction
                    for (Reference r : ins.getReferencesFrom()) {
                        long val = r.getToAddress().getOffset();
                        if (!isReadableDataVa(val)) continue;
                        long p0 = readU32(val);
                        long p1 = readU32(val + 4);
                        String s0 = (p0 > 0) ? readCString(p0, 128) : null;
                        if (s0 != null && isCodeVa(p1)) {
                            if (!tableCandidates.contains(val)) tableCandidates.add(val);
                        } else {
                            String s = readCString(val, 128);
                            if (s != null && s.length() >= 1 && !strCandidates.contains(s)) {
                                strCandidates.add(s);
                            }
                        }
                    }
                    if (ins.getFlowType().isCall() && step > 1) break;
                }

                // Parse any discovered luaL_Reg tables completely
                List<String> entriesJson = new ArrayList<>();
                long chosenTable = tableCandidates.isEmpty() ? 0 : tableCandidates.get(0);
                if (chosenTable != 0) {
                    for (int idx = 0; idx < 512; idx++) {
                        long namePtr = readU32(chosenTable + idx * 8L);
                        long fnVa = readU32(chosenTable + idx * 8L + 4L);
                        if (namePtr == 0 && fnVa == 0) break;
                        String ename = readCString(namePtr, 128);
                        if (ename == null || !isCodeVa(fnVa)) break;
                        Function wf = fm.getFunctionAt(toAddr(fnVa));
                        List<Long> wcallees = getDirectCallees(wf);
                        List<String> wstrs = getReferencedStrings(wf, 6);
                        StringBuilder eb = new StringBuilder();
                        eb.append("{\"lua_name\":").append(esc(ename))
                          .append(",\"wrapper_va\":").append(esc(hexVa(fnVa)))
                          .append(",\"wrapper_rva\":").append(esc(hexRva(fnVa)))
                          .append(",\"wrapper_size\":").append(wf != null ? wf.getBody().getNumAddresses() : 0)
                          .append(",\"callees\":[");
                        for (int ci = 0; ci < wcallees.size() && ci < 24; ci++) {
                            if (ci > 0) eb.append(',');
                            eb.append(esc(hexVa(wcallees.get(ci))));
                        }
                        eb.append("],\"strings\":[");
                        for (int si = 0; si < wstrs.size(); si++) {
                            if (si > 0) eb.append(',');
                            eb.append(esc(wstrs.get(si)));
                        }
                        eb.append("]}");
                        entriesJson.add(eb.toString());
                    }
                }

                lw.print("{\"reg_kind\":"); lw.print(esc(regKinds[rti]));
                lw.print(",\"call_site\":"); lw.print(esc(hexVa(callSite.getOffset())));
                lw.print(",\"caller_va\":"); lw.print(esc(caller != null ? hexVa(caller.getEntryPoint().getOffset()) : ""));
                lw.print(",\"caller_name\":"); lw.print(esc(caller != null ? caller.getName() : ""));
                lw.print(",\"libname_candidates\":[");
                for (int i = 0; i < strCandidates.size(); i++) { if (i > 0) lw.print(','); lw.print(esc(strCandidates.get(i))); }
                lw.print("],\"table_va\":"); lw.print(esc(chosenTable != 0 ? hexVa(chosenTable) : ""));
                lw.print(",\"entry_count\":"); lw.print(entriesJson.size());
                lw.print(",\"entries\":[");
                for (int i = 0; i < entriesJson.size(); i++) { if (i > 0) lw.print(','); lw.print(entriesJson.get(i)); }
                lw.print("],\"context\":[");
                for (int i = 0; i < nearbyInsns.size(); i++) { if (i > 0) lw.print(','); lw.print(esc(nearbyInsns.get(i))); }
                lw.println("]}");
            }
            }

            // 2. All callers of lua_pushcclosure (0x00601540)
            ReferenceIterator rit = rm.getReferencesTo(toAddr(VA_LUA_PUSHCCLOSURE));
            while (rit.hasNext()) {
                Reference ref = rit.next();
                if (!ref.getReferenceType().isCall() && !ref.getReferenceType().isJump()) continue;
                Address callSite = ref.getFromAddress();
                Function caller = fm.getFunctionContaining(callSite);

                long fnVa = 0;
                Instruction ins = getInstructionBefore(callSite);
                for (int step = 0; step < 12 && ins != null; step++, ins = ins.getPrevious()) {
                    if (caller != null && !caller.getBody().contains(ins.getAddress())) break;
                    if (ins.getFlowType().isCall() && step > 0) break;
                    for (int op = 0; op < ins.getNumOperands(); op++) {
                        for (Object obj : ins.getOpObjects(op)) {
                            long val = -1;
                            if (obj instanceof Scalar) val = ((Scalar) obj).getUnsignedValue();
                            else if (obj instanceof Address) val = ((Address) obj).getOffset();
                            if (isCodeVa(val) && val != VA_LUA_PUSHCCLOSURE) {
                                fnVa = val;
                                break;
                            }
                        }
                        if (fnVa != 0) break;
                    }
                    if (fnVa != 0) break;
                    for (Reference r : ins.getReferencesFrom()) {
                        long val = r.getToAddress().getOffset();
                        if (isCodeVa(val) && val != VA_LUA_PUSHCCLOSURE) {
                            fnVa = val;
                            break;
                        }
                    }
                    if (fnVa != 0) break;
                }

                // Look forward up to 16 instructions for lua_setfield / string name
                List<String> setfieldStrings = new ArrayList<>();
                boolean hitsSetfield = false;
                Instruction fIns = getInstructionAfter(callSite);
                for (int step = 0; step < 16 && fIns != null; step++, fIns = fIns.getNext()) {
                    if (caller != null && !caller.getBody().contains(fIns.getAddress())) break;
                    for (Reference r : fIns.getReferencesFrom()) {
                        long t = r.getToAddress().getOffset();
                        if (t == VA_LUA_SETFIELD) hitsSetfield = true;
                        else if (isReadableDataVa(t)) {
                            String s = readCString(t, 128);
                            if (s != null && !setfieldStrings.contains(s)) setfieldStrings.add(s);
                        }
                    }
                    for (int op = 0; op < fIns.getNumOperands(); op++) {
                        for (Object obj : fIns.getOpObjects(op)) {
                            if (obj instanceof Scalar) {
                                long val = ((Scalar) obj).getUnsignedValue();
                                if (isReadableDataVa(val)) {
                                    String s = readCString(val, 128);
                                    if (s != null && !setfieldStrings.contains(s)) setfieldStrings.add(s);
                                }
                            }
                        }
                    }
                    if (hitsSetfield) break;
                }

                // Also look slightly backward in caller for nearby table name strings (within 20 insns)
                List<String> callerStrings = new ArrayList<>();
                ins = getInstructionBefore(callSite);
                for (int step = 0; step < 20 && ins != null; step++, ins = ins.getPrevious()) {
                    if (caller != null && !caller.getBody().contains(ins.getAddress())) break;
                    for (Reference r : ins.getReferencesFrom()) {
                        String s = readCString(r.getToAddress().getOffset(), 128);
                        if (s != null && !callerStrings.contains(s)) callerStrings.add(s);
                    }
                }

                Function wf = fnVa != 0 ? fm.getFunctionAt(toAddr(fnVa)) : null;
                List<Long> wcallees = getDirectCallees(wf);

                lw.print("{\"reg_kind\":\"lua_pushcclosure\",\"call_site\":"); lw.print(esc(hexVa(callSite.getOffset())));
                lw.print(",\"caller_va\":"); lw.print(esc(caller != null ? hexVa(caller.getEntryPoint().getOffset()) : ""));
                lw.print(",\"caller_name\":"); lw.print(esc(caller != null ? caller.getName() : ""));
                lw.print(",\"wrapper_va\":"); lw.print(esc(fnVa != 0 ? hexVa(fnVa) : ""));
                lw.print(",\"wrapper_rva\":"); lw.print(esc(fnVa != 0 ? hexRva(fnVa) : ""));
                lw.print(",\"hits_setfield\":"); lw.print(hitsSetfield);
                lw.print(",\"after_strings\":[");
                for (int i = 0; i < setfieldStrings.size(); i++) { if (i > 0) lw.print(','); lw.print(esc(setfieldStrings.get(i))); }
                lw.print("],\"before_strings\":[");
                for (int i = 0; i < callerStrings.size() && i < 6; i++) { if (i > 0) lw.print(','); lw.print(esc(callerStrings.get(i))); }
                lw.print("],\"callees\":[");
                for (int i = 0; i < wcallees.size() && i < 24; i++) { if (i > 0) lw.print(','); lw.print(esc(hexVa(wcallees.get(i)))); }
                lw.println("]}");
            }

            // 3. Scan data blocks directly for ANY null-terminated luaL_Reg-like tables (>= 2 valid {ascii_ident, code_ptr} pairs)
            //    This catches custom registration wrappers that don't call luaL_register directly!
            Set<Long> emittedTables = new HashSet<>();
            for (MemoryBlock b : dataBlocks) {
                long start = b.getStart().getOffset();
                int len = (int) b.getSize();
                byte[] bytes = new byte[len];
                mem.getBytes(b.getStart(), bytes);
                int i = 0;
                while (i + 24 <= len) {
                    long p0 = (bytes[i] & 0xFFL) | ((bytes[i+1] & 0xFFL) << 8) | ((bytes[i+2] & 0xFFL) << 16) | ((bytes[i+3] & 0xFFL) << 24);
                    long p1 = (bytes[i+4] & 0xFFL) | ((bytes[i+5] & 0xFFL) << 8) | ((bytes[i+6] & 0xFFL) << 16) | ((bytes[i+7] & 0xFFL) << 24);
                    String s0 = isReadableDataVa(p0) ? readCString(p0, 80) : null;
                    if (s0 != null && isLuaIdent(s0) && isCodeVa(p1) && fm.getFunctionAt(toAddr(p1)) != null) {
                        // Count contiguous entries
                        List<String> tEntries = new ArrayList<>();
                        int j = i;
                        boolean terminated = false;
                        while (j + 8 <= len && tEntries.size() < 512) {
                            long np = (bytes[j] & 0xFFL) | ((bytes[j+1] & 0xFFL) << 8) | ((bytes[j+2] & 0xFFL) << 16) | ((bytes[j+3] & 0xFFL) << 24);
                            long fp = (bytes[j+4] & 0xFFL) | ((bytes[j+5] & 0xFFL) << 8) | ((bytes[j+6] & 0xFFL) << 16) | ((bytes[j+7] & 0xFFL) << 24);
                            if (np == 0 && fp == 0) { terminated = true; break; }
                            String sn = isReadableDataVa(np) ? readCString(np, 80) : null;
                            if (sn == null || !isLuaIdent(sn) || !isCodeVa(fp)) break;
                            Function wf = fm.getFunctionAt(toAddr(fp));
                            List<Long> wc = getDirectCallees(wf);
                            StringBuilder eb = new StringBuilder();
                            eb.append("{\"lua_name\":").append(esc(sn))
                              .append(",\"wrapper_va\":").append(esc(hexVa(fp)))
                              .append(",\"wrapper_rva\":").append(esc(hexRva(fp)))
                              .append(",\"callees\":[");
                            for (int ci = 0; ci < wc.size() && ci < 16; ci++) {
                                if (ci > 0) eb.append(',');
                                eb.append(esc(hexVa(wc.get(ci))));
                            }
                            eb.append("]}");
                            tEntries.add(eb.toString());
                            j += 8;
                        }
                        if (tEntries.size() >= 2 && terminated) {
                            long tva = start + i;
                            if (emittedTables.add(tva)) {
                                // Collect xrefs to this table
                                List<String> tRefs = new ArrayList<>();
                                ReferenceIterator trit = rm.getReferencesTo(toAddr(tva));
                                while (trit.hasNext() && tRefs.size() < 16) {
                                    Reference tr = trit.next();
                                    Function rf = fm.getFunctionContaining(tr.getFromAddress());
                                    List<String> rfStrs = rf != null ? getReferencedStrings(rf, 10) : Collections.emptyList();
                                    StringBuilder rb = new StringBuilder();
                                    rb.append("{\"from\":").append(esc(hexVa(tr.getFromAddress().getOffset())))
                                      .append(",\"func_va\":").append(esc(rf != null ? hexVa(rf.getEntryPoint().getOffset()) : ""))
                                      .append(",\"func_name\":").append(esc(rf != null ? rf.getName() : ""))
                                      .append(",\"func_strings\":[");
                                    for (int si = 0; si < rfStrs.size(); si++) {
                                        if (si > 0) rb.append(',');
                                        rb.append(esc(rfStrs.get(si)));
                                    }
                                    rb.append("]}");
                                    tRefs.add(rb.toString());
                                }
                                lw.print("{\"reg_kind\":\"scanned_luaL_Reg_table\",\"table_va\":"); lw.print(esc(hexVa(tva)));
                                lw.print(",\"table_rva\":"); lw.print(esc(hexRva(tva)));
                                lw.print(",\"entry_count\":"); lw.print(tEntries.size());
                                lw.print(",\"xrefs\":[");
                                for (int k = 0; k < tRefs.size(); k++) { if (k > 0) lw.print(','); lw.print(tRefs.get(k)); }
                                lw.print("],\"entries\":[");
                                for (int k = 0; k < tEntries.size(); k++) { if (k > 0) lw.print(','); lw.print(tEntries.get(k)); }
                                lw.println("]}");
                            }
                            i = j + 8;
                            continue;
                        }
                    }
                    i += 4;
                }
            }

            // 4. All xrefs to g_lua_State (0x0122B498) and calls inside OpenScriptLoader (0x0065A810)
            rit = rm.getReferencesTo(toAddr(VA_LUA_STATE_GLOBAL));
            while (rit.hasNext()) {
                Reference r = rit.next();
                Function f = fm.getFunctionContaining(r.getFromAddress());
                lw.print("{\"reg_kind\":\"lua_state_xref\",\"at\":"); lw.print(esc(hexVa(r.getFromAddress().getOffset())));
                lw.print(",\"func_va\":"); lw.print(esc(f != null ? hexVa(f.getEntryPoint().getOffset()) : ""));
                lw.print(",\"func_name\":"); lw.print(esc(f != null ? f.getName() : ""));
                lw.println("}");
            }
        }
    }

    private static boolean isLuaIdent(String s) {
        if (s == null || s.isEmpty() || s.length() > 64) return false;
        char c0 = s.charAt(0);
        if (!((c0 >= 'A' && c0 <= 'Z') || (c0 >= 'a' && c0 <= 'z') || c0 == '_')) return false;
        for (int i = 1; i < s.length(); i++) {
            char c = s.charAt(i);
            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) return false;
        }
        return true;
    }

    private void exportEngineOffsets(File outDir) throws Exception {
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();

        long[] sources = new long[]{VA_ENGINE_GLOBAL, VA_GET_ENGINE};
        String[] sourceNames = new String[]{"g_Engine", "GetEngine"};

        try (PrintWriter ew = openWriter(outDir, "engine_offsets.jsonl")) {
            for (int si = 0; si < sources.length; si++) {
                ReferenceIterator rit = rm.getReferencesTo(toAddr(sources[si]));
                while (rit.hasNext()) {
                    Reference r = rit.next();
                    Address from = r.getFromAddress();
                    Function f = fm.getFunctionContaining(from);
                    if (f == null) continue;
                    Instruction ins = getInstructionAt(from);
                    if (ins == null) continue;

                    // Determine which register receives Engine*
                    Set<String> engineRegs = new LinkedHashSet<>();
                    if (si == 1) {
                        engineRegs.add("EAX");
                    } else {
                        String mnem = ins.getMnemonicString();
                        if (mnem.equals("MOV") && ins.getNumOperands() >= 2) {
                            String dst = ins.getDefaultOperandRepresentation(0);
                            if (dst.matches("E[A-D]X|E[SD]I|EBP")) engineRegs.add(dst);
                        }
                    }

                    // Walk up to 24 instructions forward in same function/basic flow
                    List<String> hits = new ArrayList<>();
                    Instruction cur = ins.getNext();
                    for (int step = 0; step < 24 && cur != null; step++, cur = cur.getNext()) {
                        if (!f.getBody().contains(cur.getAddress())) break;
                        String mnem = cur.getMnemonicString();
                        String text = cur.toString();

                        // Track simple reg-to-reg copies: MOV reg2, engineReg
                        if (mnem.equals("MOV") && cur.getNumOperands() == 2) {
                            String d = cur.getDefaultOperandRepresentation(0);
                            String s = cur.getDefaultOperandRepresentation(1);
                            if (engineRegs.contains(s) && d.matches("E[A-D]X|E[SD]I|EBP")) {
                                engineRegs.add(d);
                                continue;
                            }
                        }

                        // Check memory operand displacements off any tracked engineReg
                        for (int op = 0; op < cur.getNumOperands(); op++) {
                            String opRep = cur.getDefaultOperandRepresentation(op);
                            if (!opRep.contains("[")) continue;
                            for (String reg : engineRegs) {
                                if (opRep.contains(reg + " + 0x") || opRep.contains("[" + reg + "]")) {
                                    long off = 0;
                                    int p = opRep.indexOf(reg + " + 0x");
                                    if (p >= 0) {
                                        int hs = p + reg.length() + 5;
                                        int he = hs;
                                        while (he < opRep.length() && "0123456789abcdefABCDEF".indexOf(opRep.charAt(he)) >= 0) he++;
                                        try { off = Long.parseLong(opRep.substring(hs, he), 16); } catch (Exception ignored) {}
                                    }
                                    String access = (op == 0 && (mnem.equals("MOV") || mnem.equals("AND") || mnem.equals("OR") || mnem.equals("ADD") || mnem.equals("SUB") || mnem.equals("INC") || mnem.equals("DEC") || mnem.equals("MOVSS") || mnem.equals("MOVSD")))
                                        ? "write" : (mnem.equals("LEA") ? "addr" : "read");
                                    hits.add("{\"offset\":" + esc(String.format("0x%X", off))
                                        + ",\"access\":" + esc(access)
                                        + ",\"at\":" + esc(hexVa(cur.getAddress().getOffset()))
                                        + ",\"insn\":" + esc(text) + "}");
                                    break;
                                }
                            }
                        }

                        // If an engineReg is overwritten (except by copy handled above), stop tracking it
                        if ((mnem.equals("MOV") || mnem.equals("LEA") || mnem.equals("POP") || mnem.equals("XOR")) && cur.getNumOperands() >= 1) {
                            String d = cur.getDefaultOperandRepresentation(0);
                            if (!d.contains("[")) engineRegs.remove(d);
                        }
                        if (mnem.equals("CALL")) {
                            // EAX clobbered by call
                            engineRegs.remove("EAX");
                            engineRegs.remove("ECX");
                            engineRegs.remove("EDX");
                        }
                        if (cur.getFlowType().isTerminal() || engineRegs.isEmpty()) break;
                    }

                    ew.print("{\"source\":"); ew.print(esc(sourceNames[si]));
                    ew.print(",\"at\":"); ew.print(esc(hexVa(from.getOffset())));
                    ew.print(",\"func_va\":"); ew.print(esc(hexVa(f.getEntryPoint().getOffset())));
                    ew.print(",\"func_name\":"); ew.print(esc(f.getName()));
                    ew.print(",\"insn\":"); ew.print(esc(ins.toString()));
                    ew.print(",\"offset_hits\":[");
                    for (int i = 0; i < hits.size(); i++) { if (i > 0) ew.print(','); ew.print(hits.get(i)); }
                    ew.println("]}");
                }
            }
        }
    }

    private void exportNamedSymbols(File outDir) throws Exception {
        SymbolTable st = currentProgram.getSymbolTable();
        SymbolIterator sit = st.getAllSymbols(true);
        try (PrintWriter nw = openWriter(outDir, "existing_ghidra_symbols.jsonl")) {
            while (sit.hasNext()) {
                Symbol s = sit.next();
                if (s.getSource() == SourceType.DEFAULT) continue;
                String name = s.getName();
                if (name.startsWith("FUN_") || name.startsWith("DAT_") || name.startsWith("LAB_")
                    || name.startsWith("PTR_") || name.startsWith("s_") || name.startsWith("u_")
                    || name.startsWith("switchD") || name.startsWith("caseD") || name.startsWith("ADDR_")
                    || name.startsWith("BYTE_") || name.startsWith("WORD_") || name.startsWith("DWORD_")
                    || name.startsWith("FLOAT_") || name.startsWith("DOUBLE_") || name.startsWith("SUB_")
                    || name.startsWith("EXT_")) continue;
                long va = s.getAddress().getOffset();
                if (va < IMAGE_BASE || va > 0x02000000L) continue;
                String comment = currentProgram.getListing().getComment(CodeUnit.PLATE_COMMENT, s.getAddress());
                if (comment != null && comment.length() > 300) comment = comment.substring(0, 300);
                nw.print("{\"va\":"); nw.print(esc(hexVa(va)));
                nw.print(",\"rva\":"); nw.print(esc(hexRva(va)));
                nw.print(",\"name\":"); nw.print(esc(name));
                nw.print(",\"sym_type\":"); nw.print(esc(s.getSymbolType().toString()));
                nw.print(",\"source\":"); nw.print(esc(s.getSource().toString()));
                nw.print(",\"namespace\":"); nw.print(esc(s.getParentNamespace().getName()));
                nw.print(",\"comment\":"); nw.print(esc(comment));
                nw.println("}");
            }
        }
    }
}

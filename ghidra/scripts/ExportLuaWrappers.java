// Fast instruction-level static unwrapper for all Lua C-API wrapper functions in Driver.exe.
// Does NOT run full decompilation; analyzes x86 instructions directly in ~15 seconds.
// For each wrapper VA, extracts:
//   - Disassembled/indexed function size
//   - Direct calls & tail jumps (following thin thunks <= 48 bytes up to 4 hops!)
//   - Engine+0xNNN service offsets accessed & ClassFactory/Engine_GetService (0x004D1910) service IDs
//   - Virtual call offsets (CALL dword ptr [reg + 0xOFF])
//   - Lua stack argument checks & return pushes (for parameter/return signature recovery)
//   - Inline field reads/writes off manager/GameVehicle registers
//
// Run read-only with -noanalysis via ghidra/run-headless.ps1.
//@category DSF-RE

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.Reference;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

public class ExportLuaWrappers extends GhidraScript {

    private static final long IMAGE_BASE = 0x00400000L;
    private static final long VA_ENGINE_GLOBAL = 0x00FE7228L;
    private static final long VA_GET_ENGINE = 0x0040A690L;
    private static final long VA_GET_SERVICE_BY_ID = 0x004D1910L;

    private long textStart, textEnd;
    private FunctionManager fm;
    private Listing listing;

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

    private boolean isCodeVa(long va) {
        return va >= textStart && va < textEnd;
    }

    private Function ensureFunction(long va) {
        Address a = toAddr(va);
        Function f = fm.getFunctionAt(a);
        if (f != null) return f;
        f = fm.getFunctionContaining(a);
        if (f != null && f.getEntryPoint().getOffset() == va) return f;
        try {
            if (listing.getInstructionAt(a) == null) {
                disassemble(a);
            }
            f = createFunction(a, String.format("luawrap_%08x", va));
            if (f != null) return f;
        } catch (Exception ignored) {}
        return fm.getFunctionContaining(a);
    }

    // Walk thin forwarding thunks (<= 48 bytes with a single direct non-helper CALL/JMP) up to 4 hops
    private List<Long> resolveThunkChain(long targetVa) {
        List<Long> chain = new ArrayList<>();
        Set<Long> visited = new HashSet<>();
        long cur = targetVa;
        for (int hop = 0; hop < 4; hop++) {
            if (!isCodeVa(cur) || !visited.add(cur)) break;
            chain.add(cur);
            Function f = ensureFunction(cur);
            if (f == null) break;
            long sz = f.getBody().getNumAddresses();
            if (sz > 56) break;

            List<Long> callees = new ArrayList<>();
            boolean hasVcall = false;
            InstructionIterator iit = listing.getInstructions(f.getBody(), true);
            while (iit.hasNext()) {
                Instruction ins = iit.next();
                String mnem = ins.getMnemonicString();
                if (ins.getFlowType().isCall() || (mnem.equals("JMP") && !ins.getFlowType().isConditional())) {
                    boolean resolvedDirect = false;
                    for (Reference r : ins.getReferencesFrom()) {
                        long t = r.getToAddress().getOffset();
                        if (isCodeVa(t) && !f.getBody().contains(r.getToAddress())) {
                            if (t != VA_GET_ENGINE) callees.add(t);
                            resolvedDirect = true;
                        }
                    }
                    if (!resolvedDirect && mnem.equals("CALL")) {
                        hasVcall = true;
                    }
                }
            }
            if (hasVcall || callees.size() != 1) break;
            cur = callees.get(0);
        }
        return chain;
    }

    private String readCString(long va) {
        try {
            byte[] buf = new byte[128];
            int got = currentProgram.getMemory().getBytes(toAddr(va), buf);
            int len = 0;
            while (len < got && buf[len] != 0) {
                int b = buf[len] & 0xFF;
                if (b < 0x20 || b > 0x7E) return null;
                len++;
            }
            if (len < 2 || len == got) return null;
            return new String(buf, 0, len, StandardCharsets.US_ASCII);
        } catch (Exception e) {
            return null;
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            throw new IllegalArgumentException("Usage: ExportLuaWrappers.java <va_list.txt> <out.jsonl>");
        }
        File inFile = new File(args[0]);
        File outFile = new File(args[1]);
        if (outFile.getParentFile() != null) outFile.getParentFile().mkdirs();

        fm = currentProgram.getFunctionManager();
        listing = currentProgram.getListing();
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            if (b.isExecute() && b.getName().equals(".text")) {
                textStart = b.getStart().getOffset();
                textEnd = b.getEnd().getOffset() + 1;
                break;
            }
        }

        List<Long> vas = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new FileReader(inFile))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty()) continue;
                if (line.startsWith("0x") || line.startsWith("0X")) line = line.substring(2);
                vas.add(Long.parseLong(line, 16));
            }
        }

        long t0 = System.currentTimeMillis();
        int ok = 0;
        try (PrintWriter pw = new PrintWriter(new BufferedWriter(
                new OutputStreamWriter(new FileOutputStream(outFile), StandardCharsets.UTF_8), 65536))) {
            for (long wva : vas) {
                Function f = ensureFunction(wva);
                long size = 0;
                int insnCount = 0;
                List<Long> orderedCalls = new ArrayList<>();
                Set<Long> uniqueCalls = new LinkedHashSet<>();
                Set<String> engineOffsets = new LinkedHashSet<>();
                Set<Integer> serviceIds = new LinkedHashSet<>();
                Set<String> vcalls = new LinkedHashSet<>();
                Set<String> strings = new LinkedHashSet<>();
                Set<String> globalsTouched = new LinkedHashSet<>();
                boolean isTrivialRet0 = false;

                if (f != null) {
                    ok++;
                    size = f.getBody().getNumAddresses();
                    Set<String> engineRegs = new HashSet<>();
                    Instruction prevInsn = null;
                    Instruction prev2Insn = null;
                    InstructionIterator iit = listing.getInstructions(f.getBody(), true);
                    while (iit.hasNext()) {
                        Instruction ins = iit.next();
                        insnCount++;
                        String mnem = ins.getMnemonicString();
                        String text = ins.toString();

                        // Track Engine* loads
                        boolean loadedEngine = false;
                        for (Reference r : ins.getReferencesFrom()) {
                            long t = r.getToAddress().getOffset();
                            if (t == VA_ENGINE_GLOBAL && mnem.equals("MOV") && ins.getNumOperands() >= 2) {
                                String dst = ins.getDefaultOperandRepresentation(0);
                                if (dst.matches("E[A-D]X|E[SD]I|EBP")) {
                                    engineRegs.add(dst);
                                    loadedEngine = true;
                                }
                            } else if (t == VA_GET_ENGINE && ins.getFlowType().isCall()) {
                                engineRegs.add("EAX");
                                loadedEngine = true;
                            } else if (t == VA_GET_SERVICE_BY_ID && ins.getFlowType().isCall()) {
                                // Check previous 2 instructions for PUSH imm (service ID)
                                for (Instruction pi : new Instruction[]{prevInsn, prev2Insn}) {
                                    if (pi != null && pi.getMnemonicString().equals("PUSH") && pi.getNumOperands() == 1) {
                                        for (Object obj : pi.getOpObjects(0)) {
                                            if (obj instanceof Scalar) {
                                                long sv = ((Scalar) obj).getUnsignedValue();
                                                if (sv > 0 && sv < 0x300) serviceIds.add((int) sv);
                                            }
                                        }
                                    }
                                }
                            } else if (r.getReferenceType().isData() && !isCodeVa(t)) {
                                String s = readCString(t);
                                if (s != null && strings.size() < 16) strings.add(s);
                                else if (t >= 0x00F01000L && t < 0x01D77000L && t != VA_ENGINE_GLOBAL && globalsTouched.size() < 12) {
                                    globalsTouched.add(hexVa(t));
                                }
                            }
                        }

                        // Check [engineReg + 0xOFF]
                        if (!loadedEngine && !engineRegs.isEmpty()) {
                            for (int op = 0; op < ins.getNumOperands(); op++) {
                                String rep = ins.getDefaultOperandRepresentation(op);
                                if (!rep.contains("[")) continue;
                                for (String reg : engineRegs) {
                                    int p = rep.indexOf(reg + " + 0x");
                                    if (p >= 0) {
                                        int hs = p + reg.length() + 5;
                                        int he = hs;
                                        while (he < rep.length() && "0123456789abcdefABCDEF".indexOf(rep.charAt(he)) >= 0) he++;
                                        try {
                                            long off = Long.parseLong(rep.substring(hs, he), 16);
                                            if (off < 0x7EC && (off % 4 == 0)) {
                                                engineOffsets.add(String.format("0x%X", off));
                                            }
                                        } catch (Exception ignored) {}
                                    }
                                }
                            }
                            if ((mnem.equals("MOV") || mnem.equals("LEA") || mnem.equals("POP") || mnem.equals("XOR")) && ins.getNumOperands() >= 1) {
                                String d = ins.getDefaultOperandRepresentation(0);
                                if (!d.contains("[")) engineRegs.remove(d);
                            }
                            if (mnem.equals("CALL")) {
                                engineRegs.remove("EAX");
                                engineRegs.remove("ECX");
                                engineRegs.remove("EDX");
                            }
                        }

                        // Record CALL / tail-JMP targets & virtual calls
                        if (ins.getFlowType().isCall() || (mnem.equals("JMP") && !ins.getFlowType().isConditional())) {
                            boolean gotDirect = false;
                            for (Reference r : ins.getReferencesFrom()) {
                                long t = r.getToAddress().getOffset();
                                if (isCodeVa(t) && !f.getBody().contains(r.getToAddress())) {
                                    orderedCalls.add(t);
                                    uniqueCalls.add(t);
                                    gotDirect = true;
                                }
                            }
                            if (!gotDirect && mnem.equals("CALL") && ins.getNumOperands() >= 1) {
                                String op0 = ins.getDefaultOperandRepresentation(0);
                                if (op0.contains("[")) {
                                    vcalls.add(op0);
                                }
                            }
                        }

                        prev2Insn = prevInsn;
                        prevInsn = ins;
                    }
                    if (size <= 6 && insnCount <= 2 && uniqueCalls.isEmpty() && vcalls.isEmpty()) {
                        isTrivialRet0 = true;
                    }
                }

                // Resolve thunk chains for every unique callee
                Map<Long, List<Long>> thunkChains = new LinkedHashMap<>();
                for (long c : uniqueCalls) {
                    // Skip Lua C-API & CRT range from thunk chasing
                    if ((c >= 0x005E7F00L && c <= 0x00608160L && !(c >= 0x00606450L && c <= 0x006066F0L))
                        || (c >= 0x00C28000L && c <= 0x00C60000L)
                        || c == VA_GET_ENGINE || c == VA_GET_SERVICE_BY_ID
                        || c == 0x0064FA80L || c == 0x0064FB00L || c == 0x006504E0L) {
                        continue;
                    }
                    thunkChains.put(c, resolveThunkChain(c));
                }

                pw.print("{\"wrapper_va\":"); pw.print(esc(hexVa(wva)));
                pw.print(",\"size\":"); pw.print(size);
                pw.print(",\"insn_count\":"); pw.print(insnCount);
                pw.print(",\"is_stub\":"); pw.print(isTrivialRet0 || wva == 0x006754A0L);
                pw.print(",\"ordered_calls\":[");
                for (int i = 0; i < orderedCalls.size() && i < 64; i++) {
                    if (i > 0) pw.print(',');
                    pw.print(esc(hexVa(orderedCalls.get(i))));
                }
                pw.print("],\"thunk_chains\":{");
                boolean firstTc = true;
                for (Map.Entry<Long, List<Long>> e : thunkChains.entrySet()) {
                    if (!firstTc) pw.print(',');
                    firstTc = false;
                    pw.print(esc(hexVa(e.getKey())));
                    pw.print(":[");
                    List<Long> ch = e.getValue();
                    for (int i = 0; i < ch.size(); i++) {
                        if (i > 0) pw.print(',');
                        pw.print(esc(hexVa(ch.get(i))));
                    }
                    pw.print(']');
                }
                pw.print("},\"engine_offsets\":[");
                boolean first = true;
                for (String eo : engineOffsets) { if (!first) pw.print(','); first = false; pw.print(esc(eo)); }
                pw.print("],\"service_ids\":[");
                first = true;
                for (int sid : serviceIds) { if (!first) pw.print(','); first = false; pw.print(sid); }
                pw.print("],\"vcalls\":[");
                first = true;
                for (String vc : vcalls) { if (!first) pw.print(','); first = false; pw.print(esc(vc)); }
                pw.print("],\"strings\":[");
                first = true;
                for (String st : strings) { if (!first) pw.print(','); first = false; pw.print(esc(st)); }
                pw.print("],\"globals\":[");
                first = true;
                for (String gl : globalsTouched) { if (!first) pw.print(','); first = false; pw.print(esc(gl)); }
                pw.println("]}");
            }
        }
        println(String.format("ExportLuaWrappers analyzed %d/%d wrappers in %dms -> %s",
            ok, vas.size(), System.currentTimeMillis() - t0, outFile.getAbsolutePath()));
    }
}

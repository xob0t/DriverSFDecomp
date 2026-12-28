// Verifies documented PC 1.04 anchor addresses and disassembly/decompile snippets in Driver.exe.
// Run read-only with -noanalysis via ghidra/run-headless.ps1.
//@category DSF-RE

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;

import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.*;

public class VerifyAnchors extends GhidraScript {

    private static String esc(String s) {
        if (s == null) return "null";
        StringBuilder sb = new StringBuilder("\"");
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '\\': sb.append("\\\\"); break;
                case '"': sb.append("\\\""); break;
                case '\n': sb.append("\\n"); break;
                case '\r': sb.append("\\r"); break;
                case '\t': sb.append("\\t"); break;
                default:
                    if (c < 0x20) sb.append(String.format("\\u%04x", (int) c));
                    else sb.append(c);
            }
        }
        sb.append("\"");
        return sb.toString();
    }

    private String readBytesHex(Address addr, int n) {
        try {
            byte[] buf = new byte[n];
            int got = currentProgram.getMemory().getBytes(addr, buf);
            StringBuilder sb = new StringBuilder();
            for (int i = 0; i < got; i++) {
                if (i > 0) sb.append(' ');
                sb.append(String.format("%02X", buf[i] & 0xFF));
            }
            return sb.toString();
        } catch (Exception e) {
            return "ERR:" + e.getMessage();
        }
    }

    private String disasmFirst(Address addr, int maxInsns) {
        StringBuilder sb = new StringBuilder();
        Instruction ins = getInstructionAt(addr);
        if (ins == null) ins = getInstructionContaining(addr);
        int count = 0;
        while (ins != null && count < maxInsns) {
            if (count > 0) sb.append(" | ");
            sb.append(ins.getAddress().toString()).append(": ").append(ins.toString());
            ins = ins.getNext();
            count++;
        }
        return sb.toString();
    }

    private int countRefsTo(Address addr) {
        int c = 0;
        ReferenceIterator it = currentProgram.getReferenceManager().getReferencesTo(addr);
        while (it.hasNext()) { it.next(); c++; }
        return c;
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        String outPath = args.length > 0 ? args[0] : "anchors.json";

        long[][] anchors = new long[][] {
            {0x00FE7228L, 0}, // Engine* global (data)
            {0x0040A690L, 1}, // Engine getter (code)
            {0x0122B498L, 0}, // lua_State* global (data)
            {0x00602C60L, 1}, // luaL_register (code)
            {0x00601540L, 1}, // lua_pushcclosure (code)
            {0x005EF6D0L, 1}, // lua_setfield (code)
            {0x005E7E04L, 2}, // script-loader init call site (insn)
            {0x0065A810L, 1}, // OpenScriptLoader (code)
        };
        String[] names = new String[] {
            "g_Engine",
            "GetEngine",
            "g_lua_State",
            "luaL_register",
            "lua_pushcclosure",
            "lua_setfield",
            "ScriptLoaderInitCallSite",
            "OpenScriptLoader",
        };

        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);

        // Also check Engine+0x778 references by scanning references to 0x00FE7228 or GetEngine (0x0040A690)
        List<String> engine778Hits = new ArrayList<>();
        Address engineGlobal = toAddr(0x00FE7228L);
        Address getEngineAddr = toAddr(0x0040A690L);
        for (Address target : new Address[]{engineGlobal, getEngineAddr}) {
            ReferenceIterator rit = currentProgram.getReferenceManager().getReferencesTo(target);
            while (rit.hasNext() && engine778Hits.size() < 20) {
                Reference r = rit.next();
                Function f = getFunctionContaining(r.getFromAddress());
                if (f == null) continue;
                Instruction ins = getInstructionAt(r.getFromAddress());
                for (int step = 0; step < 12 && ins != null; step++, ins = ins.getNext()) {
                    String s = ins.toString();
                    if (s.contains("0x778")) {
                        engine778Hits.add(f.getEntryPoint().toString() + " (" + f.getName() + ") @ " + ins.getAddress() + ": " + s);
                        break;
                    }
                }
            }
        }

        try (PrintWriter pw = new PrintWriter(new FileWriter(outPath))) {
            pw.println("{");
            pw.println("  \"program\": " + esc(currentProgram.getName()) + ",");
            pw.println("  \"image_base\": " + esc("0x" + currentProgram.getImageBase().toString()) + ",");
            pw.println("  \"function_count\": " + currentProgram.getFunctionManager().getFunctionCount() + ",");
            pw.println("  \"anchors\": [");
            for (int i = 0; i < anchors.length; i++) {
                Address a = toAddr(anchors[i][0]);
                int kind = (int) anchors[i][1];
                Function f = getFunctionContaining(a);
                String symName = currentProgram.getSymbolTable().getPrimarySymbol(a) != null
                    ? currentProgram.getSymbolTable().getPrimarySymbol(a).getName() : "";
                String block = currentProgram.getMemory().getBlock(a) != null
                    ? currentProgram.getMemory().getBlock(a).getName() : "";
                String decompSnippet = "";
                if (kind == 1 && f != null) {
                    DecompileResults res = decomp.decompileFunction(f, 15, monitor);
                    if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                        String c = res.getDecompiledFunction().getC();
                        if (c.length() > 1200) c = c.substring(0, 1200) + "...";
                        decompSnippet = c;
                    }
                }
                pw.println("    {");
                pw.println("      \"expected\": " + esc(names[i]) + ",");
                pw.println("      \"va\": " + esc(String.format("0x%08X", anchors[i][0])) + ",");
                pw.println("      \"rva\": " + esc(String.format("0x%06X", anchors[i][0] - 0x00400000L)) + ",");
                pw.println("      \"block\": " + esc(block) + ",");
                pw.println("      \"ghidra_symbol\": " + esc(symName) + ",");
                pw.println("      \"function_entry\": " + esc(f != null ? "0x" + f.getEntryPoint().toString() : "") + ",");
                pw.println("      \"function_name\": " + esc(f != null ? f.getName() : "") + ",");
                pw.println("      \"xrefs_to\": " + countRefsTo(a) + ",");
                pw.println("      \"bytes\": " + esc(readBytesHex(a, 16)) + ",");
                pw.println("      \"disasm\": " + esc(kind > 0 ? disasmFirst(a, 8) : "") + ",");
                pw.println("      \"decompile\": " + esc(decompSnippet));
                pw.println("    }" + (i + 1 < anchors.length ? "," : ""));
            }
            pw.println("  ],");
            pw.println("  \"engine_0x778_hits\": [");
            for (int i = 0; i < engine778Hits.size(); i++) {
                pw.println("    " + esc(engine778Hits.get(i)) + (i + 1 < engine778Hits.size() ? "," : ""));
            }
            pw.println("  ]");
            pw.println("}");
        }
        decomp.dispose();
        println("VerifyAnchors wrote " + outPath);
    }
}

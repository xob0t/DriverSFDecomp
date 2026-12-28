// Bounded on-demand decompiler for Phase 3 native subsystem deep dives.
// Usage via ghidra/run-headless.ps1:
//   DecompileSlice.java <out.txt> <va1,va2,... | @va_list.txt> [maxFuncs=30]
// Run read-only with -noanalysis.
//@category DSF-RE

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

public class DecompileSlice extends GhidraScript {

    private static final long IMAGE_BASE = 0x00400000L;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            throw new IllegalArgumentException("Usage: DecompileSlice.java <outPath> <va1,va2,...|@listfile> [maxFuncs]");
        }
        File outFile = new File(args[0]);
        if (outFile.getParentFile() != null) outFile.getParentFile().mkdirs();
        int maxFuncs = args.length >= 3 ? Integer.parseInt(args[2]) : 100;

        List<Long> vas = new ArrayList<>();
        String spec = args[1];
        if (spec.startsWith("@")) {
            try (BufferedReader br = new BufferedReader(new FileReader(spec.substring(1)))) {
                String line;
                while ((line = br.readLine()) != null) {
                    line = line.trim();
                    if (line.isEmpty() || line.startsWith("#")) continue;
                    String tok = line.split("[\\s,]+")[0];
                    vas.add(parseHex(tok));
                }
            }
        } else {
            for (String tok : spec.split("[,\\s]+")) {
                tok = tok.trim();
                if (!tok.isEmpty()) vas.add(parseHex(tok));
            }
        }

        DecompInterface decomp = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        decomp.setOptions(opts);
        decomp.openProgram(currentProgram);

        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();

        int done = 0;
        Set<Long> seen = new LinkedHashSet<>();
        try (PrintWriter pw = new PrintWriter(new BufferedWriter(
                new OutputStreamWriter(new FileOutputStream(outFile), StandardCharsets.UTF_8)))) {
            for (Long rawVa : vas) {
                if (done >= maxFuncs) break;
                Address a = toAddr(rawVa);
                Function f = fm.getFunctionContaining(a);
                if (f == null) {
                    // Try in-memory disassembly + function creation (read-only safe; never saved)
                    disassemble(a);
                    f = createFunction(a, String.format("sub_%08x", rawVa));
                }
                if (f == null) {
                    pw.printf("===== NO FUNCTION AT 0x%08X =====%n%n", rawVa);
                    continue;
                }
                long entry = f.getEntryPoint().getOffset();
                if (!seen.add(entry)) continue;
                done++;

                pw.printf("======================================================================%n");
                pw.printf("FUNCTION %s @ VA=0x%08X RVA=0x%06X size=%d cc=%s%n",
                    f.getName(), entry, entry - IMAGE_BASE, f.getBody().getNumAddresses(), f.getCallingConventionName());
                if (rawVa != entry) {
                    pw.printf("  (requested inner address: 0x%08X)%n", rawVa);
                }

                // Callers
                Set<String> callers = new LinkedHashSet<>();
                ReferenceIterator rit = rm.getReferencesTo(f.getEntryPoint());
                while (rit.hasNext() && callers.size() < 24) {
                    Reference r = rit.next();
                    Function cf = fm.getFunctionContaining(r.getFromAddress());
                    if (cf != null) {
                        callers.add(String.format("0x%08X(%s)", cf.getEntryPoint().getOffset(), cf.getName()));
                    }
                }
                pw.println("CALLERS(" + callers.size() + "): " + String.join(", ", callers));

                // Callees
                Set<String> callees = new LinkedHashSet<>();
                InstructionIterator iit = currentProgram.getListing().getInstructions(f.getBody(), true);
                while (iit.hasNext() && callees.size() < 48) {
                    Instruction ins = iit.next();
                    if (!ins.getFlowType().isCall() && !ins.getFlowType().isJump()) continue;
                    for (Reference r : ins.getReferencesFrom()) {
                        if (r.getReferenceType().isCall() || !f.getBody().contains(r.getToAddress())) {
                            Function tf = fm.getFunctionAt(r.getToAddress());
                            if (tf != null && tf.getEntryPoint().getOffset() != entry) {
                                callees.add(String.format("0x%08X(%s)", tf.getEntryPoint().getOffset(), tf.getName()));
                            }
                        }
                    }
                }
                pw.println("CALLEES(" + callees.size() + "): " + String.join(", ", callees));

                // Decompile
                DecompileResults res = decomp.decompileFunction(f, 30, monitor);
                if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    pw.println(res.getDecompiledFunction().getC());
                } else {
                    pw.println("// DECOMPILE FAILED: " + (res != null ? res.getErrorMessage() : "null"));
                }
                pw.println();
            }
        } finally {
            decomp.dispose();
        }
        println("DecompileSlice wrote " + done + " functions to " + outFile.getAbsolutePath());
    }

    private static long parseHex(String s) {
        s = s.trim();
        if (s.startsWith("0x") || s.startsWith("0X")) s = s.substring(2);
        return Long.parseLong(s, 16);
    }
}

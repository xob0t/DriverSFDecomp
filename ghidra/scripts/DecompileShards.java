// Multi-shard bounded on-demand decompiler for Campaign D.
// Processes multiple VA-list shards inside ONE Ghidra JVM invocation (-readOnly -noanalysis).
// Usage via ghidra/run-headless.ps1:
//   DecompileShards.java <manifest.tsv> [timeoutSec=25]
// Manifest TSV lines (UTF-8, # comments ignored):
//   <outPath>\t<vaListPath>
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

public class DecompileShards extends GhidraScript {

    private static final long IMAGE_BASE = 0x00400000L;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            throw new IllegalArgumentException("Usage: DecompileShards.java <manifest.tsv> [timeoutSec]");
        }
        File manifestFile = new File(args[0]);
        int timeoutSec = args.length >= 2 ? Integer.parseInt(args[1]) : 25;

        List<String[]> jobs = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new InputStreamReader(
                new FileInputStream(manifestFile), StandardCharsets.UTF_8))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                String[] parts = line.split("\t");
                if (parts.length < 2) continue;
                jobs.add(new String[] { parts[0].trim(), parts[1].trim() });
            }
        }

        DecompInterface decomp = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        decomp.setOptions(opts);
        decomp.openProgram(currentProgram);

        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();

        int totalFuncs = 0;
        int totalShards = 0;
        try {
            for (String[] job : jobs) {
                File outFile = new File(job[0]);
                File vaFile = new File(job[1]);
                if (outFile.getParentFile() != null) outFile.getParentFile().mkdirs();

                List<Long> vas = new ArrayList<>();
                try (BufferedReader br = new BufferedReader(new InputStreamReader(
                        new FileInputStream(vaFile), StandardCharsets.UTF_8))) {
                    String line;
                    while ((line = br.readLine()) != null) {
                        line = line.trim();
                        if (line.isEmpty() || line.startsWith("#")) continue;
                        String tok = line.split("[\\s,]+")[0];
                        vas.add(parseHex(tok));
                    }
                }

                int done = 0;
                Set<Long> seen = new LinkedHashSet<>();
                try (PrintWriter pw = new PrintWriter(new BufferedWriter(
                        new OutputStreamWriter(new FileOutputStream(outFile), StandardCharsets.UTF_8)))) {
                    for (Long rawVa : vas) {
                        Address a = toAddr(rawVa);
                        Function f = fm.getFunctionContaining(a);
                        if (f == null) {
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
                            f.getName(), entry, entry - IMAGE_BASE, f.getBody().getNumAddresses(),
                            f.getCallingConventionName());
                        if (rawVa != entry) {
                            pw.printf("  (requested inner address: 0x%08X)%n", rawVa);
                        }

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

                        DecompileResults res = decomp.decompileFunction(f, timeoutSec, monitor);
                        if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                            pw.println(res.getDecompiledFunction().getC());
                        } else {
                            pw.println("// DECOMPILE FAILED: " + (res != null ? res.getErrorMessage() : "null"));
                            // Emit bounded disassembly fallback so shard analysts still have ground truth
                            InstructionIterator dit = currentProgram.getListing().getInstructions(f.getBody(), true);
                            int ic = 0;
                            while (dit.hasNext() && ic < 80) {
                                Instruction ins = dit.next();
                                pw.printf("//   0x%08X: %s%n", ins.getAddress().getOffset(), ins.toString());
                                ic++;
                            }
                        }
                        pw.println();
                    }
                }
                totalShards++;
                totalFuncs += done;
                println("DecompileShards [" + totalShards + "/" + jobs.size() + "] wrote " + done + " funcs -> " + outFile.getName());
            }
        } finally {
            decomp.dispose();
        }
        println("DecompileShards COMPLETE: shards=" + totalShards + " totalFuncs=" + totalFuncs);
    }

    private static long parseHex(String s) {
        s = s.trim();
        if (s.startsWith("0x") || s.startsWith("0X")) s = s.substring(2);
        return Long.parseLong(s, 16);
    }
}

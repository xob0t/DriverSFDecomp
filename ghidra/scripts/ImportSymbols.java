// Deterministic Ghidra symbol importer reading canonical dsf-re JSONL files.
// Applies only confirmed-static and confirmed-runtime records; never overwrites with hypotheses.
// Usage via ghidra/run-headless.ps1 -Save:
//   ImportSymbols.java <repo_root> [--dry-run]
//@category DSF-RE

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class ImportSymbols extends GhidraScript {

    private static final long IMAGE_BASE = 0x00400000L;
    private static final Pattern STR_FIELD = Pattern.compile("\"([^\"]+)\"\\s*:\\s*\"((?:\\\\.|[^\"\\\\])*)\"");

    private static Map<String, String> parseFlatStrings(String line) {
        Map<String, String> map = new HashMap<>();
        Matcher m = STR_FIELD.matcher(line);
        while (m.find()) {
            String k = m.group(1);
            String v = m.group(2).replace("\\\"", "\"").replace("\\\\", "\\");
            map.putIfAbsent(k, v);
        }
        return map;
    }

    private static String sanitizeName(String raw) {
        if (raw == null || raw.isEmpty()) return null;
        String s = raw.replace("::", "__").replace(".", "_").replaceAll("[^A-Za-z0-9_]", "_");
        if (s.isEmpty() || Character.isDigit(s.charAt(0))) s = "sym_" + s;
        if (s.length() > 120) s = s.substring(0, 120);
        return s;
    }

    private boolean isDefaultName(String name) {
        return name == null || name.startsWith("FUN_") || name.startsWith("DAT_")
            || name.startsWith("LAB_") || name.startsWith("PTR_") || name.startsWith("s_")
            || name.startsWith("u_") || name.startsWith("DWORD_") || name.startsWith("BYTE_");
    }

    private long parseRvaToVa(String rvaStr) {
        if (rvaStr == null || rvaStr.isEmpty()) return -1;
        String s = rvaStr.startsWith("0x") || rvaStr.startsWith("0X") ? rvaStr.substring(2) : rvaStr;
        return IMAGE_BASE + Long.parseLong(s, 16);
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            throw new IllegalArgumentException("Usage: ImportSymbols.java <repo_root> [--dry-run]");
        }
        File repoRoot = new File(args[0]);
        boolean dryRun = args.length >= 2 && "--dry-run".equals(args[1]);

        int applied = 0, skipped = 0, comments = 0;
        String[] relPaths = new String[] {
            "symbols/functions.jsonl",
            "symbols/globals.jsonl",
            "symbols/vtables.jsonl",
            "bindings/lua.jsonl"
        };

        SymbolTable st = currentProgram.getSymbolTable();
        for (String rel : relPaths) {
            File f = new File(repoRoot, rel);
            if (!f.exists()) continue;
            try (BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(f), StandardCharsets.UTF_8))) {
                String line;
                while ((line = br.readLine()) != null) {
                    line = line.trim();
                    if (line.isEmpty() || !line.startsWith("{")) continue;
                    Map<String, String> rec = parseFlatStrings(line);
                    String status = rec.getOrDefault("status", "");
                    if (!status.equals("confirmed-static") && !status.equals("confirmed-runtime")) {
                        skipped++;
                        continue;
                    }
                    String kind = rec.getOrDefault("kind", "");
                    String rva = rec.get("rva");
                    if ("lua_binding".equals(kind) && rec.containsKey("wrapper_rva")) {
                        rva = rec.get("wrapper_rva");
                    }
                    long va = parseRvaToVa(rva);
                    if (va < IMAGE_BASE) { skipped++; continue; }

                    String rawName = rec.get("name");
                    if ("lua_binding".equals(kind)) {
                        String full = rec.getOrDefault("lua_full_name", rawName);
                        rawName = "LuaWrap_" + full;
                    } else if ("vtable".equals(kind)) {
                        rawName = "vftable_" + rec.getOrDefault("class_name", rawName);
                    }
                    String name = sanitizeName(rawName);
                    if (name == null) { skipped++; continue; }

                    Address addr = toAddr(va);
                    String prov = rec.getOrDefault("provenance", "dsf-re");
                    String comment = "[" + status + "] " + rawName + " (" + prov + ")";

                    if (dryRun) {
                        applied++;
                        continue;
                    }

                    Function fn = currentProgram.getFunctionManager().getFunctionAt(addr);
                    if (fn != null) {
                        if (isDefaultName(fn.getName())) {
                            try {
                                fn.setName(name, SourceType.USER_DEFINED);
                                applied++;
                            } catch (Exception ignored) { skipped++; }
                        } else {
                            skipped++;
                        }
                    } else {
                        Symbol primary = st.getPrimarySymbol(addr);
                        if (primary == null || isDefaultName(primary.getName())) {
                            try {
                                st.createLabel(addr, name, SourceType.USER_DEFINED);
                                applied++;
                            } catch (Exception ignored) { skipped++; }
                        } else {
                            skipped++;
                        }
                    }

                    if (currentProgram.getListing().getComment(CodeUnit.PLATE_COMMENT, addr) == null) {
                        currentProgram.getListing().setComment(addr, CodeUnit.PLATE_COMMENT, comment);
                        comments++;
                    }
                }
            }
        }
        println(String.format("ImportSymbols (%s): applied=%d skipped=%d comments=%d",
            dryRun ? "dry-run" : "write", applied, skipped, comments));
    }
}

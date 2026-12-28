// Ghidra Type Feedback Loop importer for dsf-re (Driver: San Francisco PC 1.04).
// Stage F0 Upgrade:
//   1. Dynamically builds Ghidra structs under /dsf-re from ALL confirmed structs
//      in symbols/fields.jsonl (~1,095 classes, 9,500+ fields) with real typed
//      pointers between structs.
//   2. Builds the 0x800-byte dsf_Engine singleton directory with typed pointers
//      for every confirmed Engine service slot and types g_Engine (0x00FE7228) &
//      Engine_GetSingleton (0x0040A690).
//   3. Binds __thiscall + GhidraClass namespace (`this` = ClassName*) across all
//      confirmed __thiscall methods in symbols/functions.jsonl so Ghidra
//      decompilations render real `this->field_name` accesses across all 18,242
//      Reflections native engine functions!
//
// Usage via ghidra/run-headless.ps1 -Save:
//   ImportTypes.java <repo_root>
//@category DSF-RE

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.Namespace;
import ghidra.program.model.symbol.SourceType;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class ImportTypes extends GhidraScript {

    private static final long IMAGE_BASE = 0x00400000L;
    private static final int MAX_STRUCT_SIZE = 0x800000; // 8 MiB ceiling (covers CivilianTrafficManager 0x5CA9F4)

    private static final Pattern STR_FIELD = Pattern.compile("\"([^\"]+)\"\\s*:\\s*\"((?:\\\\.|[^\"\\\\])*)\"");
    private static final Pattern INT_FIELD = Pattern.compile("\"([^\"]+)\"\\s*:\\s*(\\d+)");
    private static final Pattern ARR_TYPE = Pattern.compile("^(.+?)\\s*\\[(\\d+|0x[0-9a-fA-F]+)\\]$");
    private static final Pattern THISCALL_SIG = Pattern.compile(
        "__thiscall\\s+[A-Za-z0-9_:]+\\s*\\(\\s*(?:const\\s+)?(?:struct\\s+)?([A-Za-z0-9_]+)\\s*\\*\\s*(?:this|self|param_1)?\\b"
    );

    private DataTypeManager dtm;
    private final CategoryPath catPath = new CategoryPath("/dsf-re");

    private DataType dtVoid, dtByte, dtSByte, dtUShort, dtShort, dtUInt, dtInt;
    private DataType dtULong, dtLong, dtFloat, dtDouble, dtPtr, dtCharPtr;
    private DataType dtVec2, dtVec3, dtVec4, dtQuat, dtMat33, dtMat44;

    private final Map<String, DataType> registeredStructs = new HashMap<>();

    private static class FieldDef {
        int offset;
        int size;
        String name;
        String ctype;
        String status;
    }

    private static Map<String, String> parseFlatStrings(String line) {
        Map<String, String> map = new HashMap<>();
        Matcher m = STR_FIELD.matcher(line);
        while (m.find()) {
            map.putIfAbsent(m.group(1), m.group(2).replace("\\\"", "\"").replace("\\\\", "\\"));
        }
        return map;
    }

    private static int parseIntField(String line, String key, int fallback) {
        Matcher m = INT_FIELD.matcher(line);
        while (m.find()) {
            if (key.equals(m.group(1))) {
                try {
                    return Integer.parseInt(m.group(2));
                } catch (NumberFormatException ignored) {
                    return fallback;
                }
            }
        }
        return fallback;
    }

    private static String sanitizeIdent(String raw) {
        if (raw == null) return "field";
        String s = raw.replaceAll("[^A-Za-z0-9_]", "_");
        if (s.isEmpty() || Character.isDigit(s.charAt(0))) s = "f_" + s;
        return s;
    }

    private static int parseHexOrDec(String s) {
        if (s == null) return -1;
        String t = s.trim();
        try {
            if (t.startsWith("0x") || t.startsWith("0X")) {
                return Integer.parseInt(t.substring(2), 16);
            }
            return Integer.parseInt(t, 10);
        } catch (NumberFormatException e) {
            return -1;
        }
    }

    private StructureDataType newStruct(String name, int size) {
        StructureDataType st = new StructureDataType(catPath, name, size, dtm);
        st.setPackingEnabled(false);
        return st;
    }

    private void putField(StructureDataType st, int offset, DataType dt, String name, String comment) {
        if (offset < 0 || dt == null) return;
        int len = dt.getLength();
        if (len <= 0) return;
        if (offset + len > st.getLength()) return;
        try {
            st.replaceAtOffset(offset, dt, len, name, comment);
        } catch (Exception ignored) {
            // Skip overlapping/out-of-bounds field silently
        }
    }

    private DataType register(DataType dt) {
        return dtm.addDataType(dt, DataTypeConflictHandler.REPLACE_HANDLER);
    }

    private DataType resolveBaseType(String raw) {
        String t = raw.trim();
        t = t.replaceFirst("^const\\s+", "").replaceFirst("^struct\\s+", "").trim();
        if (t.endsWith("*")) {
            String pointee = t.substring(0, t.length() - 1).trim();
            pointee = pointee.replaceFirst("^const\\s+", "").replaceFirst("^struct\\s+", "").trim();
            if ("char".equals(pointee)) return dtCharPtr;
            if ("Engine".equals(pointee) || "dsf_Engine".equals(pointee)) {
                DataType eng = registeredStructs.get("dsf_Engine");
                return eng != null ? new Pointer32DataType(eng) : dtPtr;
            }
            DataType target = registeredStructs.get(pointee);
            if (target == null && !pointee.startsWith("dsf_")) {
                target = registeredStructs.get("dsf_" + pointee);
            }
            return target != null ? new Pointer32DataType(target) : dtPtr;
        }
        switch (t) {
            case "bool": case "bool8_t": case "uint8_t": case "byte": case "unsigned char":
                return dtByte;
            case "int8_t": case "char": case "signed char":
                return dtSByte;
            case "uint16_t": case "unsigned short": case "wchar_t":
                return dtUShort;
            case "int16_t": case "short":
                return dtShort;
            case "uint32_t": case "unsigned int": case "DWORD": case "ptr32_t":
                return dtUInt;
            case "int32_t": case "int": case "BOOL":
                return dtInt;
            case "uint64_t": case "QWORD":
                return dtULong;
            case "int64_t":
                return dtLong;
            case "float":
                return dtFloat;
            case "double":
                return dtDouble;
            case "dsf_vec2f": return dtVec2;
            case "dsf_vec3f": return dtVec3;
            case "dsf_vec4f": return dtVec4;
            case "dsf_quatf": return dtQuat;
            case "dsf_mat33f": return dtMat33;
            case "dsf_mat44f": return dtMat44;
            default:
                DataType sub = registeredStructs.get(t);
                if (sub != null && sub.getLength() > 0 && sub.getLength() <= 0x10000) {
                    return sub;
                }
                return dtUInt;
        }
    }

    private DataType resolveFieldType(String ctype, int hintSize) {
        if (ctype == null || ctype.trim().isEmpty()) {
            if (hintSize == 1) return dtByte;
            if (hintSize == 2) return dtUShort;
            if (hintSize == 8) return dtULong;
            return dtUInt;
        }
        String s = ctype.trim();
        Matcher am = ARR_TYPE.matcher(s);
        if (am.matches()) {
            String baseStr = am.group(1).trim();
            int count = parseHexOrDec(am.group(2));
            if (count > 0 && count <= 0x20000) {
                DataType elem = resolveBaseType(baseStr);
                int elen = elem.getLength();
                if (elen > 0 && (long) elen * count <= 0x100000L) {
                    return new ArrayDataType(elem, count, elen);
                }
            }
            return dtByte;
        }
        DataType dt = resolveBaseType(s);
        // Guard against mis-sized generic fallback
        if (dt == dtUInt && hintSize == 1) return dtByte;
        if (dt == dtUInt && hintSize == 2) return dtUShort;
        if (dt == dtUInt && hintSize == 8) return dtULong;
        return dt;
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File repoRoot = args.length > 0 ? new File(args[0]) : new File(".").getAbsoluteFile();

        dtm = currentProgram.getDataTypeManager();
        dtVoid = VoidDataType.dataType;
        dtByte = UnsignedCharDataType.dataType;
        dtSByte = SignedCharDataType.dataType;
        dtShort = ShortDataType.dataType;
        dtUShort = UnsignedShortDataType.dataType;
        dtInt = IntegerDataType.dataType;
        dtUInt = UnsignedIntegerDataType.dataType;
        dtLong = LongLongDataType.dataType;
        dtULong = UnsignedLongLongDataType.dataType;
        dtFloat = FloatDataType.dataType;
        dtDouble = DoubleDataType.dataType;
        dtPtr = new Pointer32DataType(dtVoid);
        dtCharPtr = new Pointer32DataType(CharDataType.dataType);

        // 1. Register primitive math structs
        StructureDataType v2 = newStruct("dsf_vec2f", 8);
        putField(v2, 0, dtFloat, "x", null);
        putField(v2, 4, dtFloat, "y", null);
        dtVec2 = register(v2);
        registeredStructs.put("dsf_vec2f", dtVec2);

        StructureDataType v3 = newStruct("dsf_vec3f", 12);
        putField(v3, 0, dtFloat, "x", null);
        putField(v3, 4, dtFloat, "y", null);
        putField(v3, 8, dtFloat, "z", null);
        dtVec3 = register(v3);
        registeredStructs.put("dsf_vec3f", dtVec3);

        StructureDataType v4 = newStruct("dsf_vec4f", 16);
        putField(v4, 0, dtFloat, "x", null);
        putField(v4, 4, dtFloat, "y", null);
        putField(v4, 8, dtFloat, "z", null);
        putField(v4, 12, dtFloat, "w", null);
        dtVec4 = register(v4);
        registeredStructs.put("dsf_vec4f", dtVec4);

        StructureDataType qt = newStruct("dsf_quatf", 16);
        putField(qt, 0, dtFloat, "x", null);
        putField(qt, 4, dtFloat, "y", null);
        putField(qt, 8, dtFloat, "z", null);
        putField(qt, 12, dtFloat, "w", null);
        dtQuat = register(qt);
        registeredStructs.put("dsf_quatf", dtQuat);

        StructureDataType m33 = newStruct("dsf_mat33f", 36);
        putField(m33, 0, dtVec3, "row0", null);
        putField(m33, 12, dtVec3, "row1", null);
        putField(m33, 24, dtVec3, "row2", null);
        dtMat33 = register(m33);
        registeredStructs.put("dsf_mat33f", dtMat33);

        StructureDataType m44 = newStruct("dsf_mat44f", 64);
        putField(m44, 0, dtVec4, "row0", null);
        putField(m44, 16, dtVec4, "row1", null);
        putField(m44, 32, dtVec4, "row2", null);
        putField(m44, 48, dtVec4, "row3", "world position");
        dtMat44 = register(m44);
        registeredStructs.put("dsf_mat44f", dtMat44);

        // 2. Load ALL confirmed fields from symbols/fields.jsonl grouped by struct_name
        Map<String, List<FieldDef>> structFields = new LinkedHashMap<>();
        List<FieldDef> engineFields = new ArrayList<>();

        File fieldsFile = new File(repoRoot, "symbols/fields.jsonl");
        if (fieldsFile.exists()) {
            try (BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(fieldsFile), StandardCharsets.UTF_8))) {
                String line;
                while ((line = br.readLine()) != null) {
                    line = line.trim();
                    if (line.isEmpty()) continue;
                    Map<String, String> rec = parseFlatStrings(line);
                    String status = rec.getOrDefault("status", "");
                    if (!"confirmed-static".equals(status) && !"confirmed-runtime".equals(status)) continue;
                    String sname = rec.get("struct_name");
                    if (sname == null || sname.isEmpty()) continue;
                    int off = parseHexOrDec(rec.get("offset"));
                    if (off < 0 || off >= MAX_STRUCT_SIZE) continue;
                    FieldDef fd = new FieldDef();
                    fd.offset = off;
                    fd.size = parseIntField(line, "size", 4);
                    if (fd.size <= 0) fd.size = 4;
                    fd.name = sanitizeIdent(rec.getOrDefault("name", String.format("f_%x", off)));
                    fd.ctype = rec.getOrDefault("type", "uint32_t");
                    fd.status = status;
                    if ("Engine".equals(sname)) {
                        engineFields.add(fd);
                    } else {
                        String cleanStruct = sanitizeIdent(sname);
                        if (registeredStructs.containsKey(cleanStruct)) continue; // keep primitive math structs
                        structFields.computeIfAbsent(cleanStruct, k -> new ArrayList<>()).add(fd);
                    }
                }
            }
        }

        // 3. Pass 1: Pre-register placeholder structures for ALL confirmed structs + dsf_Engine
        //    so pointer references between structs resolve cleanly in Pass 2!
        Map<String, Integer> structSizes = new HashMap<>();
        for (Map.Entry<String, List<FieldDef>> e : structFields.entrySet()) {
            String sname = e.getKey();
            int maxEnd = 4;
            for (FieldDef fd : e.getValue()) {
                int end = fd.offset + Math.min(fd.size, 0x100000);
                if (end > maxEnd && end <= MAX_STRUCT_SIZE) {
                    maxEnd = end;
                }
            }
            // Align to 4 bytes
            maxEnd = (maxEnd + 3) & ~3;
            structSizes.put(sname, maxEnd);
            StructureDataType stub = newStruct(sname, maxEnd);
            registeredStructs.put(sname, register(stub));
        }
        registeredStructs.put("dsf_Engine", register(newStruct("dsf_Engine", 0x800)));

        // 4. Pass 2: Populate every struct with non-overlapping typed fields
        int structsBuilt = 0;
        int totalFieldsApplied = 0;
        for (Map.Entry<String, List<FieldDef>> e : structFields.entrySet()) {
            String sname = e.getKey();
            List<FieldDef> flist = e.getValue();
            flist.sort(Comparator.comparingInt(a -> a.offset));
            int ssize = structSizes.get(sname);
            StructureDataType st = newStruct(sname, ssize);
            Set<String> usedNames = new HashSet<>();
            int nextFree = 0;
            int placed = 0;
            for (FieldDef fd : flist) {
                if (fd.offset < nextFree) {
                    continue; // avoid overlapping container/inner-field collisions
                }
                DataType dt = resolveFieldType(fd.ctype, fd.size);
                int len = dt.getLength();
                if (len <= 0 || fd.offset + len > ssize) {
                    // Fallback to safe scalar if resolved type exceeds struct size
                    dt = (fd.size == 1) ? dtByte : (fd.size == 2) ? dtUShort : dtUInt;
                    len = dt.getLength();
                    if (fd.offset + len > ssize) continue;
                }
                // If placing this field would swallow subsequent scalar fields, fall back to a 4-byte marker or skip
                String fname = fd.name;
                if (!usedNames.add(fname)) {
                    fname = fname + "_" + Integer.toHexString(fd.offset);
                    usedNames.add(fname);
                }
                putField(st, fd.offset, dt, fname, "[" + fd.status + "] " + fd.ctype);
                nextFree = fd.offset + len;
                placed++;
                totalFieldsApplied++;
            }
            if (placed > 0) {
                registeredStructs.put(sname, register(st));
                structsBuilt++;
            }
        }

        // 5. Pass 3: Build dsf_Engine (0x800 bytes) with typed pointers to all confirmed service structs
        StructureDataType eng = newStruct("dsf_Engine", 0x800);
        engineFields.sort(Comparator.comparingInt(a -> a.offset));
        int engSlotsApplied = 0;
        Set<String> usedEngNames = new HashSet<>();
        for (FieldDef fd : engineFields) {
            if (fd.offset < 0 || fd.offset >= 0x800 || (fd.offset % 4) != 0) continue;
            String fname = fd.name;
            if (!usedEngNames.add(fname)) {
                fname = fname + "_" + Integer.toHexString(fd.offset);
                usedEngNames.add(fname);
            }
            DataType ftype = (fd.offset == 0x744) ? dtUInt : resolveBaseType(fd.ctype);
            if (fd.offset != 0x744 && !(ftype instanceof Pointer)) {
                ftype = dtPtr;
            }
            putField(eng, fd.offset, ftype, fname, "[" + fd.status + "] " + fd.ctype);
            engSlotsApplied++;
        }
        DataType dtEng = register(eng);
        registeredStructs.put("dsf_Engine", dtEng);
        DataType dtEngPtr = new Pointer32DataType(dtEng);

        // 6. Type g_Engine (0x00FE7228) and Engine_GetSingleton (0x0040A690)
        Address engineGlobalAddr = toAddr(0x00FE7228L);
        try {
            clearListing(engineGlobalAddr, engineGlobalAddr.add(3));
            createData(engineGlobalAddr, dtEngPtr);
        } catch (Exception e) {
            println("WARN typing g_Engine: " + e.getMessage());
        }

        FunctionManager fm = currentProgram.getFunctionManager();
        Function getEng = fm.getFunctionAt(toAddr(0x0040A690L));
        if (getEng != null) {
            getEng.setReturnType(dtEngPtr, SourceType.USER_DEFINED);
        }

        // 7. Pass 4: Bind __thiscall + GhidraClass namespace (`this` = ClassName*)
        //    across ALL confirmed __thiscall methods in symbols/functions.jsonl!
        //    We preserve Ghidra's recovered stack parameters and only bind `this` + CC,
        //    preventing accidental erasure of stack parameters!
        int thiscallBound = 0;
        File funcsFile = new File(repoRoot, "symbols/functions.jsonl");
        if (funcsFile.exists()) {
            try (BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(funcsFile), StandardCharsets.UTF_8))) {
                String line;
                while ((line = br.readLine()) != null) {
                    if (!line.contains("__thiscall")) continue;
                    Map<String, String> rec = parseFlatStrings(line);
                    String status = rec.getOrDefault("status", "");
                    if (!"confirmed-static".equals(status) && !"confirmed-runtime".equals(status)) continue;
                    String sig = rec.get("signature");
                    String rvaStr = rec.get("rva");
                    if (sig == null || rvaStr == null) continue;
                    Matcher sm = THISCALL_SIG.matcher(sig);
                    if (!sm.find()) continue;
                    String rawCls = sm.group(1);
                    String clsName = "Engine".equals(rawCls) ? "dsf_Engine" : rawCls;
                    if (!registeredStructs.containsKey(clsName)) {
                        if (registeredStructs.containsKey("dsf_" + clsName)) {
                            clsName = "dsf_" + clsName;
                        } else {
                            continue;
                        }
                    }
                    int rva = parseHexOrDec(rvaStr);
                    if (rva < 0x1000) continue;
                    Function fn = fm.getFunctionAt(toAddr(IMAGE_BASE + (long) rva));
                    if (fn == null) continue;
                    try {
                        Namespace clsNs = currentProgram.getSymbolTable().getNamespace(clsName, null);
                        if (clsNs == null) {
                            clsNs = currentProgram.getSymbolTable().createClass(null, clsName, SourceType.USER_DEFINED);
                        }
                        if (fn.getParentNamespace() != clsNs) {
                            fn.setParentNamespace(clsNs);
                        }
                        if (!"__thiscall".equals(fn.getCallingConventionName())) {
                            fn.setCallingConvention("__thiscall");
                        }
                        thiscallBound++;
                    } catch (Exception ignored) {
                        // Skip thunks/namespace collisions cleanly
                    }
                }
            }
        }

        // 8. Also apply explicit verified full prototypes for our 28 golden Phase 3/Wave 2 methods
        DataType dtGVPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_GameVehicle", dtVoid));
        DataType dtPvmPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_PlayerVehicleMgr", dtVoid));
        DataType dtPcmPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_PlayerControlMgr", dtVoid));
        DataType dtZtsPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_ZapTargetSelector", dtVoid));
        DataType dtZvlmPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_ZapVehicleListMgr", dtVoid));
        DataType dtPzcPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_PlayerZapController", dtVoid));
        DataType dtZszPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_ZapShieldZoneMgr", dtVoid));
        DataType dtZtcPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_ZapTimeController", dtVoid));
        DataType dtClmPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_CityLockManager", dtVoid));
        DataType dtZtmPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_PlayerZapTransitionMgr", dtVoid));
        DataType dtRsysPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_ReplaySystem", dtVoid));
        DataType dtPblobPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_ProfileBlob", dtVoid));
        DataType dtPmgrPtr = new Pointer32DataType(registeredStructs.getOrDefault("dsf_ProfileManager", dtVoid));

        Object[][] goldenMethods = new Object[][] {
            {0x008D5100L, new Pointer32DataType(dtMat44), dtGVPtr, new DataType[]{}},
            {0x008D4470L, new Pointer32DataType(dtVec4), dtGVPtr, new DataType[]{}},
            {0x008D4B50L, dtVoid, dtGVPtr, new DataType[]{}},
            {0x008D7640L, dtVoid, dtGVPtr, new DataType[]{new Pointer32DataType(dtMat44)}},
            {0x008D7F70L, dtByte, dtGVPtr, new DataType[]{dtInt}},
            {0x008D88E0L, dtVoid, dtGVPtr, new DataType[]{dtUInt, dtInt}},
            {0x007A7650L, dtVoid, dtPvmPtr, new DataType[]{new Pointer32DataType(dtGVPtr), dtInt}},
            {0x007A7BF0L, dtVoid, dtPvmPtr, new DataType[]{dtGVPtr, dtInt, dtByte}},
            {0x007A87F0L, dtVoid, dtPcmPtr, new DataType[]{dtInt}},
            {0x007A8200L, dtVoid, dtPcmPtr, new DataType[]{dtInt}},
            {0x007C28E0L, dtVoid, dtZtsPtr, new DataType[]{new Pointer32DataType(dtGVPtr)}},
            {0x007C3390L, dtByte, dtZtsPtr, new DataType[]{dtGVPtr}},
            {0x007BBC30L, dtByte, dtZvlmPtr, new DataType[]{dtGVPtr}},
            {0x007BBC60L, dtByte, dtZvlmPtr, new DataType[]{dtGVPtr}},
            {0x007CBF90L, dtVoid, dtPzcPtr, new DataType[]{dtByte}},
            {0x007B1090L, dtByte, dtZszPtr, new DataType[]{dtVec4}},
            {0x007BD970L, dtVoid, dtZtcPtr, new DataType[]{}},
            {0x007D2180L, dtByte, dtClmPtr, new DataType[]{dtVec4}},
            {0x007C24C0L, dtVoid, dtZtmPtr, new DataType[]{}},
            {0x007C2140L, dtVoid, dtZtmPtr, new DataType[]{new Pointer32DataType(dtInt), new Pointer32DataType(dtInt)}},
            {0x007393E0L, dtByte, dtRsysPtr, new DataType[]{dtInt, dtByte}},
            {0x007399E0L, dtVoid, dtRsysPtr, new DataType[]{}},
            {0x0073A720L, dtVoid, dtRsysPtr, new DataType[]{dtByte}},
            {0x0073AA90L, dtVoid, dtRsysPtr, new DataType[]{dtInt}},
            {0x0073AE00L, dtByte, dtRsysPtr, new DataType[]{dtInt}},
            {0x00503B50L, dtByte, dtPblobPtr, new DataType[]{}},
            {0x00504C60L, dtVoid, dtPmgrPtr, new DataType[]{}},
            {0x00505A10L, dtByte, dtPmgrPtr, new DataType[]{}},
        };

        int goldenApplied = 0;
        for (Object[] mt : goldenMethods) {
            long va = (Long) mt[0];
            DataType retDt = (DataType) mt[1];
            DataType thisDt = (DataType) mt[2];
            DataType[] pDts = (DataType[]) mt[3];
            Function fn = fm.getFunctionAt(toAddr(va));
            if (fn == null) continue;
            try {
                String clsName = ((Pointer) thisDt).getDataType().getName();
                Namespace clsNs = currentProgram.getSymbolTable().getNamespace(clsName, null);
                if (clsNs == null) {
                    clsNs = currentProgram.getSymbolTable().createClass(null, clsName, SourceType.USER_DEFINED);
                }
                fn.setParentNamespace(clsNs);
                List<ParameterImpl> params = new ArrayList<>();
                for (int i = 0; i < pDts.length; i++) {
                    params.add(new ParameterImpl("param_" + (i + 1), pDts[i], currentProgram));
                }
                fn.updateFunction("__thiscall", new ReturnParameterImpl(retDt, currentProgram),
                    params, Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
                goldenApplied++;
            } catch (Exception ignored) {
            }
        }

        println(String.format(
            "ImportTypes F0 complete: structs=%d, structFields=%d, Engine slots=%d, thiscallBound=%d, golden=%d/%d",
            structsBuilt, totalFieldsApplied, engSlotsApplied, thiscallBound, goldenApplied, goldenMethods.length
        ));
    }
}

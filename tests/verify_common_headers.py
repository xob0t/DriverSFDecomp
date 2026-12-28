#!/usr/bin/env python3
"""Opt-in VC9 smoke test. Only the remote compiler on dsf-build runs this TU."""
import base64
import json
import os
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]

SMOKE = r"""
#include "common/dsf_engine_slots.h"
#include "common/dsf_math.h"
#include "common/dsf_engine_slots.h"

// VC9 has neither stdint.h nor the C++11 assertion keyword. dsf_decomp.h
// already supplied the fixed-width types. Keep both adapters in this TU.
#define VC9_CHECK(cond, n) DSF_LAYOUT_ASSERT(cond, n)
#define static_assert(cond, msg) VC9_CHECK(cond, __COUNTER__)
#include "Engine.h"
#undef static_assert
#undef VC9_CHECK

DSF_LAYOUT_ASSERT(_MSC_VER == 1500, vc9);
DSF_LAYOUT_ASSERT(DSF_VA_ENGINE_GLOBAL == 0x00FE7228u, singleton_va);
DSF_LAYOUT_ASSERT(sizeof(dsf::Vec4f) == sizeof(dsf_vec4f), vector_size);
DSF_LAYOUT_ASSERT(__alignof(dsf::Vec4f) == __alignof(dsf_vec4f), vector_align);
DSF_LAYOUT_ASSERT(sizeof(dsf::Mat44f) == sizeof(dsf_mat44f), matrix_size);
DSF_LAYOUT_ASSERT(__alignof(dsf::Mat44f) == __alignof(dsf_mat44f), matrix_align);
DSF_LAYOUT_ASSERT(offsetof(dsf_mat44f, row) == 0, matrix_rows);
DSF_LAYOUT_ASSERT(offsetof(dsf::Mat44f, row3) == 3 * sizeof(dsf_vec4f), matrix_row3);
"""

REMOTE = r"""
import json, pathlib, subprocess, sys, tempfile
payload = json.load(sys.stdin)
with tempfile.TemporaryDirectory(prefix="dsf_registry_") as tmp:
    for name, contents in payload["files"].items():
        path = pathlib.Path(tmp, name)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(contents, encoding="utf-8")
    cmd = [payload["cl"], *payload["flags"], "/WX", "/I.", "smoke.cpp"]
    result = subprocess.run(cmd, cwd=tmp)
    if result.returncode:
        sys.exit(result.returncode)
    if not pathlib.Path(tmp, "smoke.obj").is_file():
        sys.exit("VC9 produced no object file")
"""


def main():
    cfg = json.loads((ROOT / "builds/compiler-flags.json").read_text(encoding="utf-8"))
    compiler = cfg["compiler"]
    files = {"stdint.h": "// Already supplied by dsf_decomp.h\n"}
    for include, names in (
        ("decomp/include", ["dsf_decomp.h", "common/PointerArgHandle.h", "common/dsf_integer_types.h",
                            "common/dsf_base.h", "common/dsf_math.h", "common/dsf_engine_slots.h"]),
        ("types/include", ["Engine.h", "dsf_types.h"]),
    ):
        for name in names:
            files[name] = (ROOT / include / name).read_text(encoding="utf-8")

    checks = []
    with (ROOT / "symbols/fields.jsonl").open(encoding="utf-8") as stream:
        for row in map(json.loads, stream):
            if row["struct_name"] == "Engine":
                name = row["name"]
                checks.append(f"DSF_LAYOUT_ASSERT(offsetof(dsf_Engine, {name}) == {row['offset']} "
                              f"&& sizeof(((dsf_Engine*)0)->{name}) == {row['size']}, slot_{name});")
    constants = re.findall(r"^\s*(\w+)\s*=\s*0x", files["common/dsf_engine_slots.h"], re.M)
    if not constants or not checks:
        raise ValueError("Missing Engine constants or symbol fields")
    anchors = [f"DSF_ENGINE_SLOT_ASSERT(dsf_Engine, {n}, {n});" for n in constants]
    files["smoke.cpp"] = SMOKE + "\n".join(checks + anchors) + "\n"
    payload = dict(cl=compiler["remote_cl"], flags=cfg["flags"], files=files)
    script = base64.b64encode(REMOTE.encode()).decode()
    command = f"""{compiler['remote_python']} -c "import base64;exec(base64.b64decode('{script}'))" """
    result = subprocess.run(["ssh", "-o", "BatchMode=yes", os.environ.get("DSF_BUILD_HOST", "dsf-build"), command],
                            input=json.dumps(payload).encode())
    if result.returncode:
        raise SystemExit(result.returncode)
    print(f"VC9 passed {len(checks)} Engine layout checks and {len(anchors)} shared offsets.")


if __name__ == "__main__":
    main()

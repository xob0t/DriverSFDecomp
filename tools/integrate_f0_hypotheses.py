#!/usr/bin/env python3
"""Integrate Campaign F Stage F0 hypothesis resolutions into symbols/functions.jsonl."""
from __future__ import annotations

import glob
import json
import re
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
FUNCS_PATH = REPO / "symbols" / "functions.jsonl"
SHARD_GLOB = str(REPO / "work" / "campaign_f" / "hyp_shard_*_resolved.json")
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_:~<>]*$")


def main() -> None:
    rows = [json.loads(l) for l in FUNCS_PATH.read_text(encoding="utf-8").splitlines() if l.strip()]
    by_va = {r["va"].lower(): r for r in rows}

    resolutions = {}
    for p in sorted(glob.glob(SHARD_GLOB)):
        items = json.loads(Path(p).read_text(encoding="utf-8"))
        for it in items:
            va = it["va"].lower()
            resolutions[va] = it

    print(f"Loaded {len(resolutions)} resolutions across 6 shards.")

    # Collect names of non-targeted functions first so we guarantee 0 duplicate names
    used_names: dict[str, str] = {}
    for r in rows:
        va = r["va"].lower()
        if va not in resolutions or r.get("status") != "hypothesis":
            used_names[r["name"]] = va

    promoted = 0
    kept = 0
    renamed = 0
    disambiguated = 0

    for r in rows:
        va = r["va"].lower()
        if va not in resolutions or r.get("status") != "hypothesis":
            continue
        res = resolutions[va]
        act = res.get("action", "keep")
        new_name = (res.get("name") or r["name"]).strip()
        if not IDENT_RE.match(new_name):
            new_name = r["name"]
        if new_name in used_names and used_names[new_name] != va:
            suffix = f"_{int(va, 16):08X}"
            new_name = f"{new_name}{suffix}"
            disambiguated += 1
        used_names[new_name] = va

        if new_name != r["name"]:
            r["name"] = new_name
            renamed += 1

        if res.get("signature"):
            r["signature"] = res["signature"].strip()
        if res.get("notes"):
            r["notes"] = res["notes"].strip()
        if res.get("evidence"):
            ev_obj = r.get("evidence")
            if not isinstance(ev_obj, dict):
                ev_obj = {"static": [], "runtime": []}
            ev_obj.setdefault("static", [])
            ev_obj.setdefault("runtime", [])
            ev_str = str(res["evidence"]).strip()
            if ev_str and ev_str not in ev_obj["static"]:
                ev_obj["static"].append(ev_str)
            r["evidence"] = ev_obj

        if act == "promote":
            r["status"] = "confirmed-static"
            promoted += 1
        else:
            kept += 1

    # Verify zero duplicate names globally
    names = [r["name"] for r in rows]
    assert len(names) == len(set(names)), f"Duplicate names found: {len(names) - len(set(names))}"

    FUNCS_PATH.write_text(
        "\n".join(json.dumps(r, ensure_ascii=False) for r in rows) + "\n",
        encoding="utf-8",
    )
    print(f"F0 integration complete: promoted={promoted}, kept={kept}, renamed={renamed}, disambiguated={disambiguated}")
    statuses = {}
    for r in rows:
        statuses[r["status"]] = statuses.get(r["status"], 0) + 1
    print("New statuses:", statuses)


if __name__ == "__main__":
    main()

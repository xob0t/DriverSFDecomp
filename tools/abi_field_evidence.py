"""Validate the nested observations in a saved ABI report without a compiler."""
from collections import Counter
import re


def validate_fields(report, ledger=None):
    """Reconstruct adjacent spans and array arithmetic, optionally checking PC ledger rows."""
    groups, spans, owners, references, provenance = Counter(), set(), set(), set(), set()
    same_origin = 0
    for finding in report["findings"]:
        exact, array = "field_parts" in finding, "field_array" in finding
        if not (exact or array):
            if finding["code"] == "field-layout":
                groups["other"] += 1
            continue

        def require(ok, msg):
            if not ok:
                raise ValueError(f"{finding['name']}: {msg}")

        def integer(value):
            return type(value) is int and value >= 0

        require(exact != array and finding["code"] == "field-layout" and finding["level"] == "uncertain",
                "invalid nested evidence classification")
        match = re.fullmatch(r"offset/size (0x[0-9a-f]+)/([0-9]+) vs database (0x[0-9a-f]+)/([0-9]+)",
                             finding["detail"])
        require(match, "missing field extents")
        base, size, db_base, db_size = (int(v, 0) for v in match.groups())
        require(base == db_base and 0 < db_size < size, "not a nested width comparison")
        spelling, sep, field = finding["name"].rpartition(".")
        require(spelling and sep and field, "missing field owner")
        owner = spelling if "::" in spelling else spelling.removeprefix("dsf_")
        if exact:
            parts = finding["field_parts"]
            require(isinstance(parts, list) and len(parts) >= 2, "missing nested parts")
            cursor = base
            for part in parts:
                require(isinstance(part, dict) and integer(part.get("size")) and part["size"] > 0
                        and integer(part.get("offset")) and part["offset"] == cursor
                        and isinstance(part.get("member"), str), "invalid nested boundary")
                cursor += part["size"]
            require(parts[0]["size"] == db_size and cursor == base + size, "nested extent disagreement")
            groups["exact"] += 1
            owners.add(owner)
        else:
            a = finding["field_array"]
            require(isinstance(a, dict) and all(integer(a.get(k)) for k in
                    ("source_slots", "ledger_slots", "stride", "source_count_offset", "ledger_count_offset")),
                    "invalid array dimensions")
            count = a["ledger_count_offset"]
            source = a["source_count_offset"]
            require(a.get("owner") in (owner, "dsf_" + owner)
                    and a["source_slots"] > a["ledger_slots"] > 0
                    and a["stride"] * a["ledger_slots"] == db_size
                    and base + a["stride"] * a["source_slots"] == source == base + size - 4
                    and count in (base + db_size, source)
                    and a.get("kind") == ("capacity-mismatch" if count == source else "count-offset-mismatch"),
                    "array storage or count disagreement")
            parts = [dict(site=a.get("array_site"), symbol=a.get("array_symbol"), offset=base, size=db_size),
                     dict(site=a.get("count_site"), symbol=a.get("count_symbol"), offset=count, size=4)]
            groups["array"] += 1

        sites = []
        origins = set()
        for part in parts:
            site, symbol = part.get("site"), part.get("symbol")
            require(isinstance(site, str) and re.fullmatch(r"symbols/fields\.jsonl:[1-9][0-9]*", site)
                    and isinstance(symbol, str) and symbol.strip(), "invalid ledger citation")
            sites.append(site)
            if ledger is None:
                continue
            row = ledger.get(site)
            require(isinstance(row, dict) and row.get("build") == "pc-1.04" and row.get("kind") == "field"
                    and row.get("status") in ("confirmed-static", "confirmed-runtime")
                    and isinstance(row.get("provenance"), str) and row["provenance"].strip(),
                    f"unconfirmed or missing ledger evidence at {site}")
            offset = row.get("offset")
            if isinstance(offset, str):
                offset = int(offset, 0)
            require(row.get("struct_name") in ((owner,) if "::" in owner else (owner, "dsf_" + owner))
                    and row.get("name") == symbol and integer(offset) and offset == part["offset"]
                    and integer(row.get("size")) and row["size"] == part["size"],
                    f"ledger operand mismatch at {site}")
            origins.add(row["provenance"])
            provenance.add(row["provenance"])
        require(len(set(sites)) == len(sites) and len(finding["sites"]) == 2
                and [s for s in finding["sites"] if s.startswith("symbols/")] == sites[:1],
                "duplicate or unrelated ledger citation")
        if ledger is not None:
            require(len({ledger[s]["struct_name"] for s in sites}) == 1, "mixed ledger owners")
            if array:
                signature = ledger[sites[0]].get("type")
                require(isinstance(signature, str), "missing array declaration")
                bound = re.fullmatch(r"[a-zA-Z_]\w*\s*\*?\s*\[([1-9][0-9]*)\]", signature.strip())
                require(bound and int(bound[1]) == a["ledger_slots"]
                        and ledger[sites[0]]["struct_name"] == a["owner"]
                        and ledger[sites[1]].get("type") in ("int32_t", "uint32_t"),
                        "array declaration mismatch")
            same_origin += len(origins) == 1
        references.update(sites)
        if exact:
            spans.add(tuple(sites))
    totals = dict(groups=groups, distinct_nested_spans=len(spans), nested_owners=len(owners),
                  ledger_lines=len(references))
    if ledger is not None:
        totals.update(provenance_labels=len(provenance), single_label_findings=same_origin)
    return totals

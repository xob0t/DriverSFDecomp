"""Offline, diagnostic-only join of validated CI and verify_relocs reports.

The CI inventory counts COFF sites. The verifier can observe the same site
at several image addresses, each with its own base and verification status.
Address agreement says nothing about the validity of a binding or its ABI.
"""
from collections import Counter, defaultdict

if __package__:
    from .ci_compile_link_diag import estimate_ownership, symbol_key
else:
    from ci_compile_link_diag import estimate_ownership, symbol_key


def _inventory(report):
    owners = defaultdict(list)
    index = defaultdict(list)
    externals = set()
    referrers = defaultdict(set)
    by_name = {name: [] for name in sorted(report["unresolved"])}
    for unit in report["units"]:
        path = unit["path"]
        coff = unit.get("coff")
        if not coff:
            continue
        for definition in coff["definitions"]:
            if definition["section"] > 0:
                owners[path, definition["name"]].append(definition)
            if definition.get("binding") in ("external", "common"):
                externals.add((path, definition["name"]))
        weak_defaults = set(coff.get("weak", {}).values())
        for name, sites in coff["undefined"].items():
            # Match symbol_index: a weak fallback with no direct uses
            # contributes no file/name pair, unlike a site-less external.
            if not sites and name in weak_defaults:
                continue
            if sites or name in by_name:
                externals.add((path, name))
            if name not in by_name:
                continue
            referrers[name].add(path)
            for site in sites:
                row = dict(site, owner_file=path, observations=[])
                by_name[name].append(row)
                index[path, site["section"], site["section_offset"], site["type"], name].append(row)
    for name, record in report["unresolved"].items():
        if sorted(record["referrers"]) != sorted(referrers[name]):
            raise ValueError(f"{name}: unresolved referrers disagree with COFF")
    return owners, index, by_name, externals


def _site_key(obs, section, section_offset):
    return obs["owner_file"], section, section_offset, obs["relocation"], obs["symbol"]


def _owner_key(obs, owners):
    # For slots, file/function identify the caller that reached the table.
    # The COFF section belongs to the table's defining TU. The verifier's
    # "section" describes the destination in the PE and cannot identify it.
    path = obs["owner_file"]
    definitions = owners.get((path, obs["owner"]))
    if not definitions:
        return None, "missing_owner"
    if "owner_section" in obs:
        definitions = [d for d in definitions if d["section"] == obs["owner_section"]
                       and d["value"] == obs["owner_offset"]]
        if not definitions:
            return None, "owner_location_mismatch"
    if "owner_scope" in obs:
        # The binding of the owner and the binding of the referenced
        # symbol are independent. A static function can call an external.
        scope = obs["owner_scope"]
        binding = "static" if scope else "external"
        definitions = [d for d in definitions if scope in ("", path) and d.get("binding") == binding]
        if not definitions:
            return None, "owner_scope_mismatch"
    if len(definitions) != 1:
        return None, "ambiguous_owner"
    owner = definitions[0]
    start = int(obs["owner_va"], 16)
    code = obs["source"] == ".text"
    if owner["function"] != code:
        return None, "owner_kind_mismatch"
    if code and (obs["file"] != path or int(obs["function"], 16) != start):
        return None, "caller_mismatch"
    delta = int(obs["va"], 16) - start
    if delta < 0:
        return None, "negative_offset"
    return _site_key(obs, owner["section"], owner["value"] + delta), None


def _locate(obs, owners, index):
    key, reason = _owner_key(obs, owners)
    if reason:
        return None, reason
    rows = index.get(key)
    if not rows:
        return None, "missing_site"
    if len(rows) != 1:
        return None, "ambiguous_site"
    row = rows[0]
    start = int(obs["owner_va"], 16)
    if "caller" in row and (obs["source"] != ".text" or int(row["caller"], 16) != start
                            or row["offset"] != int(obs["va"], 16) - start):
        return None, "caller_mismatch"
    return row, None


def _coverage(total, joined):
    if not total:
        return "no_sites"
    if not joined:
        return "none"
    return "full" if joined == total else "partial"


_IDENTITY = {"binding_scope", "owner_scope", "owner_section", "owner_offset"}
_UNBOUND = {"switch_base", "switch_entry", "string", "float", "double", "simd", "constant", "table"}


def _has_static(owners, target):
    return any(d.get("binding") == "static" for d in owners.get(target, ()))


def _external(obs, version, owners, index, externals):
    # v4 uses "" for external linkage, a TU for internal linkage and
    # null for unbound labels and literals. v3 did not record linkage.
    if version == 3 and not _IDENTITY.isdisjoint(obs):
        raise ValueError("v3 observation includes v4 linkage or owner location")
    if version == 4 and not _IDENTITY.issubset(obs):
        raise ValueError("missing v4 linkage or owner location")
    if obs["kind"] in _UNBOUND:
        return False

    target = obs["owner_file"], obs["symbol"]
    scope = obs.get("binding_scope", "")
    if version == 3 and target not in externals:
        # Only a static definition in the owning TU proves a local-only
        # target. Missing or mixed evidence must still go through _locate.
        return not _has_static(owners, target)
    if version == 4 and scope:
        # A local binding would discard this observation before the join.
        # Check the exact COFF slot, including for cross-TU table walks.
        delta = int(obs["va"], 16) - int(obs["owner_va"], 16)
        key = _site_key(obs, obs["owner_section"], obs["owner_offset"] + delta)
        if delta >= 0 and key in index and not _has_static(owners, target):
            raise ValueError(f"local binding_scope for {obs['symbol']} at unresolved COFF site {obs['va']} "
                             f"without a static definition in {obs['owner_file']}")
    return scope == ""


def _target_support(result, unjoined):
    """Describe support for a base, never for the provider or its ABI.

    Repeated table walks count once per COFF site. A review flag can coexist
    with a verified local target, even when the overall binding has failed.
    """
    verified = reviewed = failed = binding_errors = 0
    overall_failure = False
    for site in result["sites"]:
        rows = site["observations"]
        verified += bool(rows) and all(r["target_status"] == "verified" and r.get("evidence") for r in rows)
        reviewed += any(r.get("review") for r in rows)
        failed += any(r["target_status"] == "failed" for r in rows)
        binding_errors += any(r.get("binding_error") for r in rows)
        overall_failure |= any(r["status"] == "failed" for r in rows)
    if result.get("candidate", {}).get("contradicted") or any(
            s.get("comparison") == "disagree" for s in result["sites"]):
        state = "contradicted"
    elif binding_errors or len(result["bases"]) > 1:
        state = "conflicting"
    elif failed or overall_failure:
        state = "failed"
    elif unjoined:
        state = "unjoined"
    elif not result["joined_sites"]:
        state = "unobserved"
    elif result["coverage"] != "full":
        state = "partial"
    elif verified == result["total_sites"]:
        state = "corroborated"
    else:
        state = "address_only"
    return dict(state=state, locally_verified_sites=verified, local_failure_sites=failed,
                binding_error_sites=binding_errors, review_sites=reviewed)


def join_reloc_evidence(report, raw):
    """Return JSON-ready summary, unresolved details and unjoined observations.

    Inputs are the full CI report and raw verifier JSON, already validated by
    the caller. Neither input is modified. Each CI target is compared at its
    own site with every addend-adjusted verifier base. Any different base is
    a disagreement, even if another observation agrees. Name candidates are
    evaluated separately, including those with only partial coverage. A
    candidate with no observations has no contradiction and no support.
    Coverage distinguishes symbols with no COFF sites (no_sites) from
    symbols for which none of the sites had observations (none).

    lookup_collisions groups the CI spelling keys used for candidate
    lookup, which can flatten scopes and discard signature information.
    shared_bases lists observed external decorations at the same base.
    Neither group is a LINK fallback rule or evidence for another name.
    """
    owners, index, by_name, externals = _inventory(report)
    # Derive address peers from observations, never from the unchecked
    # aliases summary. Neither peers nor CI lookup keys participate in joins.
    peers = defaultdict(set)
    spellings = defaultdict(list)
    unjoined = []
    for obs in raw["sites"]:
        if not _external(obs, raw.get("verifier_version"), owners, index, externals):
            continue
        name = obs["symbol"]
        if name not in by_name:
            # v3 omits binding_scope even for statics. Require a COFF
            # external in this object before citing a non-unresolved peer.
            if (obs["owner_file"], name) in externals:
                peers[obs["base"]].add(name)
            continue
        row, reason = _locate(obs, owners, index)
        detail = {k: obs[k] for k in ("file", "function", "source", "owner", "owner_va", "va",
                                      "owner_scope", "owner_section", "owner_offset", "binding_scope",
                                      "addend", "base", "kind", "status", "target_status", "evidence",
                                      "target_errors", "binding_error", "review") if k in obs}
        if reason:
            unjoined.append(dict(detail, reason=reason, symbol=obs["symbol"],
                                 owner_file=obs["owner_file"], relocation=obs["relocation"]))
        else:
            row["observations"].append(detail)
            peers[obs["base"]].add(name)

    unjoined.sort(key=lambda r: (r["symbol"], r["owner_file"], r["owner"], r["owner_va"], r["va"],
                                 r["file"], r["function"]))
    unjoined_names = {r["symbol"] for r in unjoined}
    unresolved = {}
    coverage = Counter()
    comparisons = Counter()
    candidates = []
    total = joined = observations = multiple = 0
    for name, sites in by_name.items():
        sites.sort(key=lambda s: (s["owner_file"], s["section"], s["section_offset"], s["type"]))
        bases = set()
        covered = 0
        for site in sites:
            rows = site["observations"]
            rows.sort(key=lambda r: (r["owner_va"], r["va"], r["owner"], r["base"], r["file"], r["function"]))
            covered += bool(rows)
            observations += len(rows)
            multiple += len(rows) > 1
            site_bases = {int(r["base"], 16) for r in rows}
            bases.update(site_bases)
            if "target" in site:
                comparison = "unobserved"
                if site_bases:
                    comparison = "agree" if site_bases == {int(site["target"], 16)} else "disagree"
                site["comparison"] = comparison
                comparisons[comparison] += 1
        total += len(sites)
        joined += covered
        state = _coverage(len(sites), covered)
        coverage[state] += 1
        result = unresolved[name] = dict(coverage=state, total_sites=len(sites), joined_sites=covered,
                                         bases=[f"0x{base:08X}" for base in sorted(bases)], sites=sites)
        record = report["unresolved"][name]
        result["referrers"] = sorted(record["referrers"])
        result["lookup_key"] = symbol_key(name)
        spellings[result["lookup_key"]].append(name)
        # Archived CI reports predate the estimated_owner fields. Apply the
        # same CI-only estimate without feeding any observed bases back in.
        if "estimated_owner" in record:
            result["estimated_owner"] = record["estimated_owner"]
            result["ownership_reason"] = record.get("ownership_reason", record["evidence"])
        else:
            result["estimated_owner"], result["ownership_reason"] = estimate_ownership(
                name, record.get("category"), record["evidence"], record["targets"])
        if record.get("aliases"):
            result["link_aliases"] = record["aliases"]
        if record["evidence"] == "unique_name_candidate":
            target, = record["targets"]
            contrary = bases - {int(target["va"], 16)}
            candidate = dict(va=target["va"], landed="landed_symbol" in target,
                             contradicted=bool(contrary),
                             contradicting_bases=[f"0x{base:08X}" for base in sorted(contrary)])
            result["candidate"] = candidate
            candidates.append(candidate)
        result["target_support"] = _target_support(result, name in unjoined_names)

    landed = [c for c in candidates if c["landed"]]
    shared_bases = {base: sorted(names) for base, names in sorted(peers.items())
                    if len(names) > 1 and not names.isdisjoint(by_name)}
    lookup_collisions = {key: names for key, names in sorted(spellings.items()) if len(names) > 1}
    summary = dict(
        unresolved_names=len(unresolved),
        referrer_pairs=sum(len(r["referrers"]) for r in unresolved.values()),
        coverage={k: coverage[k] for k in ("full", "partial", "none", "no_sites")},
        sites=total, joined_sites=joined, uncovered_sites=total - joined,
        observations=observations, multiple_observation_sites=multiple,
        ci_target_sites=sum(comparisons.values()),
        ci_targets={k: comparisons[k] for k in ("agree", "disagree", "unobserved")},
        name_candidates=len(candidates), contradicted_candidates=sum(c["contradicted"] for c in candidates),
        landed_candidates=len(landed), contradicted_landed_candidates=sum(c["contradicted"] for c in landed),
        shared_bases=len(shared_bases), lookup_collisions=len(lookup_collisions),
        mixed_lookup_collisions=sum(len({b for n in names for b in unresolved[n]["bases"]}) > 1
                                    for names in lookup_collisions.values()),
        candidate_support=dict(Counter(r["target_support"]["state"] for r in unresolved.values()
                                       if "candidate" in r)),
        unknown_owner_support=dict(Counter(r["target_support"]["state"] for r in unresolved.values()
                                           if r["estimated_owner"] == "unknown")),
        unjoined_observations=dict(Counter(r["reason"] for r in unjoined)),
    )
    return dict(summary=summary, unresolved=unresolved, unjoined=unjoined,
                shared_bases=shared_bases, lookup_collisions=lookup_collisions)

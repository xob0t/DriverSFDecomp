"""Run independent offline Python suites from the repo root, in separate interpreters."""
import argparse
from concurrent.futures import FIRST_COMPLETED, ThreadPoolExecutor, wait
import os
from pathlib import Path
import subprocess
import sys


# Keep setup and any shared-output steps in run_all.ps1, outside this list.
SECTIONS = (
    ("=== 4. Offline MSVC compile and link diagnostic fixtures ===", (
        "test_match_batch.py",
        "test_ci_compile_link_diag.py",
        "test_ci_compiler_agreement.py",
        "test_ci_link_agreement.py",
        "test_ci_reloc_evidence.py",
        "test_reconcile_link.py",
        "test_provider_sections.py",
        "test_provider_joins.py",
        "test_compare_link_providers.py",
        "test_triage_unobserved_sites.py",
        "test_ci_baseline.py",
        "test_ci_provider_inventory.py",
        "test_ci_unmapped_regression.py",
        "test_ci_site_identity.py",
        "test_ci_comdat.py",
    )),
    ("=== 5. Relocation Target Verification (Offline Fixtures) ===", (
        "test_verify_relocs.py",
        "test_local_bss.py",
        "test_local_rdata.py",
        "test_verify_crt.py",
        "test_reloc_listing.py",
        "test_listing_offsets.py",
        "test_listing_owners.py",
        "test_reloc_inputs.py",
        "test_provider_extents.py",
        "test_compare_reloc_audits.py",
        "test_compare_v4_replays.py",
        "test_ledger_delta.py",
        "test_vtable_delta.py",
        "test_device_field.py",
        "test_filter_worker.py",
    )),
    ("=== 6. Relocation Bypass Proof & Addend Tests (Offline) ===", (
        "test_reloc_bypass_proof.py",
    )),
    ("=== 7. Canonical Type Registry & Layout Audit ===", (
        "test_type_registry.py",
        "test_registry_equivalence.py",
        "test_registry_methods.py",
        "test_registry_callbacks.py",
        "test_compare_registry_issues.py",
        "test_registry_operand_identity.py",
        "test_registry_odr.py",
        "test_triage_registry.py",
        "test_reconcile_registry.py",
        "test_quality_registry_identity.py",
        "test_triage_layouts.py",
        "test_quality_nested_layouts.py",
        "test_shared_layouts.py",
    )),
    ("=== 8. Cross-TU ABI, Signature & Packing Audit ===", (
        "test_audit_abi_signatures.py",
        "test_abi_array_compatibility.py",
        "test_abi_parameter_cv.py",
        "test_abi_markers.py",
        "test_abi_inputs.py",
        "test_abi_dependencies.py",
        "test_abi_linkage_evidence.py",
        "test_compare_abi_audits.py",
        "test_abi_field_evidence.py",
    )),
    ("=== 9. Decomp Source Quality & REMATCH Audit ===", (
        "test_audit_decomp_quality.py",
        "test_quality_boundary_integrity.py",
        "test_quality_hygiene.py",
        "test_quality_history.py",
        "test_quality_reviews.py",
        "test_quality_provenance.py",
        "test_quality_snapshot.py",
        "test_audit_size_boundaries.py",
    )),
    ("=== 10. Progress Dashboard & Landing Record Validation ===", (
        "test_dashboard.py",
        "test_dashboard_regressions.py",
        "test_dashboard_ci_values.py",
        "test_dashboard_raw_ci.py",
        "test_verify_baselines.py",
        "test_dashboard_literals.py",
        "test_dashboard_slots.py",
        "test_local_slot_evidence.py",
        "test_dashboard_owners.py",
        "test_v4_snapshot.py",
    )),
    ("=== 11. UB, Artificial Layout & False-Positive Audit ===", (
        "test_audit_ub_false_positives.py",
        "test_ub_flow.py",
        "test_ub_inputs.py",
        "test_compare_ub_audits.py",
        "test_ub_sentinel.py",
        "test_ub_unsigned_guards.py",
        "test_ub_guards.py",
    )),
)


def run_suite(name):
    return subprocess.run(
        [sys.executable, str(Path("tests") / name)],
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
        env={**os.environ, "PYTHONDONTWRITEBYTECODE": "1"},
    )


def run_sections(sections, jobs):
    """Refill either free slot, but report in list order and stop on the first failure."""
    names = []
    headings = {}
    for heading, suites in sections:
        headings[len(names)] = heading
        names.extend(suites)

    pending = {}
    completed = {}
    failed = False
    next_index = 0
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        for report, name in enumerate(names):
            if report in headings:
                print(headings[report], flush=True)
            while report not in completed:
                while not failed and next_index < len(names) and len(pending) < jobs:
                    pending[pool.submit(run_suite, names[next_index])] = next_index
                    next_index += 1
                done, _ = wait(pending, return_when=FIRST_COMPLETED)
                for future in done:
                    index = pending.pop(future)
                    completed[index] = future
                    if future.exception() or future.result().returncode:
                        failed = True

            result = completed.pop(report).result()
            sys.stdout.buffer.write(result.stdout)
            sys.stdout.buffer.flush()
            if result.returncode:
                print(f"{name} failed with {result.returncode}", flush=True)
                return result.returncode
    return 0


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, choices=(1, 2), default=2)
    args = parser.parse_args()
    # Live relocation tests already parallelize their own remote work.
    jobs = 1 if os.environ.get("DSF_RELOC_LIVE") == "1" else args.jobs
    sys.exit(run_sections(SECTIONS, jobs))

# libsi32 Documentation Harmonization Package

| Field | Value |
| ----- | ----- |
| Status | Ready for maintainer use |
| Date | 2026-05-29 |
| Prepared by | Independent functional audit team |
| Runtime baseline | Official GNU and Clang audit logs are clean at `11975` checks / `0` failures / `PASS` per toolchain |
| Open scope | 4 Minor documentation/public-source discrepancies |
| Folder purpose | Maintainer-facing package for closing the remaining open documentation findings without weakening the independent audit |

## Scope

This folder is a self-contained maintainer handoff bundle for the **remaining documentation-only open problems** in the current `libsi32` audit workspace.

It does **not** modify the source-bearing public artifacts under `production/docs/` or `production/{gnu,clang}/include/si32/`. Instead, it tells maintainers exactly:

- which public artifacts must be harmonized,
- what wording conflicts are still open,
- which findings require a simple alignment versus a contract decision,
- what evidence must come back for independent re-review.

## Open problems covered

| Priority | Finding | Module / symbol | Why it is still open | Likely closure type |
| --- | --- | --- | --- | --- |
| 1 | `FND-SEC-001` | `si32_secd` / `si32_sec_correct_32_f` | SRS `SEC_003` requires `SI32_ERROR_OUT_OF_RANGE` for uncorrectable double-bit errors, while API/header text defines success-plus-flag signaling through `*is_double_error`. | Contract decision + harmonization |
| 2 | `FND-SCH-001` | `si32_schedule` / `si32_sch_age_of_information_f` | SRS/TTM require a **non-negative** age, while API/header text says only `now - sample_time` / `now - produced_at` and leaves `now < sample_time` undefined. | Alignment to current normative contract |
| 3 | `FND-RNG-003` | `si32_range` / `si32_rng_ramp_f` | SRS/TTM define a bound-based ramp `(x, lo, hi)`, while API/header text defines a linear ramp `(value, slope, offset)`. | Contract decision + harmonization |
| 4 | `FND-EVL-001` | `si32_eventlog` / `si32_evl_window_hash_f` | SRS/TTM/API/header `@post` say `XOR fold`, while GNU/Clang header `@brief` still says `CRC-like hash`. | Header wording alignment |

## What is in this folder

- `artifact_update_matrix.md`  
  Patch-ready maintainer guidance for every open finding, including exact artifact families to edit, recommended wording, and decision branches where the contract is still split.

- `maintainer_response_template.md`  
  A fill-in response artifact for the maintainer resubmission. It captures owner, target release, chosen closure path, changed public artifacts, GNU/Clang package identifiers, and closure rationale.

## How maintainers should use this package

1. Freeze the current runtime-clean baseline and open one maintainer-owned work item for each open `FND-*`.
2. Use `artifact_update_matrix.md` to update the **source-bearing** public artifacts:
   - `production/docs/SRS-LIBSI32-001_System-Requirements-Specification.md`
   - `production/docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md`
   - `production/docs/API-LIBSI32-001_Complete-Function-Reference.md`
   - `production/gnu/include/si32/*.h`
   - `production/clang/include/si32/*.h`
3. Keep GNU and Clang public deliverables aligned.
4. If the chosen closure path changes runtime/package behavior, rerun the independent GNU and Clang audit suites and preserve the clean baseline.
5. Fill `maintainer_response_template.md` and return it with package identifiers, source-bearing change references, before/after wording excerpts, and any approval references needed for normative changes.

## Closure rules

A finding is **not** closed unless all of the following are true:

- SRS, TTM, API reference, GNU headers, and Clang headers agree on one coherent contract for the symbol.
- The maintainer package states whether the fix is `Documentation-only` or `Runtime-impacting`.
- GNU and Clang package identifiers/checksums are supplied for the harmonized public artifacts.
- If a current normative statement was revised rather than aligned to, the package includes the change-control / safety-board approval reference.
- If runtime/package behavior changed, fresh rerun evidence preserves the current clean runtime baseline.

## Non-goals

This folder is **not** intended to:

- close findings by citing observed implementation behavior alone,
- edit generated outputs such as `production/doxygen/` directly,
- weaken audit expectations to fit an ambiguous contract,
- accept aggregate maintainer statements like `all findings remediated` without row-level evidence.

## Reference baseline

This package is aligned with the current independent audit baseline:

- `plan/combined_bug_report.md`
- `plan/maintainer_handoff.md`
- `plan/maintainer_response_review.md`
- `plan/results/audit_results_gnu.log`
- `plan/results/audit_results_clang.log`

If maintainers return a complete evidence-backed package from this folder, the remaining open problems can be re-reviewed cleanly instead of by archaeological dig. A small mercy for everyone involved.

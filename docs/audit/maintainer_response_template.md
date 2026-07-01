# libsi32 Maintainer Response Template

| Field | Value |
| ----- | ----- |
| Status | Ready to fill |
| Date | 2026-05-29 |
| Intended use | Maintainer resubmission artifact for closing the 4 remaining documentation findings |
| Package basis | `to_maintainers/README.md`, `to_maintainers/artifact_update_matrix.md`, `plan/combined_bug_report.md` |

## Global response metadata

- Maintainer response date:
- Source revision / branch / merge request:
- GNU public package ID / checksum:
- Clang public package ID / checksum:
- Requirement / change-control approval references:
- Changed public artifacts:
- Runtime impact summary:
- Maintainer rerun log bundle:
- Residual global restrictions:

## Use instructions

- Keep **all 4 finding sections** below. Do not delete a finding section even if maintainers believe it is obsolete.
- Fill every maintainer-owned field before claiming closure.
- If a finding uses a decision path from `artifact_update_matrix.md`, record the chosen path explicitly.
- If the chosen path revises the current normative contract rather than aligning lower-level wording to it, include the approval reference.
- If the maintainer package changes runtime/package behavior, provide fresh rerun evidence preserving the current clean GNU/Clang baseline.

## Preferred status vocabulary

Preferred `Maintainer status` values:

- `Documentation updated`
- `Needs safety-board decision`
- `Partially addressed`
- `Not reproducible in maintainer environment`
- `Deferred with rationale`

If another status is used, define it clearly in the section.

## Required fields for every finding

Every finding section below shall include:

- `Chosen closure path`
- `Maintainer status`
- `Owner`
- `Target release`
- `Root-cause class`
- `Chosen normative contract`
- `Authority basis / approval reference`
- `Impact scope`
- `Runtime impact`
- `Affected public artifacts updated`
- `Source-bearing change references`
- `Regression references`
- `GNU evidence`
- `Clang evidence`
- `Public documentation references`
- `Exact post-fix wording summary`
- `Residual risk / rationale`
- `Closure rationale`

---

## `FND-SEC-001` — `si32_secd` / `si32_sec_correct_32_f`

- Priority: `1`
- Current discrepancy: SRS `SEC_003` requires `SI32_ERROR_OUT_OF_RANGE` for uncorrectable double-bit errors, while API/header text defines success-plus-flag signaling through `*is_double_error`.
- Expected decision: choose one coherent double-error reporting mechanism and one explicit output-state rule.
- Chosen closure path (`SEC-A`, `SEC-B`, or explicit custom path):
- Maintainer status:
- Owner:
- Target release:
- Root-cause class:
- Chosen normative contract:
- Authority basis / approval reference:
- Impact scope:
- Runtime impact:
- Affected public artifacts updated:
- Source-bearing change references:
- Regression references:
- GNU evidence:
- Clang evidence:
- Public documentation references:
- Exact post-fix wording summary:
- Residual risk / rationale:
- Closure rationale:

---

## `FND-SCH-001` — `si32_schedule` / `si32_sch_age_of_information_f`

- Priority: `2`
- Current discrepancy: SRS/TTM require a non-negative age, while API/header wording leaves the `now < sample_time` boundary undefined.
- Expected decision: state one explicit `now < sample_time` rule across all public artifacts.
- Chosen closure path (`SCH-A` or explicit custom path):
- Maintainer status:
- Owner:
- Target release:
- Root-cause class:
- Chosen normative contract:
- Authority basis / approval reference:
- Impact scope:
- Runtime impact:
- Affected public artifacts updated:
- Source-bearing change references:
- Regression references:
- GNU evidence:
- Clang evidence:
- Public documentation references:
- Exact post-fix wording summary:
- Residual risk / rationale:
- Closure rationale:

---

## `FND-RNG-003` — `si32_range` / `si32_rng_ramp_f`

- Priority: `3`
- Current discrepancy: SRS/TTM define a bound-based ramp `(x, lo, hi)`, while API/header text defines a linear ramp `(value, slope, offset)`.
- Expected decision: choose one coherent public interface and one coherent output law.
- Chosen closure path (`RNG-A`, `RNG-B`, or explicit custom path):
- Maintainer status:
- Owner:
- Target release:
- Root-cause class:
- Chosen normative contract:
- Authority basis / approval reference:
- Impact scope:
- Runtime impact:
- Affected public artifacts updated:
- Source-bearing change references:
- Regression references:
- GNU evidence:
- Clang evidence:
- Public documentation references:
- Exact post-fix wording summary:
- Residual risk / rationale:
- Closure rationale:

---

## `FND-EVL-001` — `si32_eventlog` / `si32_evl_window_hash_f`

- Priority: `4`
- Current discrepancy: GNU/Clang header `@brief` text says `CRC-like hash`, while SRS, TTM, API, and header `@post` text say `XOR fold`.
- Expected decision: align the remaining header brief text to the chosen public terminology.
- Chosen closure path (`EVL-A` or explicit custom path):
- Maintainer status:
- Owner:
- Target release:
- Root-cause class:
- Chosen normative contract:
- Authority basis / approval reference:
- Impact scope:
- Runtime impact:
- Affected public artifacts updated:
- Source-bearing change references:
- Regression references:
- GNU evidence:
- Clang evidence:
- Public documentation references:
- Exact post-fix wording summary:
- Residual risk / rationale:
- Closure rationale:

## Submission checklist

- [ ] All 4 current findings are still present as sections in this response.
- [ ] The global response metadata block is filled in.
- [ ] Every finding states its chosen closure path.
- [ ] Every finding states whether the fix is `Documentation-only` or `Runtime-impacting`.
- [ ] GNU and Clang public package identifiers/checksums are supplied.
- [ ] Source-bearing change references are supplied for each changed public artifact set.
- [ ] Before/after wording excerpts are available for every changed artifact.
- [ ] Any required approval reference for normative contract change is supplied.
- [ ] If runtime/package behavior changed, fresh rerun evidence preserves the clean GNU/Clang baseline.

This template is intentionally boring. Boring is good when closure evidence needs to survive independent review.

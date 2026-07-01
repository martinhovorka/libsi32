# Artifact Update Matrix for Remaining Documentation Findings

| Field | Value |
| ----- | ----- |
| Status | Maintainer action matrix |
| Date | 2026-05-29 |
| Scope | `FND-SEC-001`, `FND-SCH-001`, `FND-RNG-003`, `FND-EVL-001` |
| Runtime baseline | Independent GNU and Clang audit logs currently clean at `11975` checks / `0` failures / `PASS` per toolchain |

## How to use this matrix

- Use this file only against the **source-bearing** public artifacts.
- Do not close a finding by editing only one artifact family.
- Where a finding has two decision paths, pick **one** path and update **all** affected public artifacts consistently.
- If the chosen path revises the current normative contract instead of aligning lower-level wording to it, include the formal approval reference in the maintainer response.

---

## `FND-SEC-001` — `si32_secd` / `si32_sec_correct_32_f`

### Why `FND-SEC-001` is open

The current public-source set disagrees on how `si32_sec_correct_32_f` reports an **uncorrectable double-bit error**:

- SRS `SEC_003` requires `SI32_ERROR_OUT_OF_RANGE`.
- API and GNU/Clang headers define a success-path model using `*is_double_error`.

This is the highest-risk remaining documentation issue because it changes the caller-visible error-handling protocol.

### Decision gate for `FND-SEC-001`

Choose **one** coherent published contract:

| Path | Meaning | Approval requirement | Runtime risk |
| --- | --- | --- | --- |
| **SEC-A** | Align API/header text to the current SRS error-code contract | None beyond ordinary documentation alignment if the runtime already matches | Medium to high if runtime/package behavior also needs to change |
| **SEC-B** | Revise SRS/TTM to the current success-plus-flag public API/header model | Formal normative change approval required | Low to medium if the runtime already follows the success-plus-flag model |

### Path `SEC-A` — align to current SRS error-code signaling

**Recommended exact public contract if this path is chosen:**

- `si32_sec_correct_32_f` returns `SI32_ERROR_OUT_OF_RANGE` for an uncorrectable double-bit error.
- On that negative return, output parameters are **not modified** per the published global error-handling contract.
- `*is_double_error` is not used as the primary reporting mechanism for the double-error path.

| Artifact | Current public wording | Required update if choosing `SEC-A` |
| --- | --- | --- |
| `production/docs/SRS-LIBSI32-001_System-Requirements-Specification.md` (`SEC_003`) | `Functions SHALL return SI32_ERROR_OUT_OF_RANGE for uncorrectable double-bit errors...` | Keep this rule; optionally strengthen the row to state that output parameters are unchanged on the negative return. |
| `production/docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` (`SEC_003`) | Generic double-error coverage row | Update the trace row wording so it explicitly expects `SI32_ERROR_OUT_OF_RANGE` and unchanged outputs on the double-error path. |
| `production/docs/API-LIBSI32-001_Complete-Function-Reference.md` function row | `Correct a single-bit error in a 32-bit data word using the syndrome.` | Expand the description to state that uncorrectable double-bit errors return `SI32_ERROR_OUT_OF_RANGE`. |
| `production/gnu/include/si32/si32_secd.h` `@return` | `SI32_SUCCESS or SI32_ERROR_NULL_POINTER.` | Change to `SI32_SUCCESS`, `SI32_ERROR_NULL_POINTER`, or `SI32_ERROR_OUT_OF_RANGE` if an uncorrectable double-bit error is detected. |
| `production/gnu/include/si32/si32_secd.h` `@post` | On success, `*corrected` contains corrected word; `*is_double_error` is `SI32_TRUE` if a double-bit error was detected. | Replace with: `On SI32_SUCCESS, *corrected contains the corrected 32-bit word and *is_double_error is SI32_FALSE. On SI32_ERROR_OUT_OF_RANGE, output parameters are not modified.` |
| `production/gnu/include/si32/si32_secd.h` caller note / hazard table | Caller must check `is_double_error` after every call. | Reword so callers treat `SI32_ERROR_OUT_OF_RANGE` as the double-error indicator; remove or narrow the success-plus-flag wording. |
| `production/clang/include/si32/si32_secd.h` matching sections | Same as GNU | Apply the same updates as GNU. |

### Path `SEC-B` — revise normative sources to the success-plus-flag model

**Recommended exact public contract if this path is chosen:**

- `si32_sec_correct_32_f` returns `SI32_SUCCESS` for structurally valid inputs.
- If an uncorrectable double-bit error is detected, `*is_double_error` is set to `SI32_TRUE`.
- The public artifacts must also state exactly what happens to `*corrected` on that path. The recommended low-ambiguity rule is: `*corrected` is set to the input `data` word unchanged.

| Artifact | Current public wording | Required update if choosing `SEC-B` |
| --- | --- | --- |
| `production/docs/SRS-LIBSI32-001_System-Requirements-Specification.md` (`SEC_003`) | Requires `SI32_ERROR_OUT_OF_RANGE` | Replace with explicit success-plus-flag wording, including the chosen `*corrected` rule on double-error detection. |
| `production/docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` (`SEC_003`) | Generic double-error coverage row | Update the trace row wording so it expects `SI32_SUCCESS`, `*is_double_error == SI32_TRUE`, and the chosen `*corrected` behavior. |
| `production/docs/API-LIBSI32-001_Complete-Function-Reference.md` function row | Single-bit correction only | Expand description to describe double-error detection via `*is_double_error`. |
| `production/gnu/include/si32/si32_secd.h` `@return` | `SI32_SUCCESS or SI32_ERROR_NULL_POINTER.` | Keep the return set if it remains correct, but add precise wording that double-bit detection is reported on the success path. |
| `production/gnu/include/si32/si32_secd.h` `@post` | Success-path flag wording exists, but `*corrected` behavior is not fully resolved as a published contract | State one exact rule for `*corrected` on double-error detection; do not leave this implicit. |
| `production/gnu/include/si32/si32_secd.h` caller note / hazard table | Caller must check `is_double_error` after every call | Keep this only if the same rule is now present in SRS, TTM, API, GNU, and Clang artifacts. |
| `production/clang/include/si32/si32_secd.h` matching sections | Same as GNU | Apply the same updates as GNU. |

### Independent acceptance gate for `FND-SEC-001`

- One published return/signaling mechanism across SRS, TTM, API, GNU headers, and Clang headers.
- One explicit published rule for output-state behavior on the double-error path.
- If `SEC-B` is chosen, the maintainer response includes the approval reference for revising the current normative contract.

---

## `FND-SCH-001` — `si32_schedule` / `si32_sch_age_of_information_f`

### Why `FND-SCH-001` is open

The normative sources say the function returns a **non-negative age**, but the API/header wording does not define what happens when `now < sample_time`.

### Recommended closure mode for `FND-SCH-001`

Align all public artifacts to the current normative intent by stating the boundary rule explicitly.

### Recommended exact public contract for `FND-SCH-001`

- `si32_sch_age_of_information_f` returns `0` when `now < sample_time`.
- Otherwise it returns `now - sample_time`.
- It returns `SI32_ERROR_NULL_POINTER` when `result` is `NULL`.

| Artifact | Current public wording | Recommended update |
| --- | --- | --- |
| `production/docs/SRS-LIBSI32-001_System-Requirements-Specification.md` (`SCH_008`) | `... SHALL return the non-negative age now - sample_time ...` | Strengthen to: `si32_sch_age_of_information_f` SHALL return `0` when `now < sample_time`; otherwise it SHALL return `now - sample_time`. It SHALL return `SI32_ERROR_NULL_POINTER` when `result` is `NULL`. |
| `production/docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` (`SCH_008`) | Same non-negative-age wording as SRS | Mirror the strengthened SRS wording exactly. |
| `production/docs/API-LIBSI32-001_Complete-Function-Reference.md` function row | `Compute age of information as now - produced_at.` | Replace with: `Compute the non-negative age of information as max(0, now - sample_time).` |
| `production/gnu/include/si32/si32_schedule.h` `@brief` | `Compute age of information as now - produced_at.` | Replace with: `Compute the non-negative age of information as max(0, now - sample_time).` |
| `production/gnu/include/si32/si32_schedule.h` detail line | `Computes now - sample_time.` | Replace with: `If now < sample_time, *result is set to 0; otherwise *result is set to now - sample_time.` |
| `production/clang/include/si32/si32_schedule.h` matching sections | Same as GNU | Apply the same updates as GNU. |

### Independent acceptance gate for `FND-SCH-001`

- No remaining `produced_at` versus `sample_time` wording split for this symbol.
- One explicit `now < sample_time` rule across all public artifact families.
- If maintainers instead choose raw signed subtraction, the response must include the approval reference for revising the current normative non-negative-age contract.

---

## `FND-RNG-003` — `si32_range` / `si32_rng_ramp_f`

### Why `FND-RNG-003` is open

This symbol has a full **interface-level contract split**:

- SRS/TTM define a bound-based ramp over `(x, lo, hi)`.
- API and GNU/Clang headers define a linear ramp over `(value, slope, offset)`.

This finding cannot be closed by changing a single adjective; maintainers must choose one contract and publish it consistently.

### Decision gate for `FND-RNG-003`

| Path | Meaning | Approval requirement | Runtime risk |
| --- | --- | --- | --- |
| **RNG-A** | Align API/header public contract to the current SRS/TTM bound-based ramp | None beyond ordinary alignment if the runtime already matches | Medium if runtime/package behavior also needs to change |
| **RNG-B** | Revise SRS/TTM to the current API/header linear-ramp contract | Formal normative change approval required | Low if the runtime already matches the API/header model |

### Path `RNG-A` — align API/header to the current SRS/TTM contract

**Recommended exact public contract if this path is chosen:**

- Parameters are published as `(x, lo, hi)`.
- Return value is `0` when `x < lo`, `x - lo` when `lo <= x <= hi`, and `hi - lo` when `x > hi`.

| Artifact | Current public wording | Required update if choosing `RNG-A` |
| --- | --- | --- |
| `production/docs/SRS-LIBSI32-001_System-Requirements-Specification.md` (`RNG_026`) | Already defines bound-based ramp | Keep the requirement; optionally add explicit parameter names `x`, `lo`, `hi` if helpful. |
| `production/docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` (`RNG_026`) | Same as SRS | Keep aligned with SRS wording. |
| `production/docs/API-LIBSI32-001_Complete-Function-Reference.md` function row | `si32_rng_ramp_f(value, slope, offset)` — `Linear ramp function: max(0, slope * value + offset).` | Replace with: ``si32_rng_ramp_f(x, lo, hi)`` — `Bounded ramp: 0 when x < lo, x - lo when lo <= x <= hi, and hi - lo when x > hi.` |
| `production/gnu/include/si32/si32_range.h` signature / docs | Parameters named `value`, `slope`, `offset`; brief describes linear ramp | Rename documentation/signature parameter names to `x`, `lo`, `hi` where source-bearing public artifacts allow it, and replace the brief text with the bound-based law. |
| `production/clang/include/si32/si32_range.h` signature / docs | Same as GNU | Apply the same updates as GNU. |

### Path `RNG-B` — revise SRS/TTM to the current API/header contract

**Recommended exact public contract if this path is chosen:**

- Parameters are published as `(value, slope, offset)`.
- Return value is `max(0, slope * value + offset)`.

| Artifact | Current public wording | Required update if choosing `RNG-B` |
| --- | --- | --- |
| `production/docs/SRS-LIBSI32-001_System-Requirements-Specification.md` (`RNG_026`) | Bound-based ramp `(x, lo, hi)` | Replace with: `si32_rng_ramp_f(value, slope, offset)` SHALL return `max(0, slope * value + offset)`. |
| `production/docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` (`RNG_026`) | Same bound-based wording as SRS | Mirror the revised SRS wording exactly. |
| `production/docs/API-LIBSI32-001_Complete-Function-Reference.md` function row | Already linear-ramp wording | Keep, but make sure the phrasing matches the final SRS/TTM text exactly. |
| `production/gnu/include/si32/si32_range.h` signature / docs | Already linear-ramp wording | Keep, but make sure the brief text matches the final SRS/TTM text exactly. |
| `production/clang/include/si32/si32_range.h` signature / docs | Same as GNU | Keep aligned with GNU. |

### Independent acceptance gate for `FND-RNG-003`

- One parameter naming scheme across SRS, TTM, API, GNU headers, and Clang headers.
- One output law across the full public source set.
- If `RNG-B` is chosen, the maintainer response includes the approval reference for revising the current normative contract.

---

## `FND-EVL-001` — `si32_eventlog` / `si32_evl_window_hash_f`

### Why `FND-EVL-001` is open

This is the smallest remaining discrepancy: SRS, TTM, API, and header `@post` text already agree that the primitive computes an **XOR fold**, but the GNU/Clang header `@brief` still says **CRC-like hash**.

### Recommended closure mode for `FND-EVL-001`

Align the GNU and Clang header brief text to the currently published normative contract.

### Recommended exact public contract for `FND-EVL-001`

- The primitive is described as a deterministic XOR fold over the most recent `window_size` log entries.

| Artifact | Current public wording | Recommended update |
| --- | --- | --- |
| `production/docs/SRS-LIBSI32-001_System-Requirements-Specification.md` (`EVL_008`) | `deterministic XOR fold` | No change needed. |
| `production/docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` (`EVL_008`) | `deterministic XOR fold` | No change needed. |
| `production/docs/API-LIBSI32-001_Complete-Function-Reference.md` function row | `XOR-fold a window of recent log entries for tamper detection.` | No change needed unless maintainers want exact phrase matching with headers. |
| `production/gnu/include/si32/si32_eventlog.h` `@brief` | `Compute a CRC-like hash over a log window for tamper detection.` | Replace with: `Compute the deterministic XOR fold of a log window for tamper detection.` |
| `production/gnu/include/si32/si32_eventlog.h` `@post` | `*hash contains the XOR fold of the most recent window_size entries.` | No change needed. |
| `production/clang/include/si32/si32_eventlog.h` `@brief` | Same as GNU | Apply the same update as GNU. |
| `production/clang/include/si32/si32_eventlog.h` `@post` | Same as GNU | No change needed. |

### Independent acceptance gate for `FND-EVL-001`

- No remaining mixed `CRC-like hash` versus `XOR fold` wording for this symbol across the public source set.
- GNU and Clang headers carry the same final wording.

---

## Evidence expected back from maintainers

For every finding, the maintainer response should include:

1. The chosen closure path (`SEC-A` / `SEC-B`, `RNG-A` / `RNG-B`, or equivalent explicit decision).
2. Source-bearing change references (commit IDs, merge requests, patch IDs, or equivalent).
3. Before/after wording excerpts for each changed public artifact.
4. GNU and Clang public package identifiers/checksums carrying the harmonized artifacts.
5. A runtime-impact statement:
   - `Documentation-only`, or
   - `Runtime-impacting` with fresh rerun evidence preserving the current clean baseline.
6. Any approval reference required for a normative contract change.

This matrix is designed to make the maintainer fix package deterministic: fewer interpretive dance moves, more reviewable evidence.

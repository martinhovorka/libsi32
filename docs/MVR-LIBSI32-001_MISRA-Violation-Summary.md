@page mvr_page MISRA Violation Summary

# MISRA C:2012 Violation Summary

| Field | Value |
| ----- | ----- |
| Document ID | MVR-LIBSI32-001 |
| Version | 1.0.0 |
| Date | 2026-05-28 |
| Status | Active |
| Classification | Safety-Critical |
| Integrity Levels | DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS-E-ST-40C Cat A, NASA-STD-8739.8 Class A |
| Approval Authority | _Pending -- Safety Review Board_ |
| Configuration Item | CI-LIBSI32-MVR |
| Prepared By | libsi32 Documentation Maintainers |

---

Analysis of `artifacts/cppcheck-misra.log` produced by `run_cppcheck.sh`.

| Metric | Value |
| --- | --- |
| Files analysed | 75 |
| Total diagnostics | 5 810 |
| MISRA C:2012 findings | 4 162 |
| Native cppcheck findings | 1 648 |
| Default suppressions | 2 |
| Inline suppressions | 0 |

All MISRA findings are severity **style** (cppcheck MISRA-addon mapping).

Default suppressions in `run_cppcheck.sh`: `variableScope, checkersReport`.

---

## MISRA C:2012 Rules Triggered

| Rule | Findings | Files | Classification | Description | Justification | Safety Impact |
| --- | --: | --: | --- | --- | --- | --- |
| 15.5 | 2 590 | 75 | Advisory | A function should have a single point of exit at the end | Defensive guard clauses and deliberate early returns are used throughout fallible APIs to keep error handling explicit, shallow, and reviewable; forcing a single exit would increase nesting and obscure safety checks. | Low and controlled impact; the deviation improves readability of fail-fast safety checks, and the affected functions remain covered by tests, static analysis, and code review. |
| 8.7 | 1 572 | 75 | Advisory | Functions and objects should not be defined with external linkage if they are referenced in only one translation unit | Public API functions intentionally use external linkage because they are declared in public headers for integrator consumption; cppcheck analyzes the library in isolation and cannot observe external application references. | No adverse safety impact; external linkage is required for the published API surface and is constrained by the documented interface, naming convention, and integration/build verification. |

### Rule 15.5 -- Single point of exit (2 590 findings)

Most Rule 15.5 findings come from defensive guard clauses and other deliberate multi-exit patterns in
fallible APIs (`si32_error_t`) and helper/classification functions. This is an intentional design pattern
in the codebase and is handled via documented deviation rationale.

### Rule 8.7 -- External linkage scope (1 572 findings)

All library functions are declared with external linkage in public headers and
implemented in separate `.c` translation units. cppcheck analyses the library in
isolation (without consuming application code), so externally visible API functions
are flagged as referenced in only one translation unit.

---

## Native cppcheck Findings

These are non-MISRA diagnostics from cppcheck's built-in checks.

| Check ID | Findings | Description |
| --- | --: | --- |
| unusedFunction | 1 572 | Function is never called (library analysed without consumers) |
| unreadVariable | 76 | Variable is assigned a value that is never used (pre-existing; exposed by cache-free re-analysis on 2026-05-28) |

---

## Per-File MISRA Finding Counts

| File | Total | 15.5 | 8.7 |
| --- | --: | --: | --: |
| src/si32_access.c | 13 | 5 | 8 |
| src/si32_algorithm.c | 58 | 36 | 22 |
| src/si32_angle.c | 34 | 24 | 10 |
| src/si32_arithmetic_checked.c | 83 | 50 | 33 |
| src/si32_arithmetic_saturating.c | 40 | 21 | 19 |
| src/si32_arithmetic_wrapping.c | 30 | 12 | 18 |
| src/si32_array.c | 52 | 36 | 16 |
| src/si32_bist.c | 20 | 9 | 11 |
| src/si32_bit_operations.c | 121 | 66 | 55 |
| src/si32_bitmap.c | 73 | 52 | 21 |
| src/si32_bitwise.c | 56 | 33 | 23 |
| src/si32_buffer.c | 73 | 54 | 19 |
| src/si32_byte_encoding.c | 116 | 76 | 40 |
| src/si32_calibrate.c | 39 | 29 | 10 |
| src/si32_comparison.c | 37 | 14 | 23 |
| src/si32_comqueue.c | 17 | 10 | 7 |
| src/si32_constant_time.c | 90 | 38 | 52 |
| src/si32_constants.c | 16 | 5 | 11 |
| src/si32_control.c | 54 | 29 | 25 |
| src/si32_convert.c | 49 | 28 | 21 |
| src/si32_cryptography.c | 100 | 57 | 43 |
| src/si32_decimal.c | 86 | 66 | 20 |
| src/si32_diag.c | 38 | 26 | 12 |
| src/si32_dimunits.c | 28 | 19 | 9 |
| src/si32_division.c | 66 | 51 | 15 |
| src/si32_e2e.c | 27 | 13 | 14 |
| src/si32_embedded.c | 116 | 57 | 59 |
| src/si32_endian.c | 24 | 12 | 12 |
| src/si32_error_coding.c | 44 | 22 | 22 |
| src/si32_eventlog.c | 23 | 16 | 7 |
| src/si32_fault.c | 38 | 22 | 16 |
| src/si32_fixed.c | 96 | 69 | 27 |
| src/si32_fsm.c | 37 | 21 | 16 |
| src/si32_geometry.c | 66 | 45 | 21 |
| src/si32_graphics.c | 51 | 21 | 30 |
| src/si32_health.c | 46 | 31 | 15 |
| src/si32_integrity.c | 27 | 18 | 9 |
| src/si32_interval.c | 44 | 26 | 18 |
| src/si32_kalman.c | 35 | 20 | 15 |
| src/si32_lin.c | 14 | 6 | 8 |
| src/si32_linalg.c | 84 | 57 | 27 |
| src/si32_math.c | 159 | 109 | 50 |
| src/si32_misra.c | 14 | 6 | 8 |
| src/si32_ml.c | 124 | 77 | 47 |
| src/si32_multiprecision.c | 88 | 65 | 23 |
| src/si32_nav.c | 32 | 20 | 12 |
| src/si32_network.c | 89 | 50 | 39 |
| src/si32_number_theory.c | 187 | 150 | 37 |
| src/si32_numerics.c | 50 | 34 | 16 |
| src/si32_physics.c | 125 | 80 | 45 |
| src/si32_power.c | 32 | 18 | 14 |
| src/si32_primitives.c | 78 | 41 | 37 |
| src/si32_protected.c | 20 | 11 | 9 |
| src/si32_protocol.c | 49 | 23 | 26 |
| src/si32_pwm.c | 36 | 23 | 13 |
| src/si32_queue.c | 40 | 27 | 13 |
| src/si32_random.c | 32 | 19 | 13 |
| src/si32_range.c | 70 | 50 | 20 |
| src/si32_rational.c | 52 | 41 | 11 |
| src/si32_redundancy.c | 46 | 31 | 15 |
| src/si32_safestate.c | 20 | 12 | 8 |
| src/si32_schedule.c | 55 | 37 | 18 |
| src/si32_secd.c | 22 | 12 | 10 |
| src/si32_serialization.c | 70 | 54 | 16 |
| src/si32_signal.c | 92 | 53 | 39 |
| src/si32_slew.c | 24 | 16 | 8 |
| src/si32_space.c | 14 | 5 | 9 |
| src/si32_stack.c | 24 | 15 | 9 |
| src/si32_stats.c | 78 | 57 | 21 |
| src/si32_supervision.c | 40 | 22 | 18 |
| src/si32_time.c | 47 | 26 | 21 |
| src/si32_tmr.c | 18 | 9 | 9 |
| src/si32_units.c | 62 | 35 | 27 |
| src/si32_vision.c | 82 | 43 | 39 |
| src/si32_watchdog.c | 30 | 17 | 13 |

---

## Amendment: 2026-05-28 Remediation of Non-Documented MISRA Violations

A targeted source remediation was completed on 2026-05-28 to eliminate all MISRA
C:2012 violations outside the two documented deviations (Rule 15.5 and Rule 8.7).
Prior to this remediation, 31 additional findings across five rules existed in
15 source files.

| Violation | Findings fixed | Files affected | Root cause | Fix pattern |
| --- | --: | --: | --- | --- |
| MISRA 10.8 | 20 | 9 | Cast of composite expression to wider essential type | Introduced unsigned intermediate variable; cast result separately |
| MISRA 10.1 | 4 | 2 | Shift applied to signed operand | Extract unsigned value first; shift as unsigned; cast result |
| MISRA 17.8 | 5 | 2 | Function parameter modified within body | Introduced local copy variable for mutations |
| MISRA 12.2 | 1 | 1 | Shift amount not demonstrably in range | Extracted validated width to named `si32_u32_t shift` variable; range proved to cppcheck from prior `[1,31]` guard |
| MISRA 12.1 | 1 | 1 | Operator precedence ambiguity | Added explicit parentheses |

Files modified: `si32_bist.c`, `si32_bit_operations.c`, `si32_constant_time.c`,
`si32_decimal.c`, `si32_diag.c`, `si32_dimunits.c`, `si32_embedded.c`,
`si32_error_coding.c`, `si32_multiprecision.c`, `si32_protocol.c`,
`si32_random.c`, `si32_schedule.c`, `si32_signal.c`, `si32_supervision.c`,
`si32_time.c`.

Following the remediation, `run_cppcheck.sh` was updated to hard-fail (exit code 2)
when any MISRA finding outside Rule 15.5 or Rule 8.7 is detected.

The Rule 15.5 count increased by 63 (2527 → 2590) because additional local
intermediate variables introduced early-return guard paths in the affected
functions.

A cache-free re-analysis (2026-05-28) also revealed 76 pre-existing
`unreadVariable` native cppcheck findings spread across 26 source files.  These
are pre-existing code-quality observations that were masked by the cppcheck
analysis cache in all prior runs; they are not MISRA violations and do not affect
any QA gate.  They are documented here for completeness and will be triaged in a
separate work item.

@page ism_page Integration Safety Manual

# Integration Safety Manual -- libsi32

| Field | Value |
| ----- | ----- |
| Document ID | ISM-LIBSI32-001 |
| Version | 1.0.2 |
| Date | 2026-05-25 |
| Status | Active |
| Classification | Safety-Critical |
| Integrity Levels | DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS-E-ST-40C Cat A, NASA-STD-8739.8 Class A |
| Approval Authority | _Pending -- Safety Review Board_ |
| Configuration Item | CI-LIBSI32-ISM |
| Prepared By | libsi32 Documentation Maintainers |

---

## Purpose

This document provides integration guidance required for safe deployment of the libsi32
library in safety-critical systems. It satisfies the requirements of ISO 26262-6 Sec.9.4.4
(Safety Manual for Software Components) and DO-178C Sec.11.10 (User Documentation).

---

## 1. Scope and Applicability

| Property | Value |
| -------- | ----- |
| Library | libsi32 v1.0.0 |
| Language | ISO C99 (strict, no extensions) |
| Target Safety Levels | DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A |
| Architecture | 32-bit signed int (`sizeof(int) == 4`), two's complement signed integers |
| Endianness | Endian-neutral (except si32_endian.h, si32_byte_encoding.h, si32_serialization.h) |
| Dynamic Allocation | None |
| Global Mutable State | None |
| Floating-Point | Not used |
| Recursion | None |

---

## 2. Environmental Assumptions

The integrator SHALL verify that the target environment satisfies:

1. **Word Size:** `sizeof(int) == 4` (required by `si32_i32_t` static assertions).
2. **Two's Complement:** Signed integers use two's complement representation.
3. **64-bit Arithmetic:** `long long` is exactly 64 bits (used for widening checks).
4. **Compiler:** ISO C99 conformant. The library uses no compiler-specific extensions
   in its public API. GCC `__attribute__` annotations are guarded by `#ifdef __GNUC__`
   and degrade to no-ops on other compilers.
5. **No Standard Library:** The library does not include any C standard library headers
   (`<stdlib.h>`, `<string.h>`, `<math.h>`, etc.) in its source.
6. **Stack:** All functions have bounded O(1) stack usage. No function calls itself
   or any other library function recursively.
7. **Memory:** No heap allocation. All data flows through parameters.

---

## 3. Error Handling Contract

### 3.1 Return Value Protocol

All fallible functions return `si32_error_t`. The caller SHALL check the return value
before using any output parameter.

| Return Value | Meaning | Output Parameters |
| ------------ | ------- | ----------------- |
| `SI32_SUCCESS` (0) | Operation succeeded | Valid, well-defined result written |
| Any negative value | Error detected | NOT modified (unchanged-on-error guarantee) |

Complete error code enumeration (`si32_error_t` values defined in `si32_types.h`):

| Code | Value | Meaning |
| ---- | ----- | ------- |
| `SI32_SUCCESS` | 0 | Operation completed successfully |
| `SI32_ERROR_NULL_POINTER` | -1 | A required pointer argument was NULL |
| `SI32_ERROR_OUT_OF_RANGE` | -2 | Index, position, shift, or width outside valid range |
| `SI32_ERROR_OVERFLOW` | -3 | Result exceeds representable range of `si32_t` |
| `SI32_ERROR_INVALID_ARGUMENT` | -4 | Parameter combination is logically invalid (e.g., min > max) |
| `SI32_ERROR_DIVIDE_BY_ZERO` | -5 | Division or modulus with zero divisor |
| `SI32_ERROR_DOMAIN` | -6 | Input outside mathematical domain (e.g., sqrt of negative) |
| `SI32_ERROR_NOT_FOUND` | -7 | No valid result exists in representable range |
| `SI32_ERROR_NOT_INVERTIBLE` | -8 | Modular inverse does not exist (gcd != 1) |
| `SI32_ERROR_INVALID_FORMAT` | -9 | Input data has invalid encoding (e.g., BCD nibble > 9) |
| `SI32_ERROR_TRUNCATED` | -10 | Input buffer ended before a full value could be decoded |
| `SI32_ERROR_CONVERGENCE` | -11 | Iterative method failed to converge within iteration limit |

### 3.2 Error Check Order

Functions validate inputs in a deterministic order:

1. NULL pointer checks (all pointer params)
2. Domain/argument validation (e.g., lo <= hi, divisor != 0)
3. Overflow/range detection (arithmetic bounds)
4. Computation (only reached if all checks pass)

### 3.3 Ignoring Return Values

**WARNING:** Ignoring a `si32_error_t` return value is a programming error. Output
parameters may contain stale, uninitialized, or incorrect data if the return value
is not checked. Static analysis tools should be configured to warn on discarded
`si32_error_t` values.

### 3.4 Pure Functions

Functions marked `SI32_ATTR_CONST` or `SI32_ATTR_PURE` that return values directly
(not via pointer) cannot fail. They have no error path and always produce a valid result.

---

## 4. Module Dependencies

### 4.1 Dependency Graph

All modules depend on `si32_types.h` (core types and error codes). Beyond that:

| Module | Dependencies | Notes |
| ------ | ------------ | ----- |
| si32_constants | si32_types | No other deps |
| si32_misra | si32_types | No other deps |
| si32_arithmetic_checked | si32_types | Uses si32_i64_t widening |
| si32_arithmetic_saturating | si32_types | Uses si32_i64_t widening |
| si32_arithmetic_wrapping | si32_types | No overflow checks |
| si32_fixed | si32_types | Uses si32_i64_t for Q16 multiply |
| si32_kalman | si32_types | Uses Q16 fixed-point convention |
| si32_e2e | si32_types | Stateless building blocks |
| si32_geometry | si32_types, si32_linalg | Uses linear algebra primitives |
| si32_protected | si32_types | XOR complement |
| si32_tmr | si32_types | Bit-packed triplicate |
| All other modules | si32_types | See individual headers for @see refs |

### 4.2 Include Strategy

- **Umbrella include:** `#include "si32.h"` includes all modules.
- **Selective include:** Include individual headers for minimal footprint:
    `#include "si32_arithmetic_checked.h"`

### 4.3 No Initialization Required

The library has no global state and requires no initialization call. All functions
are immediately callable after the header is included.

---

## 5. Forbidden Usage Patterns

The following patterns SHALL NOT be used with this library:

### 5.1 Uninitialized Output Pointers

```c
/* FORBIDDEN: using result without checking return */
si32_t result;
si32_chk_add_f(a, b, &result);
use(result);  /* BUG: result may be stale if overflow occurred */
```

**Correct:**

```c
si32_t result = 0;
if (si32_chk_add_f(a, b, &result) == SI32_SUCCESS) {
    use(result);
}
```

### 5.2 Protected Variable Usage Without Integrity Check

```c
/* FORBIDDEN: reading protected value without verify */
si32_t value, complement;
si32_prot_pair_write_f(42, &value, &complement);
/* ... time passes, possible bit-flip ... */
use(value);  /* BUG: bit-flip not detected */
```

**Correct:**

```c
si32_t readback;
if (si32_prot_pair_read_f(&value, &complement, &readback) == SI32_SUCCESS) {
    use(readback);
} else {
    enter_safe_state();
}
```

### 5.3 E2E Sequence Without State Check

```c
/* FORBIDDEN: using E2E data without checking state */
si32_t next_counter;
si32_e2e_counter_next_f(old_counter, modulus, &next_counter);
/* MUST also check E2E state machine transition */
```

### 5.4 Division Without Zero Check

```c
/* FORBIDDEN: assuming division cannot fail */
si32_t q;
si32_div_floor_div_f(a, b, &q);  /* BUG if b == 0 */
```

### 5.5 Casting Library Types

```c
/* FORBIDDEN: casting si32_error_t to int or bool */
if (si32_chk_add_f(a, b, &r)) { ... }  /* BUG: SUCCESS is 0 (falsy) */
```

**Correct:**

```c
if (si32_chk_add_f(a, b, &r) != SI32_SUCCESS) { handle_error(); }
```

---

## 6. Safe Calling Sequences

### 6.1 Protected Variables

1. `si32_prot_pair_write_f(value, &stored, &complement)` -- write.
2. `si32_prot_pair_read_f(&stored, &complement, &readback)` -- read with integrity check.
3. On `SI32_ERROR_DOMAIN` from read: corruption detected, enter safe state.

### 6.2 E2E Protection

1. Sender: `si32_e2e_counter_next_f(counter, modulus, &next_counter)` -- advance counter.
2. Sender: `si32_e2e_crc8_byte_step_f(...)` -- compute CRC over payload.
3. Sender: `si32_e2e_p4_header_pack_f(...)` -- pack header.
4. Receiver: `si32_e2e_crc8_byte_step_f(...)` -- verify CRC.
5. Receiver: `si32_e2e_state_step_f(...)` -- update state machine.
6. Receiver: Only use data if state == `SI32_E2E_STATE_VALID` (1).

### 6.3 Redundancy Voting

1. Acquire N channel values.
2. `si32_red_vote_2oo3_f(a, b, c, tolerance, &result)` -- vote.
3. On `SI32_ERROR_DOMAIN`: no majority agreement, use fallback.
4. Optionally: `si32_red_outlier_index3_f(...)` to identify failed channel.

### 6.4 Supervision (Watchdog/Heartbeat)

1. Periodically: `si32_sup_watchdog_window_ok_f(elapsed, min_ticks, max_ticks)`.
2. If `SI32_FALSE`: temporal violation detected, trigger safe-state.
3. `si32_sup_heartbeat_missed_f(now, last_seen, timeout)` for liveness.

---

## 7. Resource Budgets

### 7.1 Stack Usage

All functions use bounded O(1) stack. Typical maximum stack frame sizes:

| Category | Typical Frame | Max Frame |
| -------- | ------------- | --------- |
| Arithmetic (checked/sat/wrap) | 16-32 bytes | 48 bytes |
| Division | 16-32 bytes | 48 bytes |
| Fixed-point (Q16) | 24-48 bytes | 64 bytes |
| Array/buffer operations | 16-32 bytes | 48 bytes |
| Kalman/control (Q16) | 32-64 bytes | 96 bytes |
| Statistics (Welford) | 24-48 bytes | 64 bytes |
| Linear algebra (3x3) | 48-96 bytes | 128 bytes |

### 7.2 ROM Usage

Each module compiles to a separate object file. Typical sizes (ARM Cortex-M4, -Os):

| Module | Approx. ROM |
| ------ | ----------- |
| si32_arithmetic_checked | 0.5-1.0 KB |
| si32_arithmetic_saturating | 0.5-1.0 KB |
| si32_division | 0.3-0.6 KB |
| si32_fixed | 1.0-2.0 KB |
| si32_e2e | 1.0-1.5 KB |
| si32_redundancy | 0.8-1.2 KB |
| Full library (all modules) | ~40-60 KB |

### 7.3 RAM Usage

The library uses **zero static RAM**. All state is passed via parameters.
Dynamic RAM (heap): **zero** -- no dynamic allocation.

---

## 8. Compilation Requirements

### 8.1 Minimum Compiler Flags

```bash
-std=c99 -Wall -Wextra -Werror -pedantic
```

### 8.2 Recommended Safety Flags (GCC/Clang)

```bash
-std=c99 -Wall -Wextra -Werror -pedantic
-Wconversion -Wsign-conversion -Wcast-align
-Wstrict-prototypes -Wmissing-prototypes
-Wredundant-decls -Wnested-externs
-fno-common -fstack-usage
```

### 8.3 MISRA C:2012 Compliance

The library is designed for MISRA C:2012 compliance. Known deviations are
documented in `docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md`. Use cppcheck with `--addon=misra`
for static analysis verification.

---

## 9. Coupling and Cohesion

### 9.1 Independent Modules

All modules are independently usable. There are no mandatory initialization
sequences or cross-module runtime dependencies.

### 9.2 Logical Groupings

The following modules are commonly used together but remain independent:

| Group | Modules | Purpose |
| ----- | ------- | ------- |
| Data Protection | si32_protected, si32_tmr, si32_integrity, si32_e2e | Variable and message integrity |
| Fault Management | si32_fault, si32_health, si32_safestate, si32_bist | Fault detection and response |
| Supervision | si32_supervision, si32_watchdog, si32_schedule | Runtime monitoring |
| Redundancy | si32_redundancy, si32_tmr | Voting and diversity |
| Arithmetic | si32_arithmetic_checked, si32_arithmetic_saturating, si32_arithmetic_wrapping, si32_division | Overflow-safe math |
| Signal Processing | si32_signal, si32_control, si32_kalman, si32_slew | Control loops |

---

## 10. Failure Modes and Effects

The library is a pure-computation, stateless component. Failure modes are limited to:

| Failure Mode | Effect | Detection | Mitigation |
| ------------ | ------ | --------- | ---------- |
| NULL pointer passed | `SI32_ERROR_NULL_POINTER` returned | Return-value check | Caller SHALL check all returns |
| Arithmetic overflow | `SI32_ERROR_OVERFLOW` returned | Return-value check | Use saturating or checked variants |
| Division by zero | `SI32_ERROR_DIVIDE_BY_ZERO` returned | Return-value check | Validate divisor before call |
| Domain violation | `SI32_ERROR_DOMAIN` returned | Return-value check | Validate inputs against function preconditions |
| Invalid argument | `SI32_ERROR_INVALID_ARGUMENT` returned | Return-value check | Validate parameter combinations (e.g., lo <= hi) |
| Data corruption (protected variable) | `SI32_ERROR_DOMAIN` from integrity check | XOR complement / TMR voting | Use si32_protected or si32_tmr for critical data |
| Single-event upset (SEU) | Bit-flip in stored value | TMR voting mismatch | Use si32_tmr for SEU-critical storage |
| Stack overflow | Undefined behavior | `-fstack-usage` analysis | Integrate stack budgets from Section 7.1 |

No single library function failure can cause a silent incorrect result: every detectable
error returns a non-zero `si32_error_t` and leaves output parameters unmodified (unchanged-on-error guarantee).

---

## 11. Degraded Operation

libsi32 is a stateless computation library with no internal operating modes. Degraded
operation is managed entirely by the integrating application:

- **Fallback arithmetic:** If `si32_chk_add_f` returns `SI32_ERROR_OVERFLOW`, the
  caller may substitute `si32_sat_add_f` (saturating) or `si32_wrp_add_f` (wrapping)
  depending on the safety concept.
- **Redundancy fallback:** If `si32_red_vote3_f` returns `SI32_ERROR_DOMAIN` (no
  majority), the caller SHALL enter a defined safe state or use the last known good value.
- **Protected variable corruption:** If `si32_prot_pair_read_f` detects XOR complement
  mismatch, the caller SHALL discard the value and enter a safe state.
- **E2E timeout:** If `si32_e2e_check_alive_f` indicates a stale message, the caller
  SHALL use the application-defined timeout response (e.g., last valid value with
  degradation counter).

The library itself never enters a degraded mode; it provides the building blocks for
the integrator's degradation strategy.

---

## 12. Configuration Management

| Item | Location | Purpose |
| ---- | -------- | ------- |
| Version | `CMakeLists.txt` (`project(si32 VERSION ...)`) | Single source of truth for library version |
| Public API | `si32/si32_*.h` | All public declarations; changes require version bump |
| Build flags | `CMakeLists.txt` | Compiler flags per Section 8 |
| MISRA analysis | `run_cppcheck.sh` | Static analysis configuration and suppressions |
| Traceability | `docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` | Bidirectional requirement-test mapping |
| Test suite | `tests/test_si32_*.c` | One test file per module; registration via `RUN_TEST()` |
| Audit tools | `scripts/requirement_and_traceability_audit.py`, `run_req_trace_audit.sh` | Unified requirements, traceability, safety-compliance, and function-attribute audit workflow |

Change control:

- All changes to `si32/`, `src/`, or `tests/` SHALL be reviewed and tested through
  the full QA pipeline (`run_qa.sh`) before integration.
- Version history is maintained in Section 15 of this document.
- The traceability matrix SHALL be updated in the same commit as any test addition or removal.

---

## 13. Tool Qualification

The following tools are used in the verification workflow:

| Tool | Purpose | Qualification Basis |
| ---- | ------- | ------------------- |
| GCC (>= 11) | Compilation, `-fstack-usage` | Widely-used, validated by industry practice (ISO 26262-8 Table 4, TCL1) |
| Clang (>= 14) | Compilation, `clang-tidy` | Widely-used, validated by industry practice (TCL1) |
| cppcheck (>= 2.13) | MISRA C:2012 analysis | Open-source static analyzer; findings cross-checked with compiler warnings |
| gcovr / lcov | Structural coverage (statement + branch) | Coverage tool; results validated against manual test-case inspection |
| clang-format | Code formatting | Deterministic formatter; no impact on object code |
| Doxygen | Documentation generation | Documentation tool; no impact on object code |
| Unity (test framework) | Unit test execution | Header-only framework embedded in project; validated by test suite self-check |

Tool output artifacts are stored in `artifacts/` and `build-*/`. Per ISO 26262-8
Clause 11, tools at TCL1 require confidence from use; no additional tool qualification
report is needed if the tool has been validated through project-level use.

---

## 14. Residual Risks

| Risk | Likelihood | Severity | Mitigation |
| ---- | ---------- | -------- | ---------- |
| Compiler optimization introduces signed-overflow UB | Low | High | All overflow paths use unsigned casts; `-fwrapv` recommended but not required |
| Undetected bit-flip in non-TMR variable | Medium | Medium | Use `si32_tmr` or `si32_protected` for safety-critical storage |
| Stack overflow in deeply nested caller chain | Low | High | Library functions have bounded stack (Section 7.1); integrator SHALL verify total call-chain depth |
| Incorrect `si32_error_t` handling by caller | Medium | High | Static analysis should flag unchecked returns; Section 3.3 documents the requirement |
| Platform violates environmental assumptions | Low | High | Static assertions in `si32_types.h` detect at compile time (Section 2) |
| Truncation in fixed-point conversion | Medium | Low | Functions return `SI32_ERROR_OVERFLOW` or `SI32_ERROR_OUT_OF_RANGE` when precision loss is detectable |

Residual risks are acceptable when the integrator follows the usage constraints in
Sections 5-6 and validates the compilation environment per Section 8.

---

## 15. Version History

| Version | Date | Description |
| ------- | ---- | ----------- |
| 1.0.2 | 2026-05-25 | Updated references to the canonical MISRA and traceability documents (`MVR-LIBSI32-001` and `TTM-LIBSI32-001`). |
| 1.0.1 | 2026-05-22 | Synchronized audit-tool references with the unified `requirement_and_traceability_audit.py` / `run_req_trace_audit.sh` workflow. |
| 1.0.0 | 2026-05-14 | Initial release |

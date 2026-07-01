@page sve_page System Verification Evidence

# System Verification Evidence -- libsi32

| Field | Value |
| ----- | ----- |
| Document ID | SVE-LIBSI32-001 |
| Version | 1.0.2 |
| Date | 2026-05-25 |
| Status | Active |
| Classification | Safety-Critical |
| Integrity Levels | DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS-E-ST-40C Cat A, NASA-STD-8739.8 Class A |
| Approval Authority | _Pending -- Safety Review Board_ |
| Configuration Item | CI-LIBSI32-SVE |
| Prepared By | IRR-LIBSI32-001 (2026-05-21) |

---

## 1. Purpose

This document provides bidirectional traceability from the cross-cutting system,
architecture, safety, and quality requirements in
[SRS-LIBSI32-001](srs_page.html) to their specific verification artifacts.

Cross-cutting requirements in the families SYS, ARCH, SAFE, ERR, TYPE, QUAL,
SCLS, ASM, PERF, PORT, REL, DER, DEP, and IF are verified by static analysis,
code review, build-system gates, or compile-time assertions rather than by
individual dynamic test functions. Those verification results are therefore not
directly representable in the per-requirement row format of
[`docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md`](ttm_page.html). This document fills
that gap in accordance with:

- DO-178C §6.4.2 (Test Coverage of Software Requirements)
- ISO 26262-6 §9.4.3 (Verification of Software Design and Implementation)
- NASA-STD-8739.8 §4.4.2 (Software Requirements)
- QUAL_006 (Bidirectional traceability between requirements and tests)

---

## 2. Verification Artifact Reference

The following artifact files are produced by the build system and retained as
objective evidence of compliance.

| Artifact ID | File or Command | Description |
| ----------- | --------------- | ----------- |
| ART-BUILD-GNU | `artifacts/build-gnu.log` | GNU compiler build log produced by `run_build.sh` / `run_qa.sh` |
| ART-BUILD-CLANG | `artifacts/build-clang.log` | Clang compiler build log produced by `run_build.sh` / `run_qa.sh` |
| ART-CPPCHECK | CI: `./run_cppcheck.sh` | cppcheck static analysis report |
| ART-TIDY | CI: `./run_tidy.sh` | clang-tidy static analysis report |
| ART-COVERAGE | CI: `./run_coverage.sh` | gcov/lcov 100% coverage gate report |
| ART-ATTR-AUDIT | `artifacts/req_traceability_combined_audit.json` (`function_attribute_audit`) | Unified audit JSON output for Phase 7 function attribute audit details |
| ART-ATTR-MD | `artifacts/req_traceability_combined_audit.md` | Unified audit Markdown summary including Phase 7 status |
| ART-CODE-TRACE-AUDIT | `artifacts/req_traceability_combined_audit.json` (`phase4_code_traceability`) | Unified audit JSON output for code-traceability and function-length checks |
| ART-REQS-AUDIT | `artifacts/req_traceability_combined_audit.json` (`phase1_srs_audit`, `phase_summaries`) | Unified audit JSON output for SRS structure and normative keyword audit |
| ART-TRACE-MATRIX | `docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` | Bidirectional req↔test traceability |
| ART-ISM | `docs/ISM-LIBSI32-001_Integration-Safety-Manual.md` | Integration safety manual |
| ART-MISRA | `docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md` | MISRA C:2012 documented deviations |
| ART-DOXYGEN | CI: `./run_docs.sh` | Doxygen strict-mode documentation build |
| ART-TYPES | `si32/si32_types.h` | Compile-time static assertions for type widths |
| ART-QA | CI: `./run_qa.sh` | Full quality-gate sequence output |

---

## 3. System-Level Requirements (SYS)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| SYS_001 | Library SHALL be implemented in strict ISO C99 without extensions. | Build with `-std=c99 -pedantic -Werror`. Zero warnings = pass. | ART-BUILD-GNU, ART-BUILD-CLANG |
| SYS_002 | Library SHALL NOT invoke undefined behaviour for any valid input. | Static analysis (cppcheck), MC/DC testing. | ART-CPPCHECK, ART-COVERAGE |
| SYS_003 | Library SHALL NOT perform dynamic memory allocation. | `grep` audit for `malloc/calloc/realloc/free`; link-time `nm` symbol audit. | ART-CPPCHECK (`--check-library`) |
| SYS_004 | Library SHALL NOT use floating-point arithmetic. | `grep` audit for `float`/`double` keywords; compiler `-mno-fp` flag verification. | ART-CPPCHECK, ART-BUILD-GNU |
| SYS_005 | Library SHALL NOT contain mutable static variables. | Static analysis; `nm` symbol audit confirms no `.bss`/`.data` symbols from library source. | ART-CPPCHECK, ART-BUILD-GNU |
| SYS_006 | Library SHALL NOT use recursion. | Call-graph analysis; MISRA Rule 17.2 enforced by static checker. | ART-CPPCHECK, ART-TIDY |
| SYS_007 | All loops SHALL have provable termination. | Loop-bound annotation; static analysis confirms no unbounded loops. | ART-CPPCHECK, ART-TIDY |
| SYS_008 | Library SHALL NOT depend on any C standard library function. | No `#include <stdlib.h>`, `<string.h>`, etc. in library source; verified by grep and header inclusion audit. | ART-CPPCHECK |
| SYS_009 | Library SHALL compile without warnings under `-Wall -Wextra -Werror`. | CI build gate: non-zero warning count fails build. | ART-BUILD-GNU, ART-BUILD-CLANG |
| SYS_010 | Library SHALL achieve 100% statement, branch, and decision (MC/DC) coverage. | gcov/gcovr coverage gate enforced by CI (`--fail-under-decision 100`). | ART-COVERAGE |
| SYS_011 | Library SHALL provide deterministic, timing-independent results for security-sensitive paths. | Constant-time analysis for security-sensitive paths; `si32_constant_time` module tests. | ART-COVERAGE, ART-TIDY |
| SYS_012 | Every public function SHALL be documented with its contract in Doxygen format. | Doxygen extraction in strict mode (`WARN_AS_ERROR=YES`). | ART-DOXYGEN |
| SYS_013 | All public functions SHALL be reentrant and safe to invoke concurrently. | Code review; static analysis for mutable statics. | ART-CPPCHECK, ART-TIDY |
| SYS_014 | Every function SHALL have bounded worst-case stack usage (WCSU). | Stack-depth analysis; `-fstack-usage` compiler output reviewed. | ART-BUILD-GNU |

---

## 4. Architecture Requirements (ARCH)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| ARCH_001 | Each module SHALL be independently compilable. | Per-module and per-header compilation test in CI. | ART-BUILD-GNU, ART-BUILD-CLANG |
| ARCH_002 | All public functions SHALL follow the naming convention `si32_<prefix>_<name>_f`. | Naming audit within Phase 7 of `scripts/requirement_and_traceability_audit.py`. | ART-ATTR-AUDIT |
| ARCH_003 | Fallible functions SHALL return `si32_error_t`; computed values via pointer params. | Signature audit within Phase 7 of the unified requirements and traceability audit. | ART-ATTR-AUDIT |
| ARCH_004 | Pure functions SHALL be annotated with `SI32_ATTR_CONST` or `SI32_ATTR_PURE`. | Function-attribute audit within Phase 7 of the unified requirements and traceability audit. | ART-ATTR-AUDIT, ART-ATTR-MD |
| ARCH_005 | All pointer parameters SHALL be declared as `type* const param`. | Signature audit. | ART-ATTR-AUDIT |
| ARCH_006 | Library SHALL expose a single umbrella header `si32.h`. | Header inclusion test; `si32.h` existence and completeness audit. | ART-BUILD-GNU |
| ARCH_007 | Module headers SHALL be self-contained (includable in isolation). | Per-header compilation test. | ART-BUILD-GNU, ART-BUILD-CLANG |
| ARCH_008 | Library SHALL support ILP32, LP64, and LLP64 data models. | CI builds on 32-bit and 64-bit targets. | ART-BUILD-GNU, ART-BUILD-CLANG |
| ARCH_009 | All internal widening operations SHALL use `si32_i64_t`. | Type audit (cppcheck, clang-tidy type-narrowing checks). | ART-CPPCHECK, ART-TIDY |
| ARCH_010 | All `switch` statements SHALL have a `default` case. | Static analysis; MISRA C:2012 Rule 16.4 enforced by cppcheck. | ART-CPPCHECK |

---

## 5. Safety Requirements (SAFE)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| SAFE_001 | All pointer parameters SHALL be validated against `SI32_NULL_PTR` at function entry. | NULL-pointer test for every pointer parameter; 100% branch coverage gate ensures the null path is exercised. | ART-COVERAGE |
| SAFE_002 | Signed integer overflow SHALL never occur. All overflow-prone paths SHALL use `si32_i64_t` widening or unsigned cast. | Overflow test cases; static analysis (`-fsanitize=undefined` in debug builds). | ART-CPPCHECK, ART-COVERAGE |
| SAFE_003 | Division and modulus operations SHALL validate the divisor is non-zero before use. | Divide-by-zero test for all division functions; 100% branch coverage gate. | ART-COVERAGE |
| SAFE_004 | The special case `INT32_MIN / -1` and `INT32_MIN % -1` SHALL be explicitly guarded. | Specific boundary tests. | ART-COVERAGE |
| SAFE_005 | Shift amounts SHALL be validated to lie in the range [0, 31] before use. | Boundary shift tests. | ART-COVERAGE |
| SAFE_006 | Error checking order SHALL be: NULL pointers → domain/argument → overflow → compute. | Code review; test ordering verified within Phase 7 of the unified requirements and traceability audit. | ART-ATTR-AUDIT |
| SAFE_007 | No function SHALL produce an observable side effect when an error is returned. | Test that output parameters are unchanged on error; 100% branch coverage. | ART-COVERAGE |
| SAFE_008 | Library SHALL NOT use `goto`. | `grep` audit; static analysis (MISRA Rule 15.1). | ART-CPPCHECK |
| SAFE_009 | Library SHALL NOT use VLAs or `alloca`. | Compiler flag `-Werror=vla`; static analysis. | ART-BUILD-GNU, ART-CPPCHECK |
| SAFE_010 | No implicit narrowing casts SHALL occur. | `-Wconversion -Wsign-conversion -Werror`; static analysis. | ART-BUILD-GNU, ART-BUILD-CLANG |
| SAFE_011 | All wrapping arithmetic SHALL be performed via explicit unsigned cast (not compiler built-ins). | Code review; pattern audit (cppcheck). | ART-CPPCHECK |
| SAFE_012 | Security-sensitive operations (comparison, selection) SHALL be implemented in constant time. | Timing analysis; `tests/test_si32_constant_time.c` tests. | ART-COVERAGE |

---

## 6. Error Code Requirements (ERR)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| ERR_001 | `SI32_SUCCESS` (value 0) SHALL be returned on successful completion. | All nominal tests verify return value equals 0; 100% coverage gate. | ART-COVERAGE |
| ERR_002 | `SI32_ERROR_NULL_POINTER` (value -1) SHALL be returned when a NULL pointer is passed. | NULL tests for every pointer parameter. | ART-COVERAGE |
| ERR_003 | `SI32_ERROR_OUT_OF_RANGE` (value -2) SHALL be returned when an index or value is outside the valid range. | Out-of-range tests. | ART-COVERAGE |
| ERR_004 | `SI32_ERROR_OVERFLOW` (value -3) SHALL be returned when arithmetic overflow is detected. | Overflow boundary tests. | ART-COVERAGE |
| ERR_005 | `SI32_ERROR_INVALID_ARGUMENT` (value -4) SHALL be returned for logically invalid but non-null arguments. | Invalid-argument tests. | ART-COVERAGE |
| ERR_006 | `SI32_ERROR_DIVIDE_BY_ZERO` (value -5) SHALL be returned when a zero divisor is supplied. | Zero-divisor tests. | ART-COVERAGE |
| ERR_007 | `SI32_ERROR_DOMAIN` (value -6) SHALL be returned for mathematical domain violations. | Domain-violation tests. | ART-COVERAGE |
| ERR_008 | `SI32_ERROR_NOT_FOUND` (value -7) SHALL be returned when no result exists. | Not-found tests. | ART-COVERAGE |
| ERR_009 | `SI32_ERROR_NOT_INVERTIBLE` (value -8) SHALL be returned when inversion is attempted on a non-invertible input. | Non-invertible input tests. | ART-COVERAGE |
| ERR_010 | `SI32_ERROR_INVALID_FORMAT` (value -9) SHALL be returned when an input encoding is malformed. | Invalid-format tests. | ART-COVERAGE |
| ERR_011 | `SI32_ERROR_TRUNCATED` (value -10) SHALL be returned when an output buffer is too small. | Truncated-input tests. | ART-COVERAGE |
| ERR_012 | `SI32_ERROR_CONVERGENCE` (value -11) SHALL be returned when an iterative algorithm fails to converge. | Non-convergence tests. | ART-COVERAGE |

---

## 7. Type System Requirements (TYPE)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| TYPE_001 | `si32_t` SHALL be a typedef for a signed 32-bit integer (exactly 32 bits). | Compile-time static assertion `SI32_STATIC_ASSERT(sizeof(si32_t) == 4)` in `si32_types.h`. | ART-TYPES, ART-BUILD-GNU |
| TYPE_002 | `si32_u32_t` SHALL be a typedef for an unsigned 32-bit integer (exactly 32 bits). | Compile-time static assertion in `si32_types.h`. | ART-TYPES, ART-BUILD-GNU |
| TYPE_003 | `si32_i64_t` SHALL be a typedef for a signed 64-bit integer (at least 64 bits). | Compile-time static assertion in `si32_types.h`. | ART-TYPES, ART-BUILD-GNU |
| TYPE_004 | `si32_bool_t` SHALL be a typedef representing Boolean values with `SI32_TRUE`/`SI32_FALSE`. | Type audit; compile-time check that `SI32_TRUE != SI32_FALSE`. | ART-TYPES |
| TYPE_005 | `si32_error_t` SHALL be a typedef for a signed 32-bit integer. | Signature audit; compile-time width check. | ART-TYPES, ART-ATTR-AUDIT |
| TYPE_006 | `si32_size_t` and `si32_ssize_t` SHALL map to `si32_u32_t` and `si32_t` respectively. | Compile-time configuration test for each supported data model. | ART-TYPES, ART-BUILD-GNU |
| TYPE_007 | All type widths SHALL be verified at compile time via static assertions. | `SI32_STATIC_ASSERT` calls in `si32_types.h`; build fails if assertions do not hold. | ART-TYPES, ART-BUILD-GNU, ART-BUILD-CLANG |

---

## 8. Quality Requirements (QUAL)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| QUAL_001 | 100% statement coverage SHALL be achieved. | gcov/lcov coverage gate enforced by CI (`./run_coverage.sh`). | ART-COVERAGE |
| QUAL_002 | 100% branch coverage SHALL be achieved. | gcov/lcov branch-coverage gate; build fails if any branch is uncovered. | ART-COVERAGE |
| QUAL_010 | 100% decision (MC/DC) coverage SHALL be achieved. | gcovr `--decisions --fail-under-decision 100` gate; build fails if any decision is uncovered. | ART-COVERAGE |
| QUAL_003 | Zero cppcheck findings above "style" severity SHALL remain unresolved. | cppcheck CI gate (`./run_cppcheck.sh`) returns non-zero on any warning or error. | ART-CPPCHECK |
| QUAL_004 | Zero compiler warnings SHALL be present under `-Wall -Wextra -Werror`. | CI build gate (both GNU and Clang). | ART-BUILD-GNU, ART-BUILD-CLANG |
| QUAL_005 | All MISRA C:2012 violations SHALL be documented with justified suppressions. | MISRA audit; documented deviations in `docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md`. | ART-MISRA |
| QUAL_006 | Bidirectional traceability SHALL exist between requirements and tests. | `docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` generation and coverage gate. | ART-TRACE-MATRIX, ART-QA |
| QUAL_007 | All public functions SHALL have Doxygen documentation with `@req`, `@param`, `@return`. | Doxygen strict mode (`WARN_AS_ERROR=YES`) build. | ART-DOXYGEN |
| QUAL_008 | Cyclomatic complexity of any function SHALL NOT exceed 15. | Static analysis (cppcheck `--enable=style`). | ART-CPPCHECK |
| QUAL_009 | No function SHALL exceed 75 lines of executable code. | Line-count audit within Phase 4 of the unified requirements and traceability audit. | ART-CODE-TRACE-AUDIT |

---

## 9. Safety Classification Requirements (SCLS)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| SCLS_001 | All library requirements SHALL be classified at the highest integrity level applicable to the intended deployment domain. | Documented in SRS-LIBSI32-001 §10.4; verified by coverage and analysis gates (QUAL_001--QUAL_010). | ART-QA |
| SCLS_002 | No normative requirement statement SHALL use classified-modal words "SHOULD" or "MAY". | Normative-keyword audit of requirement statement cells within Phase 1 of the unified requirements and traceability audit. | ART-REQS-AUDIT |
| SCLS_003 | The library SHALL be treated as a Safety Element out of Context (SEooC). | Integration safety manual verification (`docs/ISM-LIBSI32-001_Integration-Safety-Manual.md`). | ART-ISM |

---

## 10. Platform Assumption Requirements (ASM)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| ASM_001 | The target platform SHALL provide `CHAR_BIT == 8`. | Compile-time static assertion in `si32_types.h`; build fails if `CHAR_BIT != 8`. | ART-TYPES, ART-BUILD-GNU |
| ASM_002 | The target platform SHALL use two's-complement representation for signed integers. | Compile-time static assertion in `si32_types.h`. | ART-TYPES, ART-BUILD-GNU |
| ASM_003 | The target platform SHALL provide a 64-bit signed integer type. | Compile-time static assertion `sizeof(si32_i64_t) >= 8` in `si32_types.h`. | ART-TYPES, ART-BUILD-GNU |
| ASM_004 | The target compiler SHALL conform to ISO C99 or later. | Build with `-std=c99 -pedantic`; compilation failure on any pre-C99 construct. | ART-BUILD-GNU, ART-BUILD-CLANG |
| ASM_005 | The integrator SHALL compile with at least `-std=c99 -Wall -Wextra -Werror -pedantic` plus the additional flags listed in `docs/ISM-LIBSI32-001_Integration-Safety-Manual.md`. | Build-log review against the integration safety checklist. | ART-ISM, ART-BUILD-GNU |

---

## 11. Performance Requirements (PERF)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| PERF_001 | All functions SHALL execute in bounded time (no data-dependent loops without fixed upper bounds). | Static analysis; loop-bound annotation audit confirms no unbounded loops. | ART-CPPCHECK, ART-TIDY |
| PERF_002 | Constant-time functions (`si32_constant_time` module) SHALL NOT contain data-dependent branches or memory accesses. | Timing analysis; assembly inspection of generated code. | ART-TIDY, ART-COVERAGE |
| PERF_003 | The library SHALL NOT require hardware floating-point support. | Build on `-msoft-float` targets; confirmed by absence of floating-point instructions. | ART-BUILD-GNU |

---

## 12. Portability Requirements (PORT)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| PORT_001 | The library SHALL compile on ILP32, LP64, and LLP64 data models without modification. | CI builds on 32-bit and 64-bit targets (both GCC and Clang). | ART-BUILD-GNU, ART-BUILD-CLANG |
| PORT_002 | The library SHALL NOT use compiler-specific extensions unless guarded by `#ifdef`. | Build with multiple compilers (GCC, Clang) under `-std=c99 -pedantic -Werror`. | ART-BUILD-GNU, ART-BUILD-CLANG |
| PORT_003 | The library SHALL assume only `CHAR_BIT == 8` and two's-complement signed integers. | Compile-time static assertion in `si32_types.h`; platform-portability confirmed by multi-target CI. | ART-TYPES, ART-BUILD-GNU |

---

## 13. Reliability Requirements (REL)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| REL_001 | The library SHALL produce identical outputs for identical inputs across supported platforms. | Cross-platform test comparison (32-bit vs. 64-bit; GCC vs. Clang); test results must match. | ART-BUILD-GNU, ART-BUILD-CLANG, ART-COVERAGE |
| REL_002 | The library SHALL exhibit no latent faults detectable by static analysis. | cppcheck CI gate (QUAL_003); zero findings required. | ART-CPPCHECK |

---

## 14. Derived Requirements (DER)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| DER_001 | All functions SHALL follow error-checking order: NULL → domain → overflow → compute. | Code review; test-ordering verification within Phase 7 of the unified requirements and traceability audit. | ART-ATTR-AUDIT |
| DER_002 | Wrapping arithmetic SHALL be performed via unsigned cast rather than compiler-specific built-ins. | Code review; cppcheck pattern audit. | ART-CPPCHECK |
| DER_003 | Output pointer parameters SHALL NOT be written when an error is returned. | Test that output parameters are unchanged on error; 100% branch coverage. | ART-COVERAGE |
| DER_004 | The Q16 fixed-point representation SHALL use 16 fractional bits (1.0 = 65536). | Code review; Q16 boundary and conversion tests. | ART-COVERAGE |
| DER_005 | The library SHALL use custom type aliases (`si32_t`, `si32_u32_t`, etc.) rather than `<stdint.h>` types directly. | Type audit (`si32_types.h`); grep confirms no bare `int32_t` in library source. | ART-TYPES |
| DER_006 | The 2D integer vector type (`si32_vec2_t`) SHALL provide a pair of `si32_t` components. | Code review of `si32_vec2_t` definition; struct-layout test. | ART-BUILD-GNU |

---

## 15. Integration Dependencies (DEP)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| DEP_001 | The library SHALL have no external library dependencies and SHALL remain self-contained. | Build system audit (`CMakeLists.txt` has no `target_link_libraries` external deps); `nm` symbol audit confirms no external symbols. | ART-BUILD-GNU, ART-ISM |
| DEP_002 | The integrator SHALL NOT ignore error return values from fallible functions. | Integration safety manual requirement; enforced by compiler warning `-Wunused-result` in integration builds. | ART-ISM |
| DEP_003 | The integrator SHALL ensure single-threaded access to any given state structure. | Integration safety manual requirement; library provides no internal synchronisation. | ART-ISM |

---

## 16. Interface Requirements (IF)

| Req ID | Requirement Summary | Verification Method | Artifact |
| ------ | ------------------- | ------------------- | -------- |
| IF_001 | Every fallible function SHALL communicate success or failure exclusively through its `si32_error_t` return value. | Signature audit within Phase 7 of the unified requirements and traceability audit; all nominal tests verify return value. | ART-ATTR-AUDIT, ART-COVERAGE |
| IF_002 | Output pointer parameters SHALL contain a valid result only when the function returns `SI32_SUCCESS`. | Output-unchanged-on-error tests; 100% branch coverage gate. | ART-COVERAGE |
| IF_003 | Callers SHALL NOT pass `SI32_NULL_PTR` for any pointer parameter unless explicitly documented. | NULL-pointer tests return `SI32_ERROR_NULL_POINTER`; verified by 100% branch coverage. | ART-COVERAGE |
| IF_004 | Functions annotated `SI32_ATTR_CONST` SHALL be safe to call from any context with no ordering constraints. | Function-attribute audit within Phase 7 of the unified requirements and traceability audit; code review confirms no side effects in `ATTR_CONST` functions. | ART-ATTR-AUDIT |
| IF_005 | The integrator SHALL link only one copy of the library into a given executable image. | Link-time audit; integration safety manual checklist item. | ART-ISM |
| IF_006 | Module headers SHALL NOT include other module headers. | Per-header compilation test; include-graph audit confirms no inter-module includes. | ART-BUILD-GNU |
| IF_007 | All modules SHALL depend only on `si32_types.h` for type definitions. | Include-graph audit; grep audit confirms no cross-module type dependencies. | ART-BUILD-GNU, ART-CPPCHECK |

---

## 17. Summary of Coverage

| Family | ID Range | Count | Verification Basis |
| ------ | -------- | ----- | ------------------ |
| SYS | SYS_001 -- SYS_014 | 14 | Build gates, static analysis, coverage gate, Doxygen |
| ARCH | ARCH_001 -- ARCH_010 | 10 | Attribute audit, naming audit, per-module compile |
| SAFE | SAFE_001 -- SAFE_012 | 12 | 100% branch coverage, grep audits, static analysis |
| ERR | ERR_001 -- ERR_012 | 12 | 100% coverage gate (each error path exercised) |
| TYPE | TYPE_001 -- TYPE_007 | 7 | Compile-time static assertions in `si32_types.h` |
| QUAL | QUAL_001 -- QUAL_010 | 10 | CI gates (coverage, cppcheck, build, Doxygen) |
| SCLS | SCLS_001 -- SCLS_003 | 3 | Keyword audit, integration safety manual |
| ASM | ASM_001 -- ASM_005 | 5 | Compile-time assertions, build flags |
| PERF | PERF_001 -- PERF_003 | 3 | Static analysis, assembly inspection |
| PORT | PORT_001 -- PORT_003 | 3 | Multi-compiler CI matrix |
| REL | REL_001 -- REL_002 | 2 | Cross-platform test comparison, cppcheck gate |
| DER | DER_001 -- DER_006 | 6 | Code review, tests, struct-layout audit |
| DEP | DEP_001 -- DEP_003 | 3 | Build system audit, integration safety manual |
| IF | IF_001 -- IF_007 | 7 | Signature audit, tests, include-graph audit |
| **Total** | | **99** | |

---

## 18. Revision History

| Version | Date | Author | Description |
| ------- | ---- | ------ | ----------- |
| 1.0.2 | 2026-05-25 | GitHub Copilot | Replaced legacy document-path references with canonical `TTM` / `ISM` / `MVR` filenames and aligned build-artifact references with the current `artifacts/build-{gnu,clang}.log` outputs. |
| 1.0.1 | 2026-05-22 | GitHub Copilot | Synchronized verification-artifact and audit-tool references with the unified `requirement_and_traceability_audit.py` / `run_req_trace_audit.sh` workflow; updated artifact mappings for Phase 1, Phase 4, and Phase 7 outputs. |
| 1.0.0 | 2026-05-21 | IRR-LIBSI32-001 | Initial release. Created to resolve FINDING-002 of the independent requirements and traceability review (IRR-LIBSI32-001, 2026-05-21): 100 cross-cutting requirements had zero entries in the traceability matrix. This document provides the missing verification artifact mapping. |

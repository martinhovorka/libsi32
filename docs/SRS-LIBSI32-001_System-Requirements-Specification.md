@page srs_page Software Requirements Specification

# Software Requirements Specification -- libsi32

| Field | Value |
| ----- | ----- |
| Document ID | SRS-LIBSI32-001 |
| Version | 1.8.8 |
| Date | 2026-05-22 |
| Status | Under Review |
| Classification | Safety-Critical |
| Integrity Levels | DO-178C DAL A, ARP4754A DAL A, ISO 26262 ASIL D, ISO/IEC 33002 ASPICE Level 3, EN 50128 SIL 4, EN 50129 SIL 4, EN 50657 SIL 4, ECSS-Q-ST-80C Cat A, ECSS-E-ST-40C Cat A, NASA-STD-8719.13 Safety-Critical, NPR 7150.2 Class A, JERG-2-610 Category I, JPL Coding Standard Class A |
| Approval Authority | _Pending -- Safety Review Board_ |
| Configuration Item | CI-LIBSI32-SRS |
| Baseline | BL-LIBSI32-SRS-1.8 |

---

## 1. Purpose and Scope

### 1.1 Purpose

This Software Requirements Specification (SRS) defines the functional and
non-functional requirements for the **libsi32** library -- a portable, pure
C99 library providing deterministic, safe 32-bit signed integer operations
for safety-critical embedded systems.

This document satisfies:

- DO-178C Section 6.3.1 (Software Requirements Data)
- ARP4754A Section 5.2 (Software Requirements)
- ISO 26262-6:2018 Section 7 (Software Safety Requirements)
- ISO/IEC 33002 (ASPICE Level 3 -- Process Reference and Assessment Model)
- EN 50128:2011 Section 7.2 (Software Requirements Specification)
- EN 50129:2018 Section 5.3 (Requirements Specification)
- EN 50657:2017 Section 6.3 (Software Requirements)
- ECSS-Q-ST-80C Section 4.5 (Software Requirements)
- ECSS-E-ST-40C Section 5.3.3 (Software Requirements Baseline)
- NASA-STD-8719.13 §4 (Software Safety Requirements)
- NPR 7150.2 Section 3.1 (Software Requirements)
- JERG-2-610 Section 4.3 (Software Requirements)
- JPL Institutional Coding Standard Section 2 (Requirements)
- IEC 61508-3:2010 Section 7.2 (Software Safety Requirements Specification)

### 1.2 Scope

libsi32 provides 1695 public API functions across 75 modules. The library
SHALL be usable on any conforming C99 hosted or freestanding implementation
with 8-bit bytes and two's-complement 32-bit integers.

The library SHALL NOT:

- Perform dynamic memory allocation.
- Use floating-point arithmetic.
- Depend on any C standard library function or operating system service.
- Contain any mutable static storage.
- Use recursion.

### 1.3 Intended Use

Safety-critical control software in aerospace (DO-178C), automotive
(ISO 26262), railway (EN 50128), space (ECSS), and general high-integrity
applications requiring deterministic integer arithmetic with provable
absence of undefined behaviour.

---

## 2. Definitions, Acronyms, and Abbreviations

| Term | Definition |
| ---- | ---------- |
| ASIL | Automotive Safety Integrity Level (ISO 26262) |
| DAL | Design Assurance Level (DO-178C) |
| MC/DC | Modified Condition/Decision Coverage |
| SIL | Safety Integrity Level (EN 50128, IEC 61508) |
| UB | Undefined Behaviour (per ISO 9899:1999) |
| Q16 | Fixed-point format: 16 fractional bits; 1.0 = 65536 (Q15.16 signed) |
| TMR | Triple Modular Redundancy |
| SEU | Single Event Upset |
| BIST | Built-In Self-Test |
| CRC | Cyclic Redundancy Check |
| ECC | Error-Correcting Code |
| SECDED | Single-Error-Correcting, Double-Error-Detecting |
| SWAR | SIMD Within A Register |

---

## 3. References

| ID | Document |
| -- | -------- |
| [DO-178C] | RTCA DO-178C, Software Considerations in Airborne Systems and Equipment Certification |
| [ARP4754A] | SAE ARP4754A, Guidelines for Development of Civil Aircraft and Systems |
| [ISO 26262-6] | ISO 26262-6:2018, Road vehicles -- Functional safety -- Part 6: Product development at the software level |
| [ISO/IEC 33002] | ISO/IEC 33002:2015, Information technology -- Process Assessment -- Requirements for performing process assessment (ASPICE) |
| [EN 50128] | EN 50128:2011, Railway applications -- Communication, signalling and processing systems -- Software for railway control and protection systems |
| [EN 50129] | EN 50129:2018, Railway applications -- Communication, signalling and processing systems -- Safety related electronic systems for signalling |
| [EN 50657] | EN 50657:2017, Railway applications -- Rolling stock -- Software on board rolling stock |
| [ECSS-Q-ST-80C] | ECSS-Q-ST-80C, Space product assurance -- Software product assurance |
| [ECSS-E-ST-40C] | ECSS-E-ST-40C, Space engineering -- Software |
| [NASA-STD-8719.13] | NASA-STD-8719.13, NASA Software Safety Standard |
| [NPR 7150.2] | NPR 7150.2, NASA Software Engineering Requirements |
| [JERG-2-610] | JERG-2-610, Design Standard for Onboard Software of Spacecraft (JAXA) |
| [JPL-C-STD] | JPL Institutional Coding Standard for the C Programming Language |
| [IEC 61508-3] | IEC 61508-3:2010, Functional Safety -- Part 3: Software requirements |
| [ISO 9899] | ISO/IEC 9899:1999 (C99) |
| [MISRA C:2012] | MISRA C:2012, Guidelines for the use of the C language in critical systems |
| [CERT C] | SEI CERT C Coding Standard, Rules for Developing Safe, Reliable, and Secure Systems in C |
| [CWE] | MITRE Common Weakness Enumeration (CWE), software weakness classification catalog |
| [IEC 61508] | IEC 61508, Functional Safety of Electrical/Electronic/Programmable Electronic Safety-related Systems |

---

## 3A. Assumptions and Dependencies

This section satisfies EN 50128:2011 §7.2.4.2 and ECSS-E-ST-40C §5.3.3.

### 3A.1 Platform Assumptions

| ID | Assumption | Rationale | Verification |
| -- | ---------- | --------- | ------------ |
| \anchor ASM_001 ASM_001  | The target platform SHALL provide `CHAR_BIT == 8`. | Byte-addressable memory required for byte-encoding and serialization modules. | Compile-time static assertion in `si32_types.h`. |
| \anchor ASM_002 ASM_002  | The target platform SHALL use two's-complement representation for signed integers. | C99 permits one's-complement and sign-magnitude; this library assumes two's-complement only. | Compile-time static assertion in `si32_types.h`. |
| \anchor ASM_003 ASM_003  | The target platform SHALL provide a 64-bit signed integer type (at least 64 bits wide). | Required for overflow detection via widening arithmetic (ARCH_009). | Compile-time static assertion in `si32_types.h`. |
| \anchor ASM_004 ASM_004  | The target compiler SHALL conform to ISO C99 (ISO/IEC 9899:1999) or later. | Language standard baseline for all library constructs. | Build with `-std=c99 -pedantic`. |
| \anchor ASM_005 ASM_005  | The integrator SHALL compile the library with at least `-std=c99 -Wall -Wextra -Werror -pedantic`; GCC/Clang integrations SHALL additionally enable `-Wconversion -Wsign-conversion -Wcast-align -Wstrict-prototypes -Wmissing-prototypes -Wredundant-decls -Wnested-externs -fno-common -fstack-usage` as specified in `docs/ISM-LIBSI32-001_Integration-Safety-Manual.md`. | Compiler flags activate defensive diagnostics and preserve the safety assumptions used by the verification evidence. | Build-log review against the integration checklist. |

### 3A.2 Integration Dependencies

| ID | Dependency | Impact if Violated | Verification |
| -- | ---------- | ------------------ | ------------ |
| \anchor DEP_001 DEP_001  | The library SHALL have no external library or operating system dependencies and SHALL remain self-contained. | N/A -- freestanding deployment without OS calls. | Link-audit review of external-library and OS symbol dependencies. |
| \anchor DEP_002 DEP_002  | The integrator SHALL NOT ignore error return values from fallible functions. | Ignoring errors may lead to use of uninitialised output parameters, causing undefined behaviour at the integration level. | Integration code-review checklist audit. |
| \anchor DEP_003 DEP_003  | The integrator SHALL ensure single-threaded access to any given state structure, or provide external mutual exclusion. | The library provides no internal synchronisation; concurrent mutation of shared state is the integrator's responsibility. | Integration concurrency-ownership review. |

---

## 3B. Derived Requirements

This section satisfies DO-178C §6.3.2 and NASA-STD-8719.13 §4.2.

Derived requirements are those not directly traceable to a higher-level system
requirement but arise from design decisions within the library. All derived
requirements are identified below with their parent rationale.

| ID | Derived Requirement | Parent Rationale | Verification | Standard Reference |
| -- | ------------------- | ---------------- | ------------ | ------------------ |
| \anchor DER_001 DER_001  | All functions SHALL follow a uniform error-checking order: NULL → domain → overflow → compute (SAFE_006). | Derived from the decision to provide predictable, testable error priority. No higher-level system requirement mandates this specific ordering. | Code-review audit of error-check ordering. | DO-178C §6.3.2, NASA-STD-8719.13 §4.2 |
| \anchor DER_002 DER_002  | Wrapping arithmetic SHALL be performed via unsigned cast rather than compiler-specific built-ins (SAFE_011). | Derived from portability requirements (SYS_001, PORT_002) and the prohibition on undefined behaviour (SYS_002). | Source-audit review of wrapping-arithmetic implementation patterns. | DO-178C §6.3.2, MISRA C:2012 Rule 12.4 |
| \anchor DER_003 DER_003  | Output pointer parameters SHALL NOT be written when an error is returned (SAFE_007). | Derived from atomicity expectation; no higher-level specification mandates this but it prevents fault propagation. | Error-path evidence review for output-unchanged behaviour. | ISO 26262-6 §7.4.6, NASA-STD-8719.13 §4.2 |
| \anchor DER_004 DER_004  | The Q16 fixed-point representation SHALL use 16 fractional bits (1.0 = 65536). | Derived from the design choice to balance range and precision for control applications; not mandated by any system requirement. | Interface-definition review of Q16 representation. | DO-178C §6.3.2 |
| \anchor DER_005 DER_005  | The library SHALL use custom type aliases (`si32_t`, `si32_u32_t`, etc.) rather than standard `<stdint.h>` types directly. | Derived from namespace isolation and portability strategy; enables compile-time verification of type widths without depending on standard headers in freestanding environments. | Header and type-usage audit. | ECSS-E-ST-40C §5.3.3, DO-178C §6.3.2 |
| \anchor DER_006 DER_006  | The 2D integer vector type (`si32_vec2_t`) SHALL provide a pair of `si32_t` components for geometric coordinate and displacement operations. | Derived from the need for a standardised coordinate structure across geometry and graphics modules; no higher-level system requirement mandates the specific type layout. | Interface-layout review of vector type definitions. | DO-178C §6.3.2 |

---

## 3C. Interface Requirements

This section satisfies EN 50128:2011 §7.2.4.4 and ECSS-E-ST-40C §5.3.3.2.

### 3C.1 Caller Interface Contract

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor IF_001 IF_001  | Every fallible function SHALL communicate success or failure exclusively through its `si32_error_t` return value. | Uniform error channel; no hidden side-band (errno, global flag). | Signature audit; test verification. | DO-178C §6.3.1.c, ISO 26262-6 §7.4.5 |
| \anchor IF_002 IF_002  | Output pointer parameters SHALL contain a valid result only when the function returns `SI32_SUCCESS`. | Prevents use of partial/stale output on error. | Output-unchanged-on-error tests. | ISO 26262-6 §7.4.6, SAFE_007 |
| \anchor IF_003 IF_003  | Callers SHALL NOT pass `SI32_NULL_PTR` for any pointer parameter unless the function documentation explicitly permits it. | NULL pointer detection is a safety net, not a designed input path. | NULL-pointer tests return error. | DO-178C §6.3.2.a, SAFE_001 |
| \anchor IF_004 IF_004  | Functions annotated `SI32_ATTR_CONST` SHALL be safe to call from any context (interrupt, thread, init) with no ordering constraints. | Pure functions have no side effects and require no synchronisation. | Attribute audit; code review. | EN 50128 §7.2.4 |
| \anchor IF_005 IF_005  | The integrator SHALL link only one copy of the library into a given executable image. | Multiple copies may cause symbol conflicts and violate the single-definition rule. | Link-time audit. | ECSS-E-ST-40C §5.3.3 |

### 3C.2 Module Interdependency

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor IF_006 IF_006  | Module headers SHALL NOT include other module headers (no inter-module include dependencies). | Independent compilability (ARCH_001); modular certification boundary. | Per-header compilation test. | DO-178C §6.3.3.a |
| \anchor IF_007 IF_007  | All modules SHALL depend only on `si32_types.h` for type definitions. | Single type-definition authority; prevents circular dependencies. | Include-graph audit. | EN 50128 §7.2.4.4 |

---

## 4. System-Level Requirements

| ID | Requirement | Status | Type | Rationale | Verification | Standard Reference |
| -- | ----------- | ------ | ---- | --------- | ------------ | ------------------ |
| \anchor SYS_001 SYS_001  | The library SHALL be implemented in strict ISO C99 without extensions. | Approved | System | Portability across all safety-certified compilers. | Build with `-std=c99 -pedantic -Werror`. | DO-178C §6.3.1.a, ISO 26262-6 §7.4.1 |
| \anchor SYS_002 SYS_002  | The library SHALL NOT invoke undefined behaviour for any valid input. | Approved | System | Deterministic execution is mandatory for safety certification. | Static analysis (cppcheck), MC/DC testing. | DO-178C §6.3.2.b |
| \anchor SYS_003 SYS_003  | The library SHALL NOT perform dynamic memory allocation. | Approved | System | Deterministic timing; heap fragmentation prevention. | `grep` for `malloc/calloc/realloc/free`; link-time symbol audit. | ISO 26262-6 §7.4.4, MISRA C:2012 Dir 4.12 |
| \anchor SYS_004 SYS_004  | The library SHALL NOT use floating-point arithmetic. | Approved | System | Integer-only targets; reproducible results. | `grep` for `float/double`; compiler flag audit. | EN 50128 Table A.3 |
| \anchor SYS_005 SYS_005  | The library SHALL NOT contain mutable static variables (global state). | Approved | System | Thread safety; reentrancy guarantee. | Static analysis; `nm` symbol audit. | DO-178C §6.3.3.e |
| \anchor SYS_006 SYS_006  | The library SHALL NOT use recursion. | Approved | System | Bounded stack usage; WCET analysability. | Call-graph analysis; static checker. | MISRA C:2012 Rule 17.2, DO-178C §6.3.3.c |
| \anchor SYS_007 SYS_007  | All loops SHALL have provable termination. | Approved | System | WCET analysis requires bounded iteration. | Loop-bound annotation; static analysis. | DO-178C §6.3.3.c, ISO 26262-6 §7.4.9 |
| \anchor SYS_008 SYS_008  | The library SHALL NOT depend on any C standard library function or operating system service. | Approved | System | Freestanding environment compatibility. | No `#include <stdlib.h>`, `<string.h>`, etc.; no OS/API symbol dependencies. | ECSS-E-ST-40C §5.3.3 |
| \anchor SYS_009 SYS_009  | The library SHALL compile without warnings under `-Wall -Wextra -Werror -pedantic`. | Approved | System | Warning-free builds are required for safety certification. | CI build gate. | DO-178C §6.3.4.d |
| \anchor SYS_010 SYS_010  | The library SHALL achieve 100% statement, branch, and decision (MC/DC) coverage. | Approved | System | MC/DC coverage is required at DAL A / ASIL D. | gcov/gcovr coverage gate with `--fail-under-decision 100`. | DO-178C §6.4.4.2, ISO 26262-6 §9.4.5 |
| \anchor SYS_011 SYS_011  | The library SHALL provide deterministic, timing-independent results for all operations. | Approved | System | Predictable execution in real-time contexts. | Constant-time analysis for security-sensitive paths. | ISO 26262-6 §7.4.8, DO-178C §6.3.3.f |
| \anchor SYS_012 SYS_012  | Every public function SHALL be documented with its contract (preconditions, postconditions, error returns). | Approved | System | Formal interface specification. | Doxygen extraction; documentation completeness audit. | DO-178C §6.3.1.b, ISO 26262-6 §7.4.2 |
| \anchor SYS_013 SYS_013  | All public functions SHALL be reentrant and safe to invoke concurrently from multiple threads provided each invocation operates on independent state. | Approved | System | Thread-safe by construction; no global state (SYS_005) guarantees this. | Code review; static analysis for mutable statics. | ISO 26262-6 §7.4.4, NASA-STD-8719.13 §4 |
| \anchor SYS_014 SYS_014  | Every function SHALL have bounded worst-case stack usage (WCSU) determinable by static analysis. | Approved | System | Predictable memory footprint; no VLAs, no recursion, no alloca. | Stack-depth analysis tool; `-fstack-usage` compiler output. | DO-178C §6.3.3.c, EN 50128 Table A.3 |

---

## 5. Architectural Requirements

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor ARCH_001 ARCH_001  | Each module SHALL be independently compilable. | Modular certification; partial integration. | Per-module compilation test. | DO-178C §6.3.3.a |
| \anchor ARCH_002 ARCH_002  | All public functions SHALL follow the naming convention `si32_<prefix>_<name>_f`. | Namespace isolation; automated traceability. | Naming audit script. | ISO 26262-6 §7.4.1 |
| \anchor ARCH_003 ARCH_003  | Fallible functions SHALL return `si32_error_t`; computed values SHALL be delivered via output pointer parameters. | Uniform error handling; no silent failures. | Signature audit. | DO-178C §6.3.1.c |
| \anchor ARCH_004 ARCH_004  | Pure functions (no side effects, result depends only on arguments) SHALL be annotated with `SI32_ATTR_CONST` or `SI32_ATTR_PURE`. | Compiler optimization; formal verification support. | Attribute audit script. | EN 50128 §7.2.4 |
| \anchor ARCH_005 ARCH_005  | All pointer parameters SHALL be declared as `type* const param`. | Prevent accidental pointer re-seating; clarity. | Signature audit. | Project convention |
| \anchor ARCH_006 ARCH_006  | The library SHALL expose a single umbrella header `si32.h` that includes all module headers. | Ease of integration; single compilation unit option. | Header inclusion test. | ECSS-E-ST-40C §5.3.3 |
| \anchor ARCH_007 ARCH_007  | Module headers SHALL be self-contained (includable in isolation without errors). | Independent compilability. | Per-header compilation test. | DO-178C §6.3.3.a |
| \anchor ARCH_008 ARCH_008  | The library SHALL support ILP32, LP64, and LLP64 data models. | Cross-platform portability. | CI builds on 32-bit and 64-bit targets. | ISO 26262-6 §7.4.1 |
| \anchor ARCH_009 ARCH_009  | All internal widening operations SHALL use `si32_i64_t` (exactly 64 bits). | Overflow detection requires wider intermediates. | Type audit. | MISRA C:2012 Rule 10.4 |
| \anchor ARCH_010 ARCH_010  | All `switch` statements SHALL have a `default` case. | Defensive coding; MISRA compliance. | Static analysis; MISRA checker. | MISRA C:2012 Rule 16.4 |

---

## 6. Safety Requirements

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor SAFE_001 SAFE_001  | All pointer parameters SHALL be validated against `SI32_NULL_PTR` at function entry. | Prevent null-pointer dereference (CWE-476). | NULL-pointer test for every pointer parameter. | DO-178C §6.3.2.a, ISO 26262-6 §7.4.5 |
| \anchor SAFE_002 SAFE_002  | Signed integer overflow SHALL never occur. All overflow-prone paths SHALL use unsigned cast or 64-bit widening. | C99 §6.5/5: signed overflow is UB. | Overflow test cases; static analysis. | DO-178C §6.3.2.b, MISRA C:2012 Rule 12.4 |
| \anchor SAFE_003 SAFE_003  | Division and modulus operations SHALL validate the divisor is non-zero before execution. | Division by zero is UB. | Divide-by-zero test for all division functions. | MISRA C:2012 Rule 1.3 |
| \anchor SAFE_004 SAFE_004  | The special case `INT32_MIN / -1` and `INT32_MIN % -1` SHALL be detected and handled (overflow or saturation). | This case causes signed overflow. | Specific boundary tests. | ISO 26262-6 §7.4.5 |
| \anchor SAFE_005 SAFE_005  | Shift amounts SHALL be validated to lie in the range [0, 31] for 32-bit operations. | Shift by >= width is UB in C99. | Boundary shift tests. | MISRA C:2012 Rule 12.2 |
| \anchor SAFE_006 SAFE_006  | Error checking order SHALL be: NULL pointers → domain/argument validity → overflow → computation. | Consistent, predictable error reporting. | Code review; test ordering. | DO-178C §6.3.1.d |
| \anchor SAFE_007 SAFE_007  | No function SHALL produce a side effect that is observable if an error is returned. | Atomicity of operations from the caller's perspective. | Test that output parameters are unchanged on error. | ISO 26262-6 §7.4.6 |
| \anchor SAFE_008 SAFE_008  | The library SHALL NOT use `goto`. | Control-flow complexity reduction. | `grep` audit; static analysis. | MISRA C:2012 Rule 15.1 |
| \anchor SAFE_009 SAFE_009  | The library SHALL NOT use VLAs or `alloca`. | Unbounded stack usage. | Compiler flag `-Werror=vla`; static analysis. | DO-178C §6.3.3.c, MISRA C:2012 Rule 18.8 |
| \anchor SAFE_010 SAFE_010  | No implicit narrowing casts SHALL occur. | Data loss prevention. | `-Wconversion -Werror`; static analysis. | MISRA C:2012 Rule 10.3 |
| \anchor SAFE_011 SAFE_011  | All wrapping arithmetic SHALL be performed via explicit unsigned cast: `(si32_t)((si32_u32_t)a op (si32_u32_t)b)`. | Defined two's-complement semantics without UB. | Code review; pattern audit. | ISO 26262-6 §7.4.5 |
| \anchor SAFE_012 SAFE_012  | Security-sensitive operations (comparison, selection) SHALL execute in constant time. | Side-channel resistance. | Timing analysis; constant-time module tests. | DO-178C §6.3.2.c |

---

## 7. Error Handling Requirements

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor ERR_001 ERR_001  | `SI32_SUCCESS` (value 0) SHALL be returned on successful completion. | Uniform success indication. | All nominal tests verify return == 0. | DO-178C §6.3.1.c |
| \anchor ERR_002 ERR_002  | `SI32_ERROR_NULL_POINTER` (value -1) SHALL be returned when any pointer parameter is `SI32_NULL_PTR`. | Fail-safe for programming errors. | NULL tests for every pointer parameter. | ISO 26262-6 §7.4.5 |
| \anchor ERR_003 ERR_003  | `SI32_ERROR_OUT_OF_RANGE` (value -2) SHALL be returned when an index, position, shift, or width argument is outside the valid range. | Range enforcement. | Out-of-range tests. | ISO 26262-6 §7.4.5 |
| \anchor ERR_004 ERR_004  | `SI32_ERROR_OVERFLOW` (value -3) SHALL be returned when an arithmetic result exceeds the representable range of `si32_t`. | Overflow detection without UB. | Overflow boundary tests. | DO-178C §6.3.2.b |
| \anchor ERR_005 ERR_005  | `SI32_ERROR_INVALID_ARGUMENT` (value -4) SHALL be returned for parameter combinations that are logically invalid (e.g., min > max, negative count). | Input validation. | Invalid-argument tests. | ISO 26262-6 §7.4.5 |
| \anchor ERR_006 ERR_006  | `SI32_ERROR_DIVIDE_BY_ZERO` (value -5) SHALL be returned when a divisor is zero. | Division by zero prevention. | Zero-divisor tests. | MISRA C:2012 Rule 1.3 |
| \anchor ERR_007 ERR_007  | `SI32_ERROR_DOMAIN` (value -6) SHALL be returned for mathematical domain violations (e.g., sqrt of negative, lo > hi). | Domain enforcement. | Domain-violation tests. | DO-178C §6.3.2.a |
| \anchor ERR_008 ERR_008  | `SI32_ERROR_NOT_FOUND` (value -7) SHALL be returned when no valid result exists in the representable range or a search yields no result. | Explicit absence indication. | Not-found tests. | DO-178C §6.3.1.c |
| \anchor ERR_009 ERR_009  | `SI32_ERROR_NOT_INVERTIBLE` (value -8) SHALL be returned when a modular inverse does not exist (gcd != 1). | Modular arithmetic domain enforcement. | Non-invertible input tests. | DO-178C §6.3.2.a |
| \anchor ERR_010 ERR_010  | `SI32_ERROR_INVALID_FORMAT` (value -9) SHALL be returned when input data has invalid encoding (e.g., a BCD nibble > 9). | Data integrity at decode boundaries. | Invalid-format tests. | ISO 26262-6 §7.4.5 |
| \anchor ERR_011 ERR_011  | `SI32_ERROR_TRUNCATED` (value -10) SHALL be returned when an input buffer ends before a complete value can be decoded. | Incomplete-read detection. | Truncated-input tests. | ISO 26262-6 §7.4.5 |
| \anchor ERR_012 ERR_012  | `SI32_ERROR_CONVERGENCE` (value -11) SHALL be returned when an iterative algorithm fails to converge within its iteration limit. | Bounded computation guarantee. | Non-convergence tests. | DO-178C §6.3.3.c |

---

## 8. Type System Requirements

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor TYPE_001 TYPE_001  | `si32_t` SHALL be a typedef for a signed 32-bit integer (exactly 32 bits). | Core data type width guarantee. | Compile-time static assertion. | ISO 26262-6 §7.4.1 |
| \anchor TYPE_002 TYPE_002  | `si32_u32_t` SHALL be a typedef for an unsigned 32-bit integer (exactly 32 bits). | Wrapping arithmetic support. | Compile-time static assertion. | ISO 26262-6 §7.4.1 |
| \anchor TYPE_003 TYPE_003  | `si32_i64_t` SHALL be a typedef for a signed 64-bit integer (exactly 64 bits). | Widening multiplication. | Compile-time static assertion. | ISO 26262-6 §7.4.1 |
| \anchor TYPE_004 TYPE_004  | `si32_bool_t` SHALL be a typedef representing Boolean values, with constants `SI32_TRUE` (1) and `SI32_FALSE` (0). | Explicit Boolean semantics without C99 `_Bool`. | Type audit. | MISRA C:2012 Rule 10.1 |
| \anchor TYPE_005 TYPE_005  | `si32_error_t` SHALL be a typedef for a signed 32-bit integer used exclusively for error code returns. | Uniform error type. | Signature audit. | DO-178C §6.3.1.c |
| \anchor TYPE_006 TYPE_006  | `si32_size_t` and `si32_ssize_t` SHALL map to `si32_u32_t` and `si32_i32_t` when `SI32_DATA_MODEL == SI32_DATA_MODEL_ILP32`, and SHALL map to `si32_u64_t` and `si32_i64_t` when `SI32_DATA_MODEL` is `SI32_DATA_MODEL_LP64` or `SI32_DATA_MODEL_LLP64`. | ABI-width portability for buffer operations. | Compile-time configuration test for each supported data model. | ECSS-E-ST-40C §5.3.3 |
| \anchor TYPE_007 TYPE_007  | All type widths SHALL be verified at compile time via static assertions. | Prevent silent miscompilation on non-conforming platforms. | `SI32_STATIC_ASSERT` in `si32_types.h`. | DO-178C §6.3.4.b |

---

## 9. Per-Module Functional Requirements

### 9.0 Universal Rules and Acceptance Criteria

This section defines rules that apply uniformly to all 75 module requirement
sets below. These rules eliminate ambiguity, establish measurable acceptance
criteria, and satisfy NASA-STD-8719.13 §4.2.

**Criticality**: All per-module requirements inherit SCLS_001 (DAL A / ASIL D /
SIL 4 / Category A / Class A). No module has a lower integrity classification.

**Standard References**: All XXX_001 requirements derive from DO-178C §6.3.1.a
(correct function behaviour). All XXX_002 requirements derive from SAFE_001
and ISO 26262-6 §7.4.5 (error detection). All XXX_003 requirements derive
from SAFE_002--SAFE_006 and DO-178C §6.3.2.b (robustness). All XXX_004
requirements derive from DO-178C §6.4.4.2 and ISO 26262-6 §9.4.5 (structural
coverage at boundary values).

**Rationale**: Each module provides a cohesive set of deterministic integer
operations whose correctness is critical to the calling safety function.
Partitioning into four categories ensures complete test coverage across
nominal, defensive, error, and boundary dimensions.

**Acceptance Criteria** (universal, applicable to all XXX_001--004):

| Category | Acceptance Criterion |
| -------- | -------------------- |
| XXX_001 (Nominal) | 100% of module functions are exercised with at least 3 representative valid-input test vectors per function. Each test SHALL verify the output value equals the mathematically expected result and the return code equals `SI32_SUCCESS`. |
| XXX_002 (NULL Safety) | 100% of pointer parameters across all module functions are tested with `SI32_NULL_PTR`. Each test SHALL verify the return code equals `SI32_ERROR_NULL_POINTER` and that no output parameter is modified. |
| XXX_003 (Error/Overflow) | Every documented error path in the module (overflow, divide-by-zero, domain, invalid argument, out-of-range) is exercised by at least 1 dedicated test case. Each test SHALL verify the correct `si32_error_t` code is returned and no output parameter is modified. |
| XXX_004 (Boundary) | Every function is tested with inputs at the representable extremes (`INT32_MIN`, `INT32_MAX`, `0`, `±1`) and at module-specific domain limits. Each test SHALL verify correct output or correct error code at these boundaries. |

**Error Code Applicability Rule**: Each per-module XXX_003 requirement SHALL
name the exact `si32_error_t` codes that apply to that module. The authoritative
per-function allocation of those codes is the function-level Doxygen `@return`
documentation in `docs/API-LIBSI32-001_Complete-Function-Reference.md`.

Each module has four requirement categories per the project traceability scheme:

| Suffix | Category | Description |
| ------ | -------- | ----------- |
| _001 | Nominal | Correct computation for valid inputs. |
| _002 | NULL Safety | NULL pointer rejection for every pointer parameter. |
| _003 | Error/Overflow | Overflow, divide-by-zero, invalid argument, and domain error detection. |
| _004 | Boundary | Boundary value correctness (INT32_MIN, INT32_MAX, zero, limits). |

---

### 9.1 ACC -- Access Control and Privilege Gating (8 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor ACC_001 ACC_001  | All access-control and privilege-gating functions SHALL produce correct results for valid inputs. | Nominal test cases. |
| \anchor ACC_002 ACC_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor ACC_003 ACC_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid privilege levels and `SI32_ERROR_OUT_OF_RANGE` for exhausted token counts. | Error-path tests. |
| \anchor ACC_004 ACC_004  | Functions SHALL behave correctly at boundary conditions (zero tokens, maximum privilege level, wrapped indices). | Boundary tests. |

### 9.2 ALG -- Algorithm Utilities (22 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor ALG_001 ALG_001  | All algorithm utility functions SHALL produce correct results for valid inputs. | Nominal test cases. |
| \anchor ALG_002 ALG_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor ALG_003 ALG_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` or `SI32_ERROR_INVALID_ARGUMENT` for overflow or invalid inputs (zero-length, negative counts). | Error-path tests. |
| \anchor ALG_004 ALG_004  | Functions SHALL behave correctly at boundary conditions (single-element arrays, maximum values, empty sequences). | Boundary tests. |

### 9.3 ANG -- Wrap-Safe Angle Arithmetic (11 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor ANG_001 ANG_001  | All angle arithmetic functions SHALL produce correct wrap-safe results for valid inputs. | Nominal test cases. |
| \anchor ANG_002 ANG_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor ANG_003 ANG_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid period values. | Error-path tests. |
| \anchor ANG_004 ANG_004  | Functions SHALL behave correctly at wrap boundaries (period/2, -period/2, exact midpoints). | Boundary tests. |

### 9.4 CHK -- Checked Arithmetic (34 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CHK_001 CHK_001  | All checked arithmetic functions SHALL produce mathematically correct results when no overflow occurs. | Nominal test cases. |
| \anchor CHK_002 CHK_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CHK_003 CHK_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` when the result exceeds [INT32_MIN, INT32_MAX], and `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors. | Overflow/error tests. |
| \anchor CHK_004 CHK_004  | Functions SHALL behave correctly at INT32_MIN, INT32_MAX, zero, and the INT32_MIN/-1 boundary. | Boundary tests. |

### 9.5 SAT -- Saturating Arithmetic (19 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SAT_001 SAT_001  | All saturating arithmetic functions SHALL produce correct results, clamping to INT32_MIN/INT32_MAX on overflow. | Nominal test cases. |
| \anchor SAT_002 SAT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor SAT_003 SAT_003  | Functions SHALL saturate (not overflow) for all inputs that would cause signed overflow. | Saturation tests. |
| \anchor SAT_004 SAT_004  | Functions SHALL behave correctly at INT32_MIN, INT32_MAX, zero, and negative shift counts. | Boundary tests. |

### 9.6 WRP -- Wrapping Arithmetic (18 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor WRP_001 WRP_001  | All wrapping arithmetic functions SHALL produce two's-complement wrap-around results. | Nominal test cases. |
| \anchor WRP_002 WRP_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor WRP_003 WRP_003  | Division/modulus functions SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors. | Error-path tests. |
| \anchor WRP_004 WRP_004  | Functions SHALL correctly wrap at INT32_MIN and INT32_MAX boundaries. | Boundary tests. |

### 9.7 ARR -- Array Utilities (16 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor ARR_001 ARR_001  | All array utility functions SHALL produce correct results for valid sorted/unsorted arrays. | Nominal test cases. |
| \anchor ARR_002 ARR_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor ARR_003 ARR_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for zero-count or negative-count inputs, and `SI32_ERROR_OUT_OF_RANGE` for insufficient capacity. | Error-path tests. |
| \anchor ARR_004 ARR_004  | Functions SHALL behave correctly for single-element arrays, full heaps, and maximum-value elements. | Boundary tests. |

### 9.8 BIST -- Built-In Self-Test Primitives (11 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor BIST_001 BIST_001  | All BIST functions SHALL produce deterministic, correct test patterns and verification results. | Nominal test cases. |
| \anchor BIST_002 BIST_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor BIST_003 BIST_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid step values and `SI32_ERROR_INVALID_ARGUMENT` for invalid address parameters. | Error-path tests. |
| \anchor BIST_004 BIST_004  | Functions SHALL behave correctly at step 0, step 31, and maximum address values. | Boundary tests. |

### 9.9 BIT -- Bit Operations (60 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor BIT_001 BIT_001  | All bit-manipulation functions SHALL produce correct results for valid inputs. | Nominal test cases. |
| \anchor BIT_002 BIT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor BIT_003 BIT_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for out-of-range bit positions or zero inputs where undefined. | Error-path tests. |
| \anchor BIT_004 BIT_004  | Functions SHALL behave correctly for 0x00000000, 0xFFFFFFFF, single-bit values, and position 0/31. | Boundary tests. |

### 9.10 BMP -- Bitmap Utilities (22 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor BMP_001 BMP_001  | All bitmap functions SHALL produce correct results for valid word arrays and bit indices. | Nominal test cases. |
| \anchor BMP_002 BMP_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor BMP_003 BMP_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for bit indices exceeding word_count × 32. | Error-path tests. |
| \anchor BMP_004 BMP_004  | Functions SHALL behave correctly at bit index 0, last valid bit, and full/empty bitmaps. | Boundary tests. |

### 9.11 BW -- Bitwise Operations (23 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor BW_001 BW_001  | All bitwise functions SHALL produce correct results for valid inputs. | Nominal test cases. |
| \anchor BW_002 BW_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor BW_003 BW_003  | Shift functions SHALL reject shift counts outside [0, 31] with `SI32_ERROR_OUT_OF_RANGE`. Non-shift bitwise functions SHALL return `SI32_ERROR_DOMAIN` for domain violations as applicable. | Error-path tests. |
| \anchor BW_004 BW_004  | Functions SHALL behave correctly for 0, -1, INT32_MIN, INT32_MAX, shift=0, shift=31. | Boundary tests. |

### 9.12 BUF -- Buffer Safety and ABI-Width Size Helpers (19 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor BUF_001 BUF_001  | All buffer-safety functions SHALL produce correct results for valid sizes, offsets, and capacities. | Nominal test cases. |
| \anchor BUF_002 BUF_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor BUF_003 BUF_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for size computations exceeding representable range, and `SI32_ERROR_INVALID_ARGUMENT` for zero alignment. | Error-path tests. |
| \anchor BUF_004 BUF_004  | Functions SHALL behave correctly at SIZE_MAX, zero offset, zero stride, and capacity=1. | Boundary tests. |

### 9.13 BYT -- Byte Encoding (43 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor BYT_001 BYT_001  | All byte-encoding functions SHALL correctly decompose and compose values in little-endian and big-endian order. | Nominal test cases. |
| \anchor BYT_002 BYT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor BYT_003 BYT_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for byte indices outside [0, 3]. | Error-path tests. |
| \anchor BYT_004 BYT_004  | Functions SHALL behave correctly for 0x00000000, 0xFFFFFFFF, 0x80000000, and single-byte patterns. | Boundary tests. |

### 9.14 CAL -- Sensor Calibration and Scaling (11 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CAL_001 CAL_001  | All calibration functions SHALL produce correct scaled/offset results for valid inputs. `si32_cal_adc_to_mv_f` SHALL return `SI32_ERROR_INVALID_ARGUMENT` when `raw < 0` or `raw >= 2^bits`, `SI32_ERROR_DOMAIN` when `vref_mv <= 0`. `si32_cal_ntc_resistance_f` SHALL return `SI32_ERROR_DOMAIN` when `r_ref_ohm <= 0`. | Nominal, domain-error, and NULL tests. |
| \anchor CAL_002 CAL_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CAL_003 CAL_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid scale factors or unsupported calibration configurations, `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors, and `SI32_ERROR_DOMAIN` for non-monotonic calibration curves. | Error-path tests. |
| \anchor CAL_004 CAL_004  | Functions SHALL behave correctly at zero input, maximum sensor values, and unity scale. | Boundary tests. |

### 9.15 CMP -- Comparison (23 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CMP_001 CMP_001  | All comparison functions SHALL produce correct ordering/equality results for valid inputs. | Nominal test cases. |
| \anchor CMP_002 CMP_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CMP_003 CMP_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid comparison parameters (e.g., unsupported comparison mode). | Error-path tests. |
| \anchor CMP_004 CMP_004  | Functions SHALL behave correctly for equal values, INT32_MIN vs INT32_MAX, and zero. | Boundary tests. |
| \anchor CMP_005 CMP_005  | `si32_cmp_le_f` SHALL return SI32_TRUE iff a <= b. | Nominal and boundary tests. |
| \anchor CMP_006 CMP_006  | `si32_cmp_gt_f` SHALL return SI32_TRUE iff a > b. | Nominal and boundary tests. |
| \anchor CMP_007 CMP_007  | `si32_cmp_ge_f` SHALL return SI32_TRUE iff a >= b. | Nominal and boundary tests. |
| \anchor CMP_008 CMP_008  | `si32_cmp_minmax_f` SHALL store min(a,b) and max(a,b) through the output pointers and return SI32_ERROR_NULL_POINTER if any pointer is SI32_NULL_PTR. | Nominal, NULL, and boundary tests. |
| \anchor CMP_009 CMP_009  | `si32_cmp_minmax3_f` SHALL store min(a,b,c) and max(a,b,c) through the output pointers and return SI32_ERROR_NULL_POINTER if any pointer is SI32_NULL_PTR. | Nominal, NULL, and boundary tests. |
| \anchor CMP_010 CMP_010  | `si32_cmp_sign_f` SHALL return SI32_SIGN_NEGATIVE, SI32_SIGN_ZERO, or SI32_SIGN_POSITIVE. | Nominal and boundary tests. |
| \anchor CMP_011 CMP_011  | `si32_cmp_is_zero_f` SHALL return SI32_TRUE iff a == 0. | Nominal and boundary tests. |
| \anchor CMP_012 CMP_012  | `si32_cmp_is_positive_f` SHALL return SI32_TRUE iff a > 0. | Nominal and boundary tests. |
| \anchor CMP_013 CMP_013  | `si32_cmp_is_negative_f` SHALL return SI32_TRUE iff a < 0. | Nominal and boundary tests. |
| \anchor CMP_014 CMP_014  | `si32_cmp_is_non_positive_f` SHALL return SI32_TRUE iff a <= 0. | Nominal and boundary tests. |
| \anchor CMP_015 CMP_015  | `si32_cmp_is_non_negative_f` SHALL return SI32_TRUE iff a >= 0. | Nominal and boundary tests. |
| \anchor CMP_016 CMP_016  | `si32_cmp_is_even_f` SHALL return SI32_TRUE iff (a & 1) == 0. | Nominal and boundary tests. |
| \anchor CMP_017 CMP_017  | `si32_cmp_is_odd_f` SHALL return SI32_TRUE iff (a & 1) != 0. | Nominal and boundary tests. |
| \anchor CMP_018 CMP_018  | `si32_cmp_is_divisible_f` SHALL return SI32_TRUE iff b != 0 and a % b == 0; SHALL return SI32_FALSE when b == 0. | Nominal, zero-divisor, and boundary tests. |
| \anchor CMP_019 CMP_019  | `si32_cmp_in_range_f` SHALL return SI32_TRUE iff min <= value <= max. | Nominal and boundary tests. |
| \anchor CMP_020 CMP_020  | `si32_cmp_is_between_exclusive_f` SHALL return SI32_TRUE iff lo < value < hi. | Nominal and boundary tests. |
| \anchor CMP_021 CMP_021  | `si32_cmp_cmp_abs_f` SHALL return the three-way comparison of abs(a) and abs(b) using 64-bit widening to handle INT32_MIN safely. | Nominal, INT32_MIN, and boundary tests. |
| \anchor CMP_022 CMP_022  | `si32_cmp_is_multiple_of_f` SHALL return SI32_TRUE iff b != 0 and a % b == 0; SHALL return SI32_FALSE when b == 0. | Nominal, zero-divisor, and boundary tests. |
| \anchor CMP_026 CMP_026  | `si32_cmp_clamp_to_range_f` SHALL return lo if value < lo, hi if value > hi, and value otherwise. Caller ensures lo <= hi. | Nominal and boundary tests. |

### 9.16 CQ -- AUTOSAR/OSEK Communication Queue Safety (7 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CQ_001 CQ_001  | All communication queue functions SHALL produce correct results for valid queue states. | Nominal test cases. |
| \anchor CQ_002 CQ_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CQ_003 CQ_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for full queues and `SI32_ERROR_INVALID_ARGUMENT` for invalid arguments. | Error-path tests. |
| \anchor CQ_004 CQ_004  | Functions SHALL behave correctly at empty queue, full queue, and capacity=1. | Boundary tests. |
| \anchor CQ_005 CQ_005  | `si32_cq_warn_level_f` SHALL return SI32_TRUE iff occupancy reaches the configured warning threshold. | Nominal and boundary tests. |
| \anchor CQ_006 CQ_006  | `si32_cq_aged_priority_f` SHALL return an age-promoted priority clamped to max_priority; SHALL return SI32_ERROR_INVALID_ARGUMENT when ticks_per_boost <= 0. | Nominal, zero-boost, and boundary tests. |
| \anchor CQ_007 CQ_007  | `si32_cq_valid_f` SHALL return SI32_TRUE only for structurally valid queue descriptors. | Nominal and structural-invalid tests. |

### 9.17 CT -- Constant-Time Operations (65 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CT_001 CT_001  | All constant-time functions SHALL produce correct results independent of input values. | Nominal test cases. |
| \anchor CT_002 CT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CT_003 CT_003  | Functions SHALL not exhibit timing variation based on input values or comparison outcomes. | Timing-stability tests; error-path tests. |
| \anchor CT_004 CT_004  | Functions SHALL behave correctly for 0, -1, INT32_MIN, INT32_MAX, and equal/unequal inputs. | Boundary tests. |
| \anchor CT_005 CT_005  | `si32_ct_le_f` SHALL return the all-ones mask iff a <= b, else the all-zero mask. | Nominal and boundary tests. |
| \anchor CT_006 CT_006  | `si32_ct_gt_f` SHALL return the all-ones mask iff a > b, else the all-zero mask. | Nominal and boundary tests. |
| \anchor CT_007 CT_007  | `si32_ct_ge_f` SHALL return the all-ones mask iff a >= b, else the all-zero mask. | Nominal and boundary tests. |
| \anchor CT_008 CT_008  | `si32_ct_in_range_f` SHALL return the all-ones mask iff min <= value <= max. | Nominal and boundary tests. |
| \anchor CT_009 CT_009  | `si32_ct_cond_swap_f` SHALL atomically swap `*a` and `*b` when swap == SI32_TRUE; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs. | Nominal and NULL tests. |
| \anchor CT_010 CT_010  | `si32_ct_cond_move_f` SHALL overwrite *dst with src when take == SI32_TRUE; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR dst. | Nominal and NULL tests. |
| \anchor CT_011 CT_011  | `si32_ct_is_zero_f` SHALL return SI32_TRUE iff a == 0. | Nominal and boundary tests. |
| \anchor CT_012 CT_012  | `si32_ct_sign_f` SHALL return the sign of a as SI32_SIGN_NEGATIVE, SI32_SIGN_ZERO, or SI32_SIGN_POSITIVE. | Nominal and boundary tests. |
| \anchor CT_013 CT_013  | `si32_ct_byte_get_f` SHALL extract the byte at the given byte index of a 32-bit value without branches. | Nominal and boundary tests. |
| \anchor CT_014 CT_014  | `si32_ct_select_array_f` SHALL return arr[index] without revealing the index via timing; SHALL return SI32_ERROR_OUT_OF_RANGE when index >= len. | Nominal, OOB, and NULL tests. |
| \anchor CT_015 CT_015  | `si32_ct_verify_eq_f` SHALL return SI32_TRUE iff a == b using a timing-stable comparison. | Nominal and boundary tests. |
| \anchor CT_016 CT_016  | `si32_ct_is_nonzero_f` SHALL return SI32_TRUE iff a != 0. | Nominal and boundary tests. |
| \anchor CT_017 CT_017  | `si32_ct_array_write_f` SHALL write value to arr[index] without revealing the index via timing; SHALL return SI32_ERROR_OUT_OF_RANGE when index >= len. | Nominal, OOB, and NULL tests. |
| \anchor CT_018 CT_018  | `si32_ct_byte_eq_f` SHALL return the all-ones mask iff a == b (byte comparison), else all-zero mask. | Nominal and boundary tests. |
| \anchor CT_019 CT_019  | `si32_ct_is_negative_f` SHALL return SI32_TRUE iff a < 0. | Nominal and boundary tests. |
| \anchor CT_020 CT_020  | `si32_ct_conditional_copy_array_f` SHALL copy src[] to dst[] when cond == SI32_TRUE; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs. | Nominal and NULL tests. |
| \anchor CT_021 CT_021  | `si32_ct_is_power_of_two_f` SHALL return SI32_TRUE iff a > 0 and exactly one bit is set. | Nominal, zero, and boundary tests. |
| \anchor CT_022 CT_022  | `si32_ct_eq_array_f` SHALL return SI32_TRUE iff all n elements of a[] and b[] are equal (constant-time full scan). | Nominal, mismatch, and NULL tests. |
| \anchor CT_023 CT_023  | `si32_ct_lex_cmp_array_f` SHALL return the lexicographic three-way comparison of two arrays of equal length. | Nominal and boundary tests. |
| \anchor CT_024 CT_024  | `si32_ct_eq_bytes_f` SHALL return SI32_TRUE iff all n bytes of a and b are equal (constant-time full scan). | Nominal, mismatch, and NULL tests. |
| \anchor CT_025 CT_025  | `si32_ct_cmp_limb_array_f` SHALL return the most-significant-first three-way comparison of two limb arrays. Execution is variable-time; see @warning in header. | Nominal and boundary tests. |
| \anchor CT_026 CT_026  | `si32_ct_cond_swap_limb_array_f` SHALL conditionally swap two limb arrays; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs. | Nominal and NULL tests. |
| \anchor CT_027 CT_027  | `si32_ct_select_limb_array_f` SHALL select between two limb arrays based on take_a; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs. | Nominal and NULL tests. |
| \anchor CT_028 CT_028  | `si32_ct_find_first_nonzero_f` SHALL return the index of the first non-zero element or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header. | Nominal, all-zero, and NULL tests. |
| \anchor CT_029 CT_029  | `si32_ct_bitmap_popcount_f` SHALL return the total count of set bits across all words; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs. | Nominal and NULL tests. |
| \anchor CT_030 CT_030  | `si32_ct_reduce_xor_array_f` SHALL return the XOR of all elements; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs. | Nominal and NULL tests. |
| \anchor CT_031 CT_031  | `si32_ct_count_nonzero_f` SHALL return the count of non-zero elements; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs. | Nominal and NULL tests. |
| \anchor CT_032 CT_032  | `si32_ct_find_mismatch_index_f` SHALL return the index of the first mismatch or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header. | Nominal, matching, and NULL tests. |
| \anchor CT_033 CT_033  | `si32_ct_bitmap_find_first_set_f` SHALL return the bit index of the first set bit or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header. | Nominal, all-clear, and NULL tests. |
| \anchor CT_034 CT_034  | `si32_ct_bitmap_find_first_clear_f` SHALL return the bit index of the first clear bit or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header. | Nominal, all-set, and NULL tests. |
| \anchor CT_042 CT_042  | `si32_ct_min_f` SHALL return the smaller of a and b without branches. | Nominal and boundary tests. |
| \anchor CT_043 CT_043  | `si32_ct_max_f` SHALL return the larger of a and b without branches. | Nominal and boundary tests. |
| \anchor CT_046 CT_046  | `si32_ct_abs_f` SHALL return the absolute value of a clamped to INT32_MAX for INT32_MIN. | Nominal, INT32_MIN, and boundary tests. |
| \anchor CT_049 CT_049  | `si32_ct_cond_sub_f` SHALL return a - b when cond == SI32_TRUE, else a, without branches. | Nominal and boundary tests. |
| \anchor CT_050 CT_050  | `si32_ct_abs_diff_f` SHALL return abs(a - b) saturated to INT32_MAX. Execution is variable-time; see @warning in header. | Nominal, overflow, and boundary tests. |
| \anchor CT_053 CT_053  | `si32_ct_cond_xor_f` SHALL return a XOR b when cond == SI32_TRUE, else a, without branches. | Nominal and boundary tests. |
| \anchor CT_054 CT_054  | `si32_ct_select_bit_f` SHALL return the n-th bit of val as 0 or 1 without branches. | Nominal and boundary tests. |
| \anchor CT_055 CT_055  | `si32_ct_popcount_f` SHALL return the number of set bits in a 32-bit value using a branch-free algorithm. | Nominal and boundary tests. |
| \anchor CT_056 CT_056  | `si32_ct_reduce_or_f` SHALL return the bitwise OR of all elements in an array without early exit. | Nominal and boundary tests. |
| \anchor CT_057 CT_057  | `si32_ct_barrier_f` SHALL perform a volatile read of *ptr to prevent dead-store elimination without modifying the value. | Nominal tests. |
| \anchor CT_059 CT_059  | `si32_ct_mod_pow2_f` SHALL return a MOD 2^k using bitmask arithmetic without branches. | Nominal and boundary tests. |
| \anchor CT_061 CT_061  | `si32_ct_select_3way_f` SHALL return one of three values based on a three-way comparison without branches. | Nominal and boundary tests. |
| \anchor CT_062 CT_062  | `si32_ct_cond_or_f` SHALL return a OR b when cond == SI32_TRUE, else a, without branches. | Nominal and boundary tests. |
| \anchor CT_063 CT_063  | `si32_ct_min3_f` SHALL return the minimum of three values without branches. | Nominal and boundary tests. |
| \anchor CT_064 CT_064  | `si32_ct_max3_f` SHALL return the maximum of three values without branches. | Nominal and boundary tests. |
| \anchor CT_065 CT_065  | `si32_ct_median3_f` SHALL return the median of three values without branches. | Nominal and boundary tests. |
| \anchor CT_066 CT_066  | `si32_ct_clamp_symmetric_f` SHALL clamp a to the range [-limit, +limit] without branches. | Nominal and boundary tests. |
| \anchor CT_068 CT_068  | `si32_ct_mux_f` SHALL select between a (cond=1) and b (cond=0) via bitmask without branches. | Nominal and boundary tests. |
| \anchor CT_072 CT_072  | `si32_ct_zeroize_f` SHALL write zero to *ptr through a volatile barrier to prevent dead-store elimination. | Nominal tests. |
| \anchor CT_073 CT_073  | `si32_ct_zeroize_array_f` SHALL write zero to each element of arr[] through a volatile barrier to prevent dead-store elimination. | Nominal and boundary tests. |
| \anchor CT_074 CT_074  | `si32_ct_mask_from_bool_f` SHALL return the all-ones mask (0xFFFFFFFF) when b == SI32_TRUE, else all-zero mask. | Nominal and boundary tests. |
| \anchor CT_075 CT_075  | `si32_ct_select_f` SHALL return a when mask is all-ones and b when mask is all-zero, via bitwise mux. | Nominal and boundary tests. |
| \anchor CT_076 CT_076  | `si32_ct_neg_f` SHALL return the negation of a saturated to INT32_MAX for INT32_MIN input. | Nominal, INT32_MIN, and boundary tests. |
| \anchor CT_077 CT_077  | `si32_ct_clamp_f` SHALL clamp a to [lo, hi] without branches; caller ensures lo <= hi. | Nominal and boundary tests. |
| \anchor CT_078 CT_078  | `si32_ct_cond_neg_f` SHALL return -a when cond == SI32_TRUE, else a, without branches. | Nominal and boundary tests. |
| \anchor CT_079 CT_079  | `si32_ct_cond_add_f` SHALL return a + b when cond == SI32_TRUE, else a, without branches. | Nominal and boundary tests. |
| \anchor CT_080 CT_080  | `si32_ct_mul_f` SHALL return a * b using 64-bit widening to avoid signed overflow. | Nominal and boundary tests. |
| \anchor CT_081 CT_081  | `si32_ct_div_pow2_f` SHALL return a arithmetic right-shifted by k bits without branches. | Nominal and boundary tests. |
| \anchor CT_082 CT_082  | `si32_ct_lookup_table_f` SHALL scan the full table and return the matching entry value without early exit; SHALL return SI32_ERROR_NOT_FOUND if the key is absent. | Nominal, absent-key, and NULL tests. |
| \anchor CT_083 CT_083  | `si32_ct_mask_eq_zero_f` SHALL return the all-ones mask (0xFFFFFFFF) when a == 0, else all-zero mask. | Nominal and boundary tests. |
| \anchor CT_084 CT_084  | `si32_ct_mask_lt_f` SHALL return the all-ones mask (0xFFFFFFFF) when a < b, else the all-zero mask (0x00000000). | Nominal, equal, and boundary tests. |

### 9.18 CON -- Constants (11 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CON_001 CON_001  | All constant-access functions SHALL return the correct mathematical or system constant. | Nominal test cases. |
| \anchor CON_002 CON_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CON_003 CON_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for invalid arguments to domain-constrained helpers (e.g., `si32_con_clamp_f` with lo > hi) and `SI32_ERROR_OVERFLOW` when results exceed representable range (e.g., `si32_con_abs_safe_f` with INT32_MIN). | Error-path tests. |
| \anchor CON_004 CON_004  | Boundary-query functions (`si32_con_minimum_f`, `si32_con_maximum_f`, `si32_con_zero_f`, `si32_con_one_f`, `si32_con_is_min_f`, `si32_con_is_max_f`, `si32_con_sign_f`) SHALL return correct values at INT32_MIN, INT32_MAX, 0, and ±1 boundaries. | Boundary tests. |
| \anchor CON_005 CON_005  | `si32_con_abs_safe_f` SHALL return `SI32_SUCCESS` and store the saturating absolute value in `*result`; for `INT32_MIN` it SHALL store `INT32_MAX`; it SHALL return `SI32_ERROR_NULL_POINTER` if `result` is SI32_NULL_PTR. | Nominal, INT32_MIN boundary, and NULL pointer tests. |
| \anchor CON_006 CON_006  | `si32_con_one_f` SHALL return 1. | Nominal test. |
| \anchor CON_007 CON_007  | `si32_con_sign_f` SHALL return -1 for negative values, 0 for zero, and +1 for positive values. | Nominal and boundary tests. |
| \anchor CON_008 CON_008  | `si32_con_swap_f` SHALL exchange the values at two non-null pointers and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` if either pointer is SI32_NULL_PTR. | Nominal and NULL pointer tests. |
| \anchor CON_009 CON_009  | `si32_con_error_string_f` SHALL return a non-null static string for any `si32_error_t` value; for unrecognised error codes it SHALL return the static fallback string "Unknown error code". | Nominal, all-enum-values, and unrecognised-code tests. |
| \anchor CON_010 CON_010  | `si32_con_is_min_f` SHALL return `SI32_TRUE` if and only if the argument equals `INT32_MIN`, and `SI32_FALSE` otherwise. | Nominal and boundary tests. |
| \anchor CON_011 CON_011  | `si32_con_clamp_f` SHALL clamp `value` to `[lo, hi]` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` if `result` is SI32_NULL_PTR and `SI32_ERROR_DOMAIN` if `lo > hi`. | Nominal, NULL pointer, domain-error, and boundary tests. |

### 9.19 CTL -- Control and Estimation (25 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CTL_001 CTL_001  | All control/estimation functions SHALL produce correct PID, filter, and estimator outputs for valid inputs. | Nominal test cases. |
| \anchor CTL_002 CTL_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CTL_003 CTL_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid gains or time constants, and `SI32_ERROR_DIVIDE_BY_ZERO` for zero-denominator control terms. | Error-path tests. |
| \anchor CTL_004 CTL_004  | Functions SHALL behave correctly at zero error, maximum error, and integrator wind-up boundaries. | Boundary tests. |
| \anchor CTL_005 CTL_005  | `si32_ctl_alpha_beta_step_q16_f` SHALL update position and velocity estimates using g-h filter equations and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null position or velocity pointers. | Nominal and NULL pointer tests. |
| \anchor CTL_006 CTL_006  | `si32_ctl_kalman1d_predict_q16_f` SHALL advance state and covariance by control input and process noise and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null state or covariance pointers. | Nominal and NULL pointer tests. |
| \anchor CTL_007 CTL_007  | `si32_ctl_kalman1d_update_q16_f` SHALL update state and covariance by Kalman gain and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when `measurement_noise_q16` is 0, and `SI32_ERROR_NULL_POINTER` for null pointers. | Nominal, NULL pointer, and divide-by-zero tests. |
| \anchor CTL_008 CTL_008  | `si32_ctl_holdoff_state_step_f` SHALL implement debounce hold-off logic and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null counter or output_active pointers. | Nominal and NULL pointer tests. |
| \anchor CTL_009 CTL_009  | `si32_ctl_pid_backcalc_q16_f` SHALL apply back-calculation anti-windup to the integral and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers. | Nominal and NULL pointer tests. |
| \anchor CTL_010 CTL_010  | `si32_ctl_pid_bumpless_q16_f` SHALL adjust the integral for bumpless transfer and store `manual_output_q16` in `*result_q16`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers. | Nominal and NULL pointer tests. |
| \anchor CTL_011 CTL_011  | `si32_ctl_derivative_filter_step_q16_f` SHALL compute and store a first-order filtered derivative and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers. | Nominal and NULL pointer tests. |
| \anchor CTL_012 CTL_012  | `si32_ctl_notch_step_q16_f` SHALL perform one biquad IIR notch-filter step and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers. | Nominal and NULL pointer tests. |
| \anchor CTL_013 CTL_013  | `si32_ctl_deadband_step_f` SHALL store 0 when `input` is within `[low, high]` and store `input` unchanged otherwise; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_014 CTL_014  | `si32_ctl_hysteresis_step_f` SHALL assert or deassert the output according to hysteresis thresholds and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_015 CTL_015  | `si32_ctl_setpoint_ramp_step_f` SHALL move the setpoint toward target by at most `step` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_016 CTL_016  | `si32_ctl_feedforward_sum_q16_f` SHALL compute and store `feedback_q16 + feedforward_q16` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_017 CTL_017  | `si32_ctl_residual_q16_f` SHALL compute and store `measurement_q16 - estimate_q16` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_018 CTL_018  | `si32_ctl_state_lockout_step_f` SHALL enforce minimum dwell time before allowing a state transition and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_019 CTL_019  | `si32_ctl_gain_schedule_f` SHALL interpolate gains from the breakpoint-gain table and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers and `SI32_ERROR_INVALID_ARGUMENT` for count < 2. | Nominal, NULL pointer, and invalid-argument tests. |
| \anchor CTL_020 CTL_020  | `si32_ctl_antiwindup_clamp_q16_f` SHALL apply back-calculation anti-windup clamping to the integral and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_021 CTL_021  | `si32_ctl_feedforward_add_q16_f` SHALL compute and store `feedback_out + ff_gain_q16 * setpoint / 65536` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_022 CTL_022  | `si32_ctl_deadband_q16_f` SHALL store 0 when `abs(error_q16) < deadband_q16` and store `error_q16` unchanged otherwise; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer. | Nominal and NULL pointer tests. |
| \anchor CTL_023 CTL_023  | `si32_ctl_smith_predictor_f` SHALL compute the Smith-predictor compensated error and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers and `SI32_ERROR_INVALID_ARGUMENT` when `buf_size <= delay_steps`. | Nominal, NULL pointer, and invalid-argument tests. |
| \anchor CTL_025 CTL_025  | `si32_ctl_jerk_limit_step_f` SHALL apply jerk and velocity limits to the step toward target and return the next value. | Nominal and boundary tests. |
| \anchor CTL_026 CTL_026  | `si32_ctl_accel_limit_step_f` SHALL apply acceleration and velocity limits to the step toward target and return the next value. | Nominal and boundary tests. |

### 9.20 CVT -- Conversion and Interoperability (21 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CVT_001 CVT_001  | All conversion functions SHALL produce correct results for valid inputs within representable range. | Nominal test cases. |
| \anchor CVT_002 CVT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CVT_003 CVT_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` or `SI32_ERROR_OUT_OF_RANGE` for values outside the target type range. | Error-path tests. |
| \anchor CVT_004 CVT_004  | Functions SHALL behave correctly at type boundaries (INT8_MIN→INT32_MIN, UINT16_MAX, etc.). | Boundary tests. |
| \anchor CVT_005 CVT_005  | `si32_cvt_to_u16_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for values outside [0, 65535]. | Error-path tests. |
| \anchor CVT_006 CVT_006  | `si32_cvt_to_u8_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for values outside [0, 255]. | Error-path tests. |
| \anchor CVT_007 CVT_007  | `si32_cvt_to_u16_sat_f` SHALL saturate to 0 for negative values and to UINT16_MAX for values > 65535. | Saturation boundary tests. |
| \anchor CVT_008 CVT_008  | `si32_cvt_to_u8_sat_f` SHALL saturate to 0 for negative values and to UINT8_MAX for values > 255. | Saturation boundary tests. |
| \anchor CVT_009 CVT_009  | `si32_cvt_to_u16_wrap_f` SHALL return the low 16 bits of the input; result is in [0, 65535]. | Wrapping tests. |
| \anchor CVT_010 CVT_010  | `si32_cvt_to_u8_wrap_f` SHALL return the low 8 bits of the input; result is in [0, 255]. | Wrapping tests. |
| \anchor CVT_011 CVT_011  | `si32_cvt_sign_extend24_f` SHALL correctly sign-extend the 24-bit field in bits [23:0] to a full 32-bit signed integer. | Sign-extension tests. |
| \anchor CVT_012 CVT_012  | `si32_cvt_zero_extend24_f` SHALL correctly zero-extend bits [23:0] to 32 bits, clearing bits [31:24]. | Zero-extension tests. |
| \anchor CVT_013 CVT_013  | `si32_cvt_try_from_size_f` SHALL return `SI32_ERROR_OVERFLOW` when the source value exceeds INT32_MAX. | Overflow tests. |
| \anchor CVT_014 CVT_014  | `si32_cvt_to_size_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for negative input values. | Error-path tests. |
| \anchor CVT_015 CVT_015  | `si32_cvt_to_bcd_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for values outside [0, 99]. | Error-path and boundary tests. |
| \anchor CVT_016 CVT_016  | `si32_cvt_from_bcd_f` SHALL return `SI32_ERROR_DOMAIN` when either the tens nibble (bits [7:4]) or units nibble (bits [3:0]) exceeds 9. | Error-path tests. |
| \anchor CVT_017 CVT_017  | `si32_cvt_to_sign_magnitude_f` SHALL return `SI32_ERROR_OVERFLOW` for INT32_MIN, which has no sign-magnitude representation. | Boundary tests. |
| \anchor CVT_018 CVT_018  | `si32_cvt_from_sign_magnitude_f` SHALL return `SI32_ERROR_OVERFLOW` for the negative-zero encoding (0x80000000). | Error-path tests. |
| \anchor CVT_019 CVT_019  | `si32_cvt_is_negative_f` SHALL return `SI32_TRUE` if and only if the input is strictly less than zero. | Nominal and boundary tests. |
| \anchor CVT_020 CVT_020  | `si32_cvt_from_u32_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for any input value exceeding `INT32_MAX`; SHALL store the result and return `SI32_SUCCESS` for all representable values; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer. | Overflow, nominal, boundary (0, INT32_MAX, INT32_MAX+1, UINT32_MAX), and NULL-pointer tests. |
| \anchor CVT_021 CVT_021  | `si32_cvt_from_u16_checked_f` SHALL widen any `si32_u16_t` value to `si32_t` without overflow (every u16 value is representable); SHALL store the result and return `SI32_SUCCESS` for all inputs; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer. | Nominal, boundary (0, UINT16_MAX), and NULL-pointer tests. |
| \anchor CVT_022 CVT_022  | `si32_cvt_from_u8_checked_f` SHALL widen any `si32_u8_t` value to `si32_t` without overflow (every u8 value is representable); SHALL store the result and return `SI32_SUCCESS` for all inputs; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer. | Nominal, boundary (0, UINT8_MAX), and NULL-pointer tests. |
| \anchor CVT_023 CVT_023  | `si32_cvt_to_u32_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for any negative input; SHALL store the cast result and return `SI32_SUCCESS` for non-negative inputs; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer. | Overflow (negative, INT32_MIN), nominal (0, INT32_MAX), and NULL-pointer tests. |
| \anchor CVT_029 CVT_029  | `si32_cvt_to_gray_f` SHALL convert a two's-complement binary integer to its Gray code representation via XOR-shift. | Known-answer and roundtrip tests. |
| \anchor CVT_031 CVT_031  | `si32_cvt_from_gray_f` SHALL convert a Gray code value back to binary, forming a lossless roundtrip with `si32_cvt_to_gray_f`. | Roundtrip tests. |

### 9.21 CRY -- Cryptography (51 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor CRY_001 CRY_001  | All cryptographic functions SHALL produce correct results matching reference test vectors. | Nominal test cases with known-answer tests. |
| \anchor CRY_002 CRY_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor CRY_003 CRY_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid key sizes, block sizes, or state parameters. | Error-path tests. |
| \anchor CRY_004 CRY_004  | Functions SHALL behave correctly for zero-length inputs, maximum block counts, and all-zero/all-one keys. | Boundary tests. |
| \anchor CRY_005 CRY_005  | `si32_cry_xtea_round_f` SHALL produce the correct XTEA round output for given v0, v1, k0, k1, and sum. | Known-answer tests. |
| \anchor CRY_006 CRY_006  | `si32_cry_speck32_round_f` SHALL produce the correct SPECK-32 round output. | Known-answer tests. |
| \anchor CRY_007 CRY_007  | `si32_cry_simon32_round_f` SHALL produce the correct SIMON-32 round output. | Known-answer tests. |
| \anchor CRY_008 CRY_008  | `si32_cry_present_sbox_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for nibble values outside [0, 15]. | Error-path tests. |
| \anchor CRY_009 CRY_009  | `si32_cry_feistel_balanced_f` SHALL compute the balanced Feistel transform (new_left = right, new_right = left XOR f(right, key)). | Known-answer tests. |
| \anchor CRY_010 CRY_010  | `si32_cry_sha256_round_f` SHALL update state words d and h according to the SHA-256 round equations. | Known-answer tests. |
| \anchor CRY_011 CRY_011  | `si32_cry_siphash_finalize_f` SHALL produce the correct finalized SipHash tag. | Known-answer tests. |
| \anchor CRY_012 CRY_012  | `si32_cry_montgomery_reduce_f` SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when m == 0. | Error-path tests. |
| \anchor CRY_013 CRY_013  | `si32_cry_montgomery_mul_step_f` SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when m == 0. | Error-path tests. |
| \anchor CRY_014 CRY_014  | `si32_cry_barrett_reduce_f` SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when m == 0. | Error-path tests. |
| \anchor CRY_015 CRY_015  | `si32_cry_dh_small_subgroup_check_f` SHALL set *safe to `SI32_TRUE` only when x^order == 1 (mod mod). | Known-answer tests. |
| \anchor CRY_016 CRY_016  | `si32_cry_aes_sbox_bitslice_f` SHALL produce the AES SubBytes output for any 8-bit input. | Known-answer tests. |
| \anchor CRY_017 CRY_017  | `si32_cry_modinv_f` SHALL return `SI32_ERROR_NOT_INVERTIBLE` when gcd(a, m) != 1. | Error-path tests. |
| \anchor CRY_018 CRY_018  | `si32_cry_xtea_round_decrypt_f` SHALL be the inverse of `si32_cry_xtea_round_f` for all valid inputs. | Roundtrip tests. |
| \anchor CRY_019 CRY_019  | `si32_cry_speck32_round_inv_f` SHALL be the inverse of `si32_cry_speck32_round_f` for all valid inputs. | Roundtrip tests. |
| \anchor CRY_020 CRY_020  | `si32_cry_simon32_round_inv_f` SHALL be the inverse of `si32_cry_simon32_round_f` for all valid inputs. | Roundtrip tests. |
| \anchor CRY_021 CRY_021  | `si32_cry_present_sbox_inv_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for nibble values outside [0, 15]. | Error-path tests. |
| \anchor CRY_022 CRY_022  | `si32_cry_ascon_round_f` SHALL apply the Ascon permutation round to all five state words correctly. | Known-answer tests. |
| \anchor CRY_023 CRY_023  | `si32_cry_gift_sbox_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for nibble values outside [0, 15]. | Error-path tests. |
| \anchor CRY_024 CRY_024  | `si32_cry_ghash_mul_step_f` SHALL compute the GF(2^32) carry-less multiplication step. | Known-answer tests. |
| \anchor CRY_025 CRY_025  | `si32_cry_rsa_import_be_f` SHALL return `SI32_ERROR_INVALID_ARGUMENT` when byte_count == 0 or limb_count == 0. | Error-path tests. |
| \anchor CRY_026 CRY_026  | `si32_cry_rsa_export_be_f` SHALL return `SI32_ERROR_INVALID_ARGUMENT` when limb_count == 0 or byte_count == 0. | Error-path tests. |
| \anchor CRY_027 CRY_027  | `si32_cry_rsa_modexp_public_f` SHALL compute base^exponent mod modulus using square-and-multiply over limb arrays. | Known-answer tests. |
| \anchor CRY_028 CRY_028  | `si32_cry_rsa_modexp_private_ct_f` SHALL execute with a constant-time branch pattern independent of private key bits. | Constant-time and known-answer tests. |
| \anchor CRY_029 CRY_029  | `si32_cry_crypto_mgf1_counter_mix_f` SHALL return seed_word XOR counter. | Known-answer tests. |
| \anchor CRY_030 CRY_030  | `si32_cry_hchacha20_core_f` SHALL apply exactly 20 ChaCha20 quarter-rounds to the 16-word input and return 8 output words. | Known-answer tests. |
| \anchor CRY_031 CRY_031  | `si32_cry_blake2s_g_f` SHALL apply the BLAKE2s G mixing function, updating all four output words correctly. | Known-answer tests. |
| \anchor CRY_032 CRY_032  | `si32_cry_sha256_schedule_step_f` SHALL compute the SHA-256 message schedule word W[t] = sigma1(W[t-2]) + W[t-7] + sigma0(W[t-15]) + W[t-16]. | Known-answer tests. |
| \anchor CRY_033 CRY_033  | `si32_cry_poly1305_block_step_f` SHALL accumulate acc + block, multiply by r, and add s with wrapping arithmetic. | Known-answer tests. |
| \anchor CRY_034 CRY_034  | `si32_cry_aes_mixcolumns_word_f` SHALL apply the AES MixColumns GF(2^8) transform to a packed 32-bit column. | Known-answer tests. |
| \anchor CRY_035 CRY_035  | `si32_cry_aes_inv_mixcolumns_word_f` SHALL be the inverse of `si32_cry_aes_mixcolumns_word_f`. | Roundtrip tests. |
| \anchor CRY_036 CRY_036  | `si32_cry_gcm_inc32_f` SHALL increment the low 32 bits of the counter with wrapping overflow at 2^32. | Boundary and wrapping tests. |
| \anchor CRY_042 CRY_042  | `si32_cry_sha256_sigma1_f` SHALL compute ROTR(x,17) XOR ROTR(x,19) XOR SHR(x,10). | Known-answer tests. |
| \anchor CRY_043 CRY_043  | `si32_cry_sha256_Sigma0_f` SHALL compute ROTR(x,2) XOR ROTR(x,13) XOR ROTR(x,22). | Known-answer tests. |
| \anchor CRY_046 CRY_046  | `si32_cry_hmac_ipad_f` SHALL return key_word XOR 0x36363636. | Known-answer tests. |
| \anchor CRY_047 CRY_047  | `si32_cry_poly1305_clamp_f` SHALL return r AND 0x0FFFFFFF. | Known-answer tests. |
| \anchor CRY_048 CRY_048  | `si32_cry_hkdf_mix_f` SHALL return prk XOR info XOR counter. | Known-answer tests. |
| \anchor CRY_050 CRY_050  | `si32_cry_des_pbox_f` SHALL permute bits according to the standard DES P-box substitution table. | Known-answer tests. |
| \anchor CRY_053 CRY_053  | `si32_cry_sha256_ch_f` SHALL compute (e AND f) XOR ((NOT e) AND g). | Known-answer tests. |
| \anchor CRY_057 CRY_057  | `si32_cry_constant_time_memzero_f` SHALL set all bytes in arr[0..len-1] to 0x00. | Zeroization tests. |
| \anchor CRY_058 CRY_058  | `si32_cry_trivium_step_f` SHALL return s1 XOR s2 XOR s3 per the Trivium LFSR specification. | Known-answer tests. |
| \anchor CRY_059 CRY_059  | `si32_cry_sha1_f_f` SHALL select the Ch, Parity, or Maj Boolean function based on the round index per the SHA-1 specification. | Known-answer tests. |
| \anchor CRY_060 CRY_060  | `si32_cry_sha256_sigma0_f` SHALL compute ROTR(x,7) XOR ROTR(x,18) XOR SHR(x,3). | Known-answer tests. |
| \anchor CRY_061 CRY_061  | `si32_cry_sha256_Sigma1_f` SHALL compute ROTR(x,6) XOR ROTR(x,11) XOR ROTR(x,25). | Known-answer tests. |
| \anchor CRY_062 CRY_062  | `si32_cry_keccak_theta_d_f` SHALL compute c_xm1 XOR ROL(c_xp1, 1) per the Keccak specification. | Known-answer tests. |
| \anchor CRY_063 CRY_063  | `si32_cry_hmac_opad_f` SHALL return key_word XOR 0x5C5C5C5C. | Known-answer tests. |
| \anchor CRY_064 CRY_064  | `si32_cry_sha256_maj_f` SHALL compute (a AND b) XOR (a AND c) XOR (b AND c). | Known-answer tests. |

### 9.22 DEC -- Decimal Arithmetic (20 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor DEC_001 DEC_001  | All decimal arithmetic functions SHALL produce correct BCD/decimal results for valid inputs. | Nominal test cases. |
| \anchor DEC_002 DEC_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor DEC_003 DEC_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for results exceeding representable decimal range, `SI32_ERROR_INVALID_FORMAT` for non-BCD inputs, `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors, and `SI32_ERROR_DOMAIN` for invalid decimal operations. | Error-path tests. |
| \anchor DEC_004 DEC_004  | Functions SHALL behave correctly at zero, maximum BCD value (99999999), and digit boundaries. | Boundary tests. |
| \anchor DEC_005 DEC_005  | `si32_dec_sub_f` SHALL compute the decimal difference, aligning scales and detecting mantissa overflow. | Nominal and overflow tests. |
| \anchor DEC_006 DEC_006  | `si32_dec_mul_f` SHALL compute the decimal product with result scale equal to the sum of operand scales, detecting overflow. | Nominal and overflow tests. |
| \anchor DEC_007 DEC_007  | `si32_dec_div_f` SHALL compute the truncated decimal quotient at the requested scale, returning `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors and `SI32_ERROR_DOMAIN` for negative target_scale. | Nominal and error-path tests. |
| \anchor DEC_008 DEC_008  | `si32_dec_round_bankers_f` SHALL round to the nearest even digit (banker's rounding) and return `SI32_ERROR_DOMAIN` for invalid scale arguments. | Rounding mode tests. |
| \anchor DEC_009 DEC_009  | `si32_dec_from_str_f` SHALL parse valid null-terminated decimal strings and return `SI32_ERROR_INVALID_FORMAT` for malformed input. | Parse tests. |
| \anchor DEC_010 DEC_010  | `si32_dec_to_str_f` SHALL format a decimal value into a caller-supplied buffer and return `SI32_ERROR_OVERFLOW` if the buffer is too small. | Format and buffer tests. |
| \anchor DEC_011 DEC_011  | `si32_dec_round_floor_f` SHALL round toward negative infinity and return `SI32_ERROR_DOMAIN` for invalid scale arguments. | Rounding mode tests. |
| \anchor DEC_012 DEC_012  | `si32_dec_round_ceil_f` SHALL round toward positive infinity and return `SI32_ERROR_DOMAIN` for invalid scale arguments. | Rounding mode tests. |
| \anchor DEC_013 DEC_013  | `si32_dec_round_half_up_f` SHALL round half-values toward positive infinity and return `SI32_ERROR_DOMAIN` for invalid scale arguments. | Rounding mode tests. |
| \anchor DEC_014 DEC_014  | `si32_dec_round_half_away_f` SHALL round half-values away from zero and return `SI32_ERROR_DOMAIN` for invalid scale arguments. | Rounding mode tests. |
| \anchor DEC_015 DEC_015  | `si32_dec_mul_pow10_f` SHALL scale a decimal by the requested power of ten, detecting mantissa overflow. | Nominal and overflow tests. |
| \anchor DEC_016 DEC_016  | `si32_dec_tax_bps_f` SHALL compute the tax amount from a basis-point rate, detecting overflow. | Nominal and overflow tests. |
| \anchor DEC_017 DEC_017  | `si32_dec_interest_simple_f` SHALL compute simple interest from a principal and basis-point rate, detecting overflow. | Nominal and overflow tests. |
| \anchor DEC_018 DEC_018  | `si32_dec_compare_f` SHALL return SI32_LESS, SI32_EQUAL, or SI32_GREATER after aligning operand scales, detecting scale-alignment overflow. | Comparison tests. |
| \anchor DEC_019 DEC_019  | `si32_dec_abs_f` SHALL return the absolute value, returning `SI32_ERROR_OVERFLOW` for INT32_MIN mantissa. | Nominal and overflow tests. |
| \anchor DEC_020 DEC_020  | `si32_dec_neg_f` SHALL return the negated value, returning `SI32_ERROR_OVERFLOW` for INT32_MIN mantissa. | Nominal and overflow tests. |

### 9.23 DIAG -- OBD/UDS Diagnostics and DTC Lifecycle (12 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor DIAG_001 DIAG_001  | All diagnostic functions SHALL produce correct DTC status and lifecycle results for valid inputs. | Nominal test cases. |
| \anchor DIAG_002 DIAG_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor DIAG_003 DIAG_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid DTC values or unsupported DTC state transitions. | Error-path tests. |
| \anchor DIAG_004 DIAG_004  | Functions SHALL behave correctly at zero fault count, maximum debounce counter, and state wraparound. | Boundary tests. |
| \anchor DIAG_005 DIAG_005  | `si32_diag_readiness_all_f` SHALL return SI32_TRUE only when all bits set in required_mask are also set in the readiness bitmask. | Nominal and boundary tests. |
| \anchor DIAG_006 DIAG_006  | `si32_diag_health_score_step_f` SHALL update the health score with increment/decrement clamped to [lo, hi]. | Nominal and saturation tests. |
| \anchor DIAG_007 DIAG_007  | `si32_diag_event_debounce_step_f` SHALL update the debounce counter and output state based on the configured threshold. | Nominal and threshold tests. |
| \anchor DIAG_008 DIAG_008  | `si32_diag_dtc_aging_step_f` SHALL increment or reset the aging counter and signal healing when the threshold is reached. | Nominal and threshold tests. |
| \anchor DIAG_009 DIAG_009  | `si32_diag_obd_pid_scale_q16_f` SHALL apply the linear Q16 gain and offset to a raw ADC count. | Nominal tests. |
| \anchor DIAG_010 DIAG_010  | `si32_diag_snapshot_hash_step_f` SHALL mix a field value into the running hash accumulator deterministically. | Nominal and determinism tests. |
| \anchor DIAG_015 DIAG_015  | `si32_diag_freeze_frame_priority_f` SHALL select the DTC candidate with the higher-priority status, evaluated in the order: testFailed > pendingDTC > confirmedDTC; index 0 is returned on a tie. | Priority ordering tests. |
| \anchor DIAG_016 DIAG_016  | `si32_diag_nrc_f` SHALL map libsi32 error codes to ISO 14229-1 NRC bytes. | Error-mapping tests. |

### 9.24 DU -- Dimensional Unit Safety (9 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor DU_001 DU_001  | All dimensional-unit functions SHALL produce correct results preserving unit consistency. | Nominal test cases. |
| \anchor DU_002 DU_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor DU_003 DU_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for results exceeding range, `SI32_ERROR_INVALID_ARGUMENT` for incompatible unit specifications, `SI32_ERROR_INVALID_FORMAT` for malformed unit encodings, and `SI32_ERROR_OUT_OF_RANGE` for magnitudes outside valid bounds. | Error-path tests. |
| \anchor DU_004 DU_004  | Functions SHALL behave correctly for zero-magnitude values and maximum representable units. | Boundary tests. |
| \anchor DU_005 DU_005  | `si32_du_plausible_f` SHALL return SI32_TRUE when value is within [plausible_min, plausible_max] and SI32_FALSE otherwise. | Nominal and boundary tests. |
| \anchor DU_006 DU_006  | `si32_du_arinc429_bnr_encode_f` SHALL encode a physical integer value to a BNR field and return SI32_ERROR_OVERFLOW when the scaled value exceeds the field_bits-wide signed range. | Nominal, overflow, and boundary tests. |
| \anchor DU_007 DU_007  | `si32_du_arinc429_bnr_decode_f` SHALL decode a BNR field integer back to a physical value. | Nominal and boundary tests. |
| \anchor DU_008 DU_008  | `si32_du_bcd_encode_f` SHALL pack a non-negative integer into BCD and return SI32_ERROR_OUT_OF_RANGE for values outside [0, 99999999]. | Nominal, boundary, and error-path tests. |
| \anchor DU_009 DU_009  | `si32_du_bcd_decode_f` SHALL unpack a BCD word into an integer and return SI32_ERROR_INVALID_FORMAT for invalid BCD nibbles. | Nominal, boundary, and error-path tests. |

### 9.25 DIV -- Division (17 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor DIV_001 DIV_001  | All division functions SHALL produce correct quotient and remainder for valid inputs. | Nominal test cases. |
| \anchor DIV_002 DIV_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor DIV_003 DIV_003  | Functions SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors and `SI32_ERROR_OVERFLOW` for INT32_MIN/-1. | Error-path tests. |
| \anchor DIV_004 DIV_004  | Functions SHALL behave correctly for INT32_MIN, INT32_MAX, ±1 divisors, exact division, and truncation direction. | Boundary tests. |
| \anchor DIV_005 DIV_005  | `si32_div_rem_euclid_f` SHALL return the non-negative Euclidean remainder. | Nominal and boundary tests. |
| \anchor DIV_006 DIV_006  | `si32_div_divmod_f` SHALL return both truncated quotient and remainder in one call. | Nominal and boundary tests. |
| \anchor DIV_007 DIV_007  | `si32_div_muldiv_f` SHALL compute (a*b)/c via 64-bit intermediate without intermediate overflow. | Nominal, overflow, and boundary tests. |
| \anchor DIV_008 DIV_008  | `si32_div_mod_floor_f` SHALL return the floor-mode remainder with the sign of the divisor. | Nominal and boundary tests. |
| \anchor DIV_009 DIV_009  | `si32_div_divmod_euclid_f` SHALL return both Euclidean quotient and non-negative remainder in one call. | Nominal and boundary tests. |
| \anchor DIV_010 DIV_010  | `si32_div_div_exact_f` SHALL return SI32_ERROR_INVALID_ARGUMENT when a is not exactly divisible by b. | Nominal, exact, and error-path tests. |
| \anchor DIV_011 DIV_011  | `si32_div_round_div_pow2_f` SHALL return floor(a/2^shift + 0.5) and SI32_ERROR_INVALID_ARGUMENT for shift outside [0,31]. | Nominal, rounding, and boundary tests. |
| \anchor DIV_012 DIV_012  | `si32_div_div_trunc_away_f` SHALL return the quotient rounded away from zero. | Nominal and boundary tests. |
| \anchor DIV_013 DIV_013  | `si32_div_mul_high_f` SHALL return the high 32 bits of the 64-bit signed product. | Nominal and boundary tests. |
| \anchor DIV_014 DIV_014  | `si32_div_ceil_div_pow2_f` SHALL return ceil(a/2^n) and SI32_ERROR_DOMAIN for a<0 or shift outside [0,30]. | Nominal, domain, and boundary tests. |
| \anchor DIV_015 DIV_015  | `si32_div_truncate_to_multiple_f` SHALL return the largest multiple of d with magnitude not exceeding abs(a). | Nominal and boundary tests. |
| \anchor DIV_016 DIV_016  | `si32_div_round_up_to_multiple_f` SHALL return the smallest multiple of d >= a and SI32_ERROR_DOMAIN for a<0 or d<=0. | Nominal, domain, overflow, and boundary tests. |
| \anchor DIV_017 DIV_017  | `si32_div_mod_inverse_f` SHALL return the modular inverse via extended Euclidean algorithm and SI32_ERROR_DOMAIN when gcd(a,m)!=1. | Nominal, inverse-existence, and error-path tests. |

### 9.26 E2E -- AUTOSAR End-to-End Protection (15 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| E2E_001 | All E2E functions SHALL produce correct CRC, counter, and alive-signal results for valid inputs. | Nominal test cases. |
| E2E_002 | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| E2E_003 | Functions SHALL return `SI32_ERROR_DOMAIN` for CRC mismatches and sequence counter violations. | Error-path tests. |
| E2E_004 | Functions SHALL behave correctly at counter rollover, maximum data length, and initial state. | Boundary tests. |
| E2E_005 | `si32_e2e_p4_header_unpack_f` SHALL extract length, counter, and DataID fields from a packed Profile 4 header word. | Nominal and boundary tests. |
| E2E_006 | `si32_e2e_p5_header_pack_f` SHALL pack a 4-bit counter and 4-bit CRC into a Profile 5 header byte. | Nominal and boundary tests. |
| E2E_007 | `si32_e2e_p5_header_unpack_f` SHALL extract 4-bit counter and 4-bit CRC from a Profile 5 header byte. | Nominal and boundary tests. |
| E2E_008 | `si32_e2e_state_step_f` SHALL advance the E2E supervisor state machine and update the error counter according to AUTOSAR PRS-E2EProtocol. | Nominal, state-transition, and error-path tests. |
| E2E_009 | `si32_e2e_check_f` SHALL return SI32_TRUE only when all three sub-checks (CRC, counter, length) are SI32_TRUE. | Nominal and all-combinations tests. |
| E2E_010 | `si32_e2e_max_delta_ok_f` SHALL return SI32_TRUE when delta <= max_delta and SI32_FALSE when delta > max_delta. | Nominal and boundary tests. |
| E2E_011 | `si32_e2e_state_reset_f` SHALL write SI32_E2E_STATE_INIT to the output parameter. | Nominal test. |
| E2E_013 | `si32_e2e_crc8_autosar_step_f` SHALL advance the AUTOSAR CRC-8 (0x1D polynomial) accumulator by one byte. | Nominal and vector tests. |
| E2E_016 | `si32_e2e_crc8_init_f` SHALL compute the CRC-8 seed from the two DataID bytes. | Nominal and vector tests. |
| E2E_018 | `si32_e2e_crc8_byte_step_f` SHALL advance the standard CRC-8/SAE-J1850 accumulator by one byte. | Nominal and vector tests. |
| E2E_019 | `si32_e2e_p2_crc16_step_f` SHALL advance the CRC-16/CCITT-FALSE accumulator by one byte. | Nominal and vector tests. |

### 9.27 DSP -- Embedded Computing (59 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor DSP_001 DSP_001  | All embedded computing functions SHALL produce correct results for valid signal and filter inputs. | Nominal test cases. |
| \anchor DSP_002 DSP_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor DSP_003 DSP_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for saturated or overflowing results, `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors, `SI32_ERROR_DOMAIN` for invalid filter states, and `SI32_ERROR_OUT_OF_RANGE` for invalid embedded-computation parameters. | Error-path tests. |
| \anchor DSP_004 DSP_004  | Functions SHALL behave correctly at zero input, full-scale input, and filter state boundaries. | Boundary tests. |
| \anchor DSP_005 DSP_005  | `si32_dsp_from_q31_to_q16_f` SHALL convert a Q1.31 value to Q16 format. | Unit test. |
| \anchor DSP_006 DSP_006  | `si32_dsp_fixed_add_q16_f` SHALL compute the Q16 sum of two values with overflow detection. | Unit test. |
| \anchor DSP_007 DSP_007  | `si32_dsp_fixed_sub_q16_f` SHALL compute the Q16 difference with overflow detection. | Unit test. |
| \anchor DSP_008 DSP_008  | `si32_dsp_fixed_abs_q16_f` SHALL compute the absolute value in Q16 format with overflow detection. | Unit test. |
| \anchor DSP_009 DSP_009  | `si32_dsp_fixed_from_frac_q16_f` SHALL compute the Q16 representation of the fraction num/den. | Unit test. |
| \anchor DSP_010 DSP_010  | `si32_dsp_fixed_mul_q8_f` SHALL multiply two Q23.8 values with overflow detection. | Unit test. |
| \anchor DSP_011 DSP_011  | `si32_dsp_fixed_div_q8_f` SHALL divide two Q23.8 values with division-by-zero and overflow detection. | Unit test. |
| \anchor DSP_012 DSP_012  | `si32_dsp_iir_step_q16_f` SHALL compute one step of a first-order IIR filter in Q16. | Unit test. |
| \anchor DSP_013 DSP_013  | `si32_dsp_binary_to_onehot_f` SHALL set exactly the bit at position pos (0..31). | Unit test. |
| \anchor DSP_014 DSP_014  | `si32_dsp_is_onehot_f` SHALL return `SI32_TRUE` if and only if exactly one bit is set in mask. | Unit test. |
| \anchor DSP_015 DSP_015  | `si32_dsp_pwm_duty_f` SHALL compute the PWM compare value from period and duty cycle percentage. | Unit test. |
| \anchor DSP_016 DSP_016  | `si32_dsp_timer_prescaler_f` SHALL compute the timer prescaler from input clock and target frequency. | Unit test. |
| \anchor DSP_017 DSP_017  | `si32_dsp_moving_avg_step_f` SHALL compute one step of a simple moving average over n samples. | Unit test. |
| \anchor DSP_019 DSP_019  | `si32_dsp_fixed_from_int_q16_f` SHALL scale an integer value to Q16 fixed-point representation. | Unit test. |
| \anchor DSP_021 DSP_021  | `si32_dsp_crc8_step_f` SHALL accumulate one byte into the running CRC-8 state. | Unit test. |
| \anchor DSP_022 DSP_022  | `si32_dsp_pack_16x2_f` SHALL pack two 16-bit half-words into a single 32-bit word. | Unit test. |
| \anchor DSP_023 DSP_023  | `si32_dsp_unpack_16_lo_f` SHALL extract the lower 16-bit half-word from a packed 32-bit value. | Unit test. |
| \anchor DSP_025 DSP_025  | `si32_dsp_sat_add_16x2_f` SHALL perform saturating addition on two packed 16x2 words lane-wise. | Unit test. |
| \anchor DSP_031 DSP_031  | `si32_dsp_fixed_frac_q16_f` SHALL return the fractional part of a Q16 fixed-point value. | Unit test. |
| \anchor DSP_035 DSP_035  | `si32_dsp_add_16x2_f` SHALL add two packed 16x2 words lane-wise (wrapping). | Unit test. |
| \anchor DSP_036 DSP_036  | `si32_dsp_sub_16x2_f` SHALL subtract two packed 16x2 words lane-wise (wrapping). | Unit test. |
| \anchor DSP_037 DSP_037  | `si32_dsp_sat_add_8x4_f` SHALL perform saturating addition on two packed 8x4 bytes lane-wise. | Unit test. |
| \anchor DSP_038 DSP_038  | `si32_dsp_sat_sub_8x4_f` SHALL perform saturating subtraction on two packed 8x4 bytes lane-wise. | Unit test. |
| \anchor DSP_039 DSP_039  | `si32_dsp_min_8x4_f` SHALL return the lane-wise minimum of two packed 8x4 bytes. | Unit test. |
| \anchor DSP_040 DSP_040  | `si32_dsp_dead_zone_f` SHALL suppress values within a symmetric dead zone around zero. | Unit test. |
| \anchor DSP_042 DSP_042  | `si32_dsp_debounce_shift_f` SHALL shift the debounce register by one bit and return the current state. | Unit test. |
| \anchor DSP_043 DSP_043  | `si32_dsp_binary_to_thermometer_f` SHALL convert a binary count n to a thermometer code with the lowest n bits set. | Unit test. |
| \anchor DSP_044 DSP_044  | `si32_dsp_onehot_to_binary_f` SHALL convert a one-hot encoded value to its binary bit-position index. | Unit test. |
| \anchor DSP_045 DSP_045  | `si32_dsp_abs_8x4_f` SHALL compute the lane-wise absolute value of four signed bytes in a packed 8x4 word. | Unit test. |
| \anchor DSP_046 DSP_046  | `si32_dsp_hadd_16x2_f` SHALL compute the horizontal sum of two sign-extended 16-bit half-words. | Unit test. |
| \anchor DSP_048 DSP_048  | `si32_dsp_fixed_to_int_q16_f` SHALL truncate a Q16 fixed-point value to an integer (floor toward negative infinity). | Unit test. |
| \anchor DSP_049 DSP_049  | `si32_dsp_fixed_round_q16_f` SHALL round a Q16 fixed-point value to the nearest integer. | Unit test. |
| \anchor DSP_050 DSP_050  | `si32_dsp_crc16_step_f` SHALL accumulate one byte into the running CRC-16/CCITT-FALSE state. | Unit test. |
| \anchor DSP_051 DSP_051  | `si32_dsp_fletcher16_step_f` SHALL accumulate one byte into the running Fletcher-16 checksum state. | Unit test. |
| \anchor DSP_052 DSP_052  | `si32_dsp_unpack_16_hi_f` SHALL extract the upper 16-bit half-word from a packed 32-bit value. | Unit test. |
| \anchor DSP_053 DSP_053  | `si32_dsp_pack_8x4_f` SHALL pack four byte values into a single 32-bit word. | Unit test. |
| \anchor DSP_054 DSP_054  | `si32_dsp_sat_sub_16x2_f` SHALL perform saturating subtraction on two packed 16x2 words lane-wise. | Unit test. |
| \anchor DSP_055 DSP_055  | `si32_dsp_clz_to_shift_f` SHALL return the left-shift count needed to left-justify the most-significant set bit. | Unit test. |
| \anchor DSP_056 DSP_056  | `si32_dsp_fixed_floor_q16_f` SHALL return the largest integer not exceeding a Q16 fixed-point value. | Unit test. |
| \anchor DSP_057 DSP_057  | `si32_dsp_fixed_ceil_q16_f` SHALL return the smallest integer not less than a Q16 fixed-point value. | Unit test. |
| \anchor DSP_058 DSP_058  | `si32_dsp_fixed_from_int_q8_f` SHALL scale an integer value to Q23.8 fixed-point representation. | Unit test. |
| \anchor DSP_059 DSP_059  | `si32_dsp_fixed_to_int_q8_f` SHALL truncate a Q23.8 fixed-point value to an integer by discarding 8 fractional bits. | Unit test. |
| \anchor DSP_060 DSP_060  | `si32_dsp_add_8x4_f` SHALL add two packed 8x4 bytes lane-wise (wrapping). | Unit test. |
| \anchor DSP_061 DSP_061  | `si32_dsp_sub_8x4_f` SHALL subtract two packed 8x4 bytes lane-wise (wrapping). | Unit test. |
| \anchor DSP_062 DSP_062  | `si32_dsp_avg_8x4_f` SHALL compute the lane-wise unsigned average of two packed 8x4 bytes. | Unit test. |
| \anchor DSP_063 DSP_063  | `si32_dsp_max_8x4_f` SHALL return the lane-wise maximum of two packed 8x4 bytes. | Unit test. |
| \anchor DSP_064 DSP_064  | `si32_dsp_rate_limit_f` SHALL limit the change per step between consecutive values to a maximum rate. | Unit test. |
| \anchor DSP_065 DSP_065  | `si32_dsp_priority_encode_f` SHALL return the bit position of the highest set bit, or -1 if mask is zero. | Unit test. |
| \anchor DSP_066 DSP_066  | `si32_dsp_thermometer_to_binary_f` SHALL count the number of contiguous low bits set in a thermometer code. | Unit test. |
| \anchor DSP_067 DSP_067  | `si32_dsp_mul_16x2_f` SHALL multiply two packed 16x2 half-words lane-wise. | Unit test. |
| \anchor DSP_068 DSP_068  | `si32_dsp_abs_16x2_f` SHALL compute the lane-wise absolute value of two sign-extended 16-bit half-words. | Unit test. |
| \anchor DSP_069 DSP_069  | `si32_dsp_hadd_8x4_f` SHALL compute the sum of all four unsigned byte lanes of a packed 8x4 word. | Unit test. |
| \anchor DSP_070 DSP_070  | `si32_dsp_sad_8x4_f` SHALL compute the sum of absolute differences across all four byte lanes of two packed 8x4 words. | Unit test. |
| \anchor DSP_071 DSP_071  | `si32_dsp_signed_saturate_16_f` SHALL clamp a 32-bit value to the signed 16-bit range [-32768, 32767]. | Unit test. |
| \anchor DSP_072 DSP_072  | `si32_dsp_signed_saturate_8_f` SHALL clamp a 32-bit value to the signed 8-bit range [-128, 127]. | Unit test. |

### 9.28 END -- Endianness and Byte-Order Conversion (13 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor END_001 END_001  | All endianness functions SHALL correctly swap byte order between big-endian and little-endian representations. | Nominal test cases. |
| \anchor END_002 END_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor END_003 END_003  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any required pointer is NULL; fixed-width encoding functions have no width parameter. | Error-path tests. |
| \anchor END_004 END_004  | Functions SHALL behave correctly for 0x00000000, 0xFFFFFFFF, and single-byte-significant values. | Boundary tests. |
| \anchor END_005 END_005  | `si32_end_le_to_u16_f` SHALL decode a 2-byte little-endian buffer to a 16-bit unsigned value. | Unit test. |
| \anchor END_006 END_006  | `si32_end_be_to_u16_f` SHALL decode a 2-byte big-endian buffer to a 16-bit unsigned value. | Unit test. |
| \anchor END_007 END_007  | `si32_end_u32_to_le_f` SHALL encode a 32-bit value into a 4-byte little-endian buffer. | Unit test. |
| \anchor END_008 END_008  | `si32_end_u32_to_be_f` SHALL encode a 32-bit value into a 4-byte big-endian buffer. | Unit test. |
| \anchor END_009 END_009  | `si32_end_le_to_u32_f` SHALL decode a 4-byte little-endian buffer to a 32-bit unsigned value. | Unit test. |
| \anchor END_010 END_010  | `si32_end_be_to_u32_f` SHALL decode a 4-byte big-endian buffer to a 32-bit unsigned value. | Unit test. |
| \anchor END_011 END_011  | `si32_end_ntoh32_f` SHALL convert a 32-bit value from network byte order (big-endian) to host byte order. | Unit test. |
| \anchor END_012 END_012  | `si32_end_hton32_f` SHALL convert a 32-bit value from host byte order to network byte order (big-endian). | Unit test. |
| \anchor END_016 END_016  | `si32_end_host_is_le_f` SHALL return `SI32_TRUE` if the host byte order is little-endian, `SI32_FALSE` otherwise. | Unit test. |

### 9.29 COD -- Error Detection and Coding (24 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor COD_001 COD_001  | All error-coding functions SHALL produce correct CRC, checksum, and Hamming code results for valid inputs. | Nominal test cases with known-answer tests. |
| \anchor COD_002 COD_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor COD_003 COD_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid polynomial parameters, `SI32_ERROR_DOMAIN` for malformed codewords, and `SI32_ERROR_OUT_OF_RANGE` for uncorrectable errors. | Error-path tests. |
| \anchor COD_004 COD_004  | Functions SHALL behave correctly for zero-length data, all-zero data, and maximum-length inputs. | Boundary tests. |
| \anchor COD_005 COD_005  | `si32_cod_rs_gf256_mul_f` SHALL multiply two elements in GF(2^8) using the standard CRC-8/RS irreducible polynomial. | Unit test. |
| \anchor COD_006 COD_006  | `si32_cod_rs_poly_eval_f` SHALL evaluate a polynomial over GF(2^8) at a given point using Horner's method. | Unit test. |
| \anchor COD_007 COD_007  | `si32_cod_crc16_combine_f` SHALL combine two CRC-16 values representing consecutive data segments. | Unit test. |
| \anchor COD_008 COD_008  | `si32_cod_crc32_residue_ok_f` SHALL return `SI32_TRUE` if the CRC-32 residue equals the expected magic residue constant. | Unit test. |
| \anchor COD_009 COD_009  | `si32_cod_interleave_block_index_f` SHALL compute the interleaved matrix index for a row-major linear index. | Unit test. |
| \anchor COD_010 COD_010  | `si32_cod_deinterleave_block_index_f` SHALL compute the de-interleaved linear index from an interleaved matrix index. | Unit test. |
| \anchor COD_011 COD_011  | `si32_cod_golay24_syndrome_f` SHALL compute the 12-bit Golay syndrome for a 24-bit codeword. | Unit test. |
| \anchor COD_012 COD_012  | `si32_cod_golay24_parity_f` SHALL compute the 12-bit Golay parity field from 12 data bits. | Unit test. |
| \anchor COD_013 COD_013  | `si32_cod_inverted_copy_check_f` SHALL verify that a value equals the bitwise complement of its redundant copy. | Unit test. |
| \anchor COD_014 COD_014  | `si32_cod_longitudinal_parity_f` SHALL compute the longitudinal XOR parity of an array of 32-bit words. | Unit test. |
| \anchor COD_015 COD_015  | `si32_cod_crc32_finalize_f` SHALL finalize a CRC-32 computation by inverting the accumulated state. | Unit test. |
| \anchor COD_017 COD_017  | `si32_cod_crc32c_finalize_f` SHALL finalize a CRC-32C computation by inverting the accumulated state. | Unit test. |
| \anchor COD_019 COD_019  | `si32_cod_crc16_finalize_f` SHALL finalize a CRC-16 computation. | Unit test. |
| \anchor COD_024 COD_024  | `si32_cod_adler32_step_f` SHALL accumulate one byte into the running Adler-32 checksum state. | Unit test. |
| \anchor COD_025 COD_025  | `si32_cod_fletcher32_step_f` SHALL accumulate one half-word into the running Fletcher-32 state. | Unit test. |
| \anchor COD_026 COD_026  | `si32_cod_crc16_step_f` SHALL accumulate one byte into the running CRC-16/CCITT state. | Unit test. |
| \anchor COD_027 COD_027  | `si32_cod_fletcher32_finalize_f` SHALL finalize a Fletcher-32 computation. | Unit test. |
| \anchor COD_028 COD_028  | `si32_cod_adler32_finalize_f` SHALL finalize an Adler-32 computation. | Unit test. |
| \anchor COD_029 COD_029  | `si32_cod_crc32_step_f` SHALL accumulate one byte into the running CRC-32 state. | Unit test. |
| \anchor COD_030 COD_030  | `si32_cod_crc32c_step_f` SHALL accumulate one byte into the running CRC-32C state. | Unit test. |

### 9.30 EVL -- Event Logging and Traceability (8 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor EVL_001 EVL_001  | All event-logging functions SHALL produce correct log entries and sequence numbers for valid inputs. | Nominal test cases. |
| \anchor EVL_002 EVL_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor EVL_003 EVL_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for full logs and `SI32_ERROR_INVALID_ARGUMENT` for invalid event codes. | Error-path tests. |
| \anchor EVL_004 EVL_004  | Functions SHALL behave correctly at empty log, full log, and sequence counter rollover. | Boundary tests. |
| \anchor EVL_005 EVL_005  | `si32_evl_wrapped_f` SHALL return SI32_TRUE if the log has wrapped around. | Nominal and wrap-state tests. |
| \anchor EVL_006 EVL_006  | `si32_evl_hwm_update_f` SHALL update the high-water-mark counter to reflect the maximum observed occupancy. | Nominal and saturation tests. |
| \anchor EVL_007 EVL_007  | `si32_evl_freeze_gate_f` SHALL return SI32_TRUE if the log has free space (head < capacity), SI32_FALSE otherwise. | Nominal and gate-state tests. |
| \anchor EVL_008 EVL_008  | `si32_evl_window_hash_f` SHALL compute a deterministic XOR fold over a window of recent log entries for tamper detection. | Nominal and determinism tests. |

### 9.31 FLT -- Fault Classification and Recovery Helpers (16 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor FLT_001 FLT_001  | All fault-handling functions SHALL produce correct classification and recovery action results for valid inputs. | Nominal test cases. |
| \anchor FLT_002 FLT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor FLT_003 FLT_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for invalid fault transitions and `SI32_ERROR_INVALID_ARGUMENT` for unknown fault codes. | Error-path tests. |
| \anchor FLT_004 FLT_004  | Functions SHALL behave correctly at zero fault count, maximum severity, and debounce threshold boundaries. | Boundary tests. |
| \anchor FLT_005 FLT_005  | `si32_flt_latch_step_f` SHALL update a latched-fault state with an optional clear request. | Nominal, clear, and latch-retention tests. |
| \anchor FLT_006 FLT_006  | `si32_flt_trip_step_f` SHALL determine whether a fault trips based on the counter value and trip threshold. | Nominal, threshold, and non-trip tests. |
| \anchor FLT_007 FLT_007  | `si32_flt_backoff_step_f` SHALL compute a capped retry backoff delay. | Nominal, cap, and boundary tests. |
| \anchor FLT_008 FLT_008  | `si32_flt_code_pack_f` SHALL pack domain, code, and severity into a single diagnostic word. | Nominal and roundtrip-pack tests. |
| \anchor FLT_009 FLT_009  | `si32_flt_code_unpack_f` SHALL unpack domain, code, and severity from a diagnostic word. | Nominal and roundtrip-unpack tests. |
| \anchor FLT_010 FLT_010  | `si32_flt_escalate_f` SHALL escalate fault severity after repeated occurrences according to the configured policy. | Nominal and escalation-threshold tests. |
| \anchor FLT_011 FLT_011  | `si32_flt_recovery_window_ok_f` SHALL return SI32_TRUE when enough quiet time has elapsed to permit recovery. | Nominal and quiet-window tests. |
| \anchor FLT_012 FLT_012  | `si32_flt_domain_classify_f` SHALL classify a fault into its corresponding domain category. | Nominal and category-mapping tests. |
| \anchor FLT_013 FLT_013  | `si32_flt_inhibit_guard_f` SHALL suppress fault recording during deliberate test mode when inhibition is active. | Nominal and inhibit-state tests. |
| \anchor FLT_014 FLT_014  | `si32_flt_freeze_frame_priority_f` SHALL compute the priority for capturing a fault freeze-frame record. | Nominal and priority-ordering tests. |
| \anchor FLT_015 FLT_015  | `si32_flt_age_step_f` SHALL age a fault counter by one step according to the configured decay rule. | Nominal and age-step tests. |
| \anchor FLT_020 FLT_020  | `si32_flt_isolation_mask_f` SHALL return a bitmask of faults contributing to a given isolation target. | Nominal and mask-content tests. |

### 9.32 FIX -- Fixed-Point Math (36 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor FIX_001 FIX_001  | All fixed-point functions SHALL produce correct Q16/Qn.m results for valid inputs. | Nominal test cases. |
| \anchor FIX_002 FIX_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor FIX_003 FIX_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for results exceeding fixed-point range and `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors. | Error-path tests. |
| \anchor FIX_004 FIX_004  | Functions SHALL behave correctly at Q16 maximum/minimum, unity (1.0 in Q16 = 65536), and zero. | Boundary tests. |
| \anchor FIX_005 FIX_005  | `si32_fix_atan2_full_q16_f` SHALL compute full-circle atan2 in Q16 fixed-point. | Nominal and quadrant tests. |
| \anchor FIX_006 FIX_006  | `si32_fix_exp2_q16_f` SHALL compute the base-2 exponential in Q16 fixed-point. | Nominal and range tests. |
| \anchor FIX_007 FIX_007  | `si32_fix_ln_q16_f` SHALL compute the natural logarithm in Q16 fixed-point. | Nominal and domain tests. |
| \anchor FIX_008 FIX_008  | `si32_fix_log2_q16_f` SHALL compute the base-2 logarithm in Q16 fixed-point. | Nominal and domain tests. |
| \anchor FIX_009 FIX_009  | `si32_fix_exp_q16_f` SHALL compute the natural exponential in Q16 fixed-point. | Nominal and range tests. |
| \anchor FIX_010 FIX_010  | `si32_fix_sqrt_q16_f` SHALL compute the square root in Q16 fixed-point. | Nominal and domain tests. |
| \anchor FIX_011 FIX_011  | `si32_fix_recip_q16_f` SHALL compute the reciprocal in Q16 fixed-point. | Nominal and divide-by-zero tests. |
| \anchor FIX_012 FIX_012  | `si32_fix_rsqrt_q16_f` SHALL compute the reciprocal square root in Q16 fixed-point. | Nominal and domain tests. |
| \anchor FIX_013 FIX_013  | `si32_fix_normalize_q15_f` SHALL normalize a Q15 value to the range [16384, 32767]. | Nominal and boundary tests. |
| \anchor FIX_014 FIX_014  | `si32_fix_pid_step_q16_f` SHALL perform one PID controller step in Q16 fixed-point. | Nominal and controller-state tests. |
| \anchor FIX_015 FIX_015  | `si32_fix_slope_q16_f` SHALL compute the slope in Q16 fixed-point. | Nominal and divide-by-zero tests. |
| \anchor FIX_016 FIX_016  | `si32_fix_tan_q16_f` SHALL compute the tangent in Q16 fixed-point and guard the cos==0 domain case. | Nominal and domain tests. |
| \anchor FIX_017 FIX_017  | `si32_fix_asin_q16_f` SHALL compute the arc sine in Q16 fixed-point. | Nominal and domain tests. |
| \anchor FIX_018 FIX_018  | `si32_fix_acos_q16_f` SHALL compute the arc cosine in Q16 fixed-point. | Nominal and domain tests. |
| \anchor FIX_019 FIX_019  | `si32_fix_pow_q16_f` SHALL compute the power function in Q16 fixed-point. | Nominal and overflow tests. |
| \anchor FIX_020 FIX_020  | `si32_fix_q24_to_q16_f` SHALL convert Q24 to Q16 fixed-point. | Nominal and boundary tests. |
| \anchor FIX_021 FIX_021  | `si32_fix_q16rad_to_deg_f` SHALL convert Q16 radians to integer degrees. | Nominal and boundary tests. |
| \anchor FIX_022 FIX_022  | `si32_fix_mul_q15_f` SHALL compute a Q15 multiply. | Nominal and overflow tests. |
| \anchor FIX_023 FIX_023  | `si32_fix_tanh_q16_f` SHALL compute the hyperbolic tangent in Q16 fixed-point. | Nominal and saturation tests. |
| \anchor FIX_024 FIX_024  | `si32_fix_log10_q16_f` SHALL compute the base-10 logarithm in Q16 fixed-point. | Nominal and domain tests. |
| \anchor FIX_025 FIX_025  | `si32_fix_lerp_q16_f` SHALL compute linear interpolation in Q16 fixed-point. | Nominal and boundary tests. |
| \anchor FIX_026 FIX_026  | `si32_fix_smooth_step_q16_f` SHALL compute smooth-step interpolation in Q16 fixed-point. | Nominal and boundary tests. |
| \anchor FIX_027 FIX_027  | `si32_fix_clamp_mag_q16_f` SHALL clamp the magnitude of a Q16 value. | Nominal and boundary tests. |
| \anchor FIX_028 FIX_028  | `si32_fix_bilinear_q16_f` SHALL compute bilinear interpolation in Q16 fixed-point. | Nominal and boundary tests. |
| \anchor FIX_029 FIX_029  | `si32_fix_wrap_unit_q16_f` SHALL wrap a Q16 value to the unit interval [-65536, +65536). | Nominal and wrap-boundary tests. |
| \anchor FIX_030 FIX_030  | `si32_fix_q16_to_q24_f` SHALL convert Q16 to Q24 fixed-point. | Nominal and boundary tests. |
| \anchor FIX_031 FIX_031  | `si32_fix_deg_to_q16rad_f` SHALL convert integer degrees to Q16 radians. | Nominal and boundary tests. |
| \anchor FIX_032 FIX_032  | `si32_fix_mac_q15_f` SHALL compute a Q15 multiply-accumulate. | Nominal and overflow tests. |
| \anchor FIX_033 FIX_033  | `si32_fix_hysteresis_q16_f` SHALL implement a hysteresis comparator in Q16 fixed-point. | Nominal and threshold tests. |
| \anchor FIX_034 FIX_034  | `si32_fix_clamp_q16_f` SHALL clamp a Q16 value to a given range. | Nominal and boundary tests. |
| \anchor FIX_035 FIX_035  | `si32_fix_sinh_q16_f` SHALL compute the hyperbolic sine in Q16 fixed-point. | Nominal and overflow tests. |
| \anchor FIX_036 FIX_036  | `si32_fix_cosh_q16_f` SHALL compute the hyperbolic cosine in Q16 fixed-point. | Nominal and overflow tests. |

### 9.33 FSM -- Table-Driven Finite State Machine (16 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor FSM_001 FSM_001  | All FSM functions SHALL produce correct state transitions and guard evaluations for valid inputs. | Nominal test cases. |
| \anchor FSM_002 FSM_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor FSM_003 FSM_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for invalid transitions and `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds state or event indices. | Error-path tests. |
| \anchor FSM_004 FSM_004  | Functions SHALL behave correctly at initial state, terminal state, and maximum state/event indices. | Boundary tests. |
| \anchor FSM_005 FSM_005  | `si32_fsm_force_safe_state_f` SHALL force a transition to known-safe state when trigger is SI32_TRUE. | Nominal and error-path tests. |
| \anchor FSM_006 FSM_006  | `si32_fsm_audit_step_f` SHALL update the FSM audit-trail hash with one (state, event, next) triple. | Nominal and error-path tests. |
| \anchor FSM_007 FSM_007  | `si32_fsm_entry_debounce_step_f` SHALL hold the FSM in current state until a pending transition is stable for hold_ticks ticks. | Nominal and error-path tests. |
| \anchor FSM_008 FSM_008  | `si32_fsm_state_timeout_step_f` SHALL trip the tripped flag when the FSM remains in tracked_state for max_ticks ticks. | Nominal and error-path tests. |
| \anchor FSM_009 FSM_009  | `si32_fsm_event_count_step_f` SHALL count target_event occurrences and trip at threshold. | Nominal and error-path tests. |
| \anchor FSM_010 FSM_010  | `si32_fsm_safe_entry_allowed_f` SHALL return SI32_TRUE when all required_mask bits are set in condition_flags. | Nominal test cases. |
| \anchor FSM_011 FSM_011  | `si32_fsm_reachable_f` SHALL return SI32_TRUE if to_state is directly reachable from from_state in the bitmask table. | Nominal and error-path tests. |
| \anchor FSM_012 FSM_012  | `si32_fsm_history_save_f` SHALL push the current state onto the circular history log. | Nominal and error-path tests. |
| \anchor FSM_013 FSM_013  | `si32_fsm_history_restore_f` SHALL retrieve the historical state from the circular history log. | Nominal and error-path tests. |
| \anchor FSM_014 FSM_014  | `si32_fsm_cyclomatic_bound_f` SHALL compute the McCabe complexity bound as state_count * event_count. | Nominal and error-path tests. |
| \anchor FSM_016 FSM_016  | `si32_fsm_entry_id_f` SHALL compute the packed entry ID as state * 1000 + entry_count. | Nominal test cases. |
| \anchor FSM_019 FSM_019  | `si32_fsm_concurrent_count_f` SHALL return the popcount of active_mask (number of active parallel regions). | Nominal test cases. |

### 9.34 GEO -- Computational Geometry (23 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor GEO_001 GEO_001  | All geometry functions SHALL produce correct distance, area, and orientation results for valid inputs. | Nominal test cases. |
| \anchor GEO_002 GEO_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor GEO_003 GEO_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for coordinate products exceeding range and `SI32_ERROR_DOMAIN` for degenerate inputs. | Error-path tests. |
| \anchor GEO_004 GEO_004  | Functions SHALL behave correctly for collinear points, zero-area polygons, and maximum coordinate values. | Boundary tests. |
| \anchor GEO_005 GEO_005  | `si32_geo_rect_intersect_f` SHALL compute the intersection rectangle of two axis-aligned rectangles. | Nominal and error-path tests. |
| \anchor GEO_006 GEO_006  | `si32_geo_aabb_union_f` SHALL compute the bounding-box union of two axis-aligned rectangles. | Nominal and error-path tests. |
| \anchor GEO_007 GEO_007  | `si32_geo_project_point_segment_q16_f` SHALL project a point onto the closest position on a line segment in Q16. | Nominal and error-path tests. |
| \anchor GEO_008 GEO_008  | `si32_geo_distance_point_segment_sq_f` SHALL compute the squared distance from a point to a line segment. | Nominal and error-path tests. |
| \anchor GEO_009 GEO_009  | `si32_geo_is_convex_polygon_f` SHALL return SI32_TRUE when all vertex-triple cross products share the same sign. | Nominal and error-path tests. |
| \anchor GEO_010 GEO_010  | `si32_geo_polygon_winding_f` SHALL determine the winding direction of a polygon via area sign. | Nominal and error-path tests. |
| \anchor GEO_011 GEO_011  | `si32_geo_polygon_centroid_q16_f` SHALL compute the polygon centroid in Q16 coordinates. | Nominal and error-path tests. |
| \anchor GEO_012 GEO_012  | `si32_geo_polygon_bbox_f` SHALL compute the axis-aligned bounding box of a polygon. | Nominal and error-path tests. |
| \anchor GEO_013 GEO_013  | `si32_geo_line_intersection_q16_f` SHALL compute the intersection point of two infinite lines in Q16. | Nominal and error-path tests. |
| \anchor GEO_014 GEO_014  | `si32_geo_convex_polygon_contains_f` SHALL test whether a point lies inside a convex polygon using half-plane tests. | Nominal and error-path tests. |
| \anchor GEO_015 GEO_015  | `si32_geo_project_point_line_q16_f` SHALL project a point onto an infinite line in Q16. | Nominal and error-path tests. |
| \anchor GEO_016 GEO_016  | `si32_geo_polyline_length_q16_f` SHALL compute the total polyline length in Q16 using integer square root. | Nominal and error-path tests. |
| \anchor GEO_017 GEO_017  | `si32_geo_rect_contains_f` SHALL return SI32_TRUE when px >= x && px < x+w && py >= y && py < y+h. | Nominal test cases. |
| \anchor GEO_018 GEO_018  | `si32_geo_clip_segment_cohen_sutherland_f` SHALL clip a segment to an axis-aligned rectangle using Cohen-Sutherland. | Nominal and error-path tests. |
| \anchor GEO_019 GEO_019  | `si32_geo_triangle_area2_f` SHALL compute twice the signed area of a triangle. | Nominal and error-path tests. |
| \anchor GEO_020 GEO_020  | `si32_geo_point_on_segment_f` SHALL return SI32_TRUE when point p is collinear with and between a and b. | Nominal test cases. |
| \anchor GEO_021 GEO_021  | `si32_geo_ellipse_contains_q16_f` SHALL return SI32_TRUE when a point lies inside or on the boundary of an axis-aligned ellipse. | Nominal test cases. |
| \anchor GEO_022 GEO_022  | `si32_geo_rect_area_f` SHALL compute the area of an axis-aligned rectangle, returning SI32_ERROR_OVERFLOW if the result exceeds INT32_MAX. | Nominal and error-path tests. |
| \anchor GEO_023 GEO_023  | `si32_geo_circumradius_sq_f` SHALL compute 4 * R^2 of the circumscribed circle of a triangle. | Nominal and error-path tests. |

### 9.35 GFX -- Graphics (32 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor GFX_001 GFX_001  | All graphics functions SHALL produce correct pixel, color, and coordinate results for valid inputs. | Nominal test cases. |
| \anchor GFX_002 GFX_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor GFX_003 GFX_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for coordinates outside framebuffer bounds and `SI32_ERROR_INVALID_ARGUMENT` for invalid color parameters. | Error-path tests. |
| \anchor GFX_004 GFX_004  | Functions SHALL behave correctly at origin (0,0), maximum resolution, and color channel extremes (0, 255). | Boundary tests. |
| \anchor GFX_005 GFX_005  | `si32_gfx_barycentric_f` SHALL compute barycentric weights (u, v, w) of a point relative to triangle ABC. | Nominal and error-path tests. |
| \anchor GFX_006 GFX_006  | `si32_gfx_point_in_triangle_f` SHALL return SI32_TRUE when point P is inside or on the edge of triangle ABC. | Nominal test cases. |
| \anchor GFX_007 GFX_007  | `si32_gfx_rotate2d_q16_f` SHALL rotate a 2D point by an angle given as (sin, cos) in Q16. | Nominal and error-path tests. |
| \anchor GFX_008 GFX_008  | `si32_gfx_persp_divide_q16_f` SHALL compute (x << 16) / w, returning SI32_ERROR_DIVIDE_BY_ZERO when w == 0. | Nominal and error-path tests. |
| \anchor GFX_009 GFX_009  | `si32_gfx_fog_linear_q16_f` SHALL compute a linear fog factor clamped to [0, 65536] in Q16. | Nominal and error-path tests. |
| \anchor GFX_010 GFX_010  | `si32_gfx_viewport_transform_f` SHALL map NDC Q16 coordinates to pixel coordinates. | Nominal and error-path tests. |
| \anchor GFX_011 GFX_011  | `si32_gfx_dither_quantize_f` SHALL quantize a value to the nearest level and return the rounding error. | Nominal and error-path tests. |
| \anchor GFX_012 GFX_012  | `si32_gfx_scanline_interp_step_f` SHALL compute the per-pixel Q16 step for linear attribute interpolation across a scanline. | Nominal and error-path tests. |
| \anchor GFX_013 GFX_013  | `si32_gfx_midpoint_ellipse_step_f` SHALL advance one step of the midpoint ellipse algorithm. | Nominal and error-path tests. |
| \anchor GFX_014 GFX_014  | `si32_gfx_argb_pack_f` SHALL pack four 0-255 components into a 32-bit ARGB8888 value. | Nominal test cases. |
| \anchor GFX_016 GFX_016  | `si32_gfx_rgb565_pack_f` SHALL pack R (0-31), G (0-63), B (0-31) into a 16-bit RGB565 value. | Nominal test cases. |
| \anchor GFX_018 GFX_018  | `si32_gfx_alpha_blend_f` SHALL alpha-blend two ARGB8888 colors using source alpha. | Nominal test cases. |
| \anchor GFX_019 GFX_019  | `si32_gfx_argb_to_luma_f` SHALL compute BT.601 luma from an ARGB8888 color. | Nominal test cases. |
| \anchor GFX_020 GFX_020  | `si32_gfx_color_dist_sq_f` SHALL compute squared Euclidean RGB color distance. | Nominal test cases. |
| \anchor GFX_024 GFX_024  | `si32_gfx_bayer4_threshold_f` SHALL look up the Bayer 4x4 ordered-dithering threshold at (x, y). | Nominal test cases. |
| \anchor GFX_026 GFX_026  | `si32_gfx_zbuffer_test_update_f` SHALL perform a depth test-and-update on the Z-buffer entry. | Nominal test cases. |
| \anchor GFX_027 GFX_027  | `si32_gfx_color_multiply_f` SHALL multiply two ARGB8888 colors per-channel as (a_ch * b_ch) / 255. | Nominal test cases. |
| \anchor GFX_028 GFX_028  | `si32_gfx_color_invert_f` SHALL invert RGB channels while preserving alpha. | Nominal test cases. |
| \anchor GFX_029 GFX_029  | `si32_gfx_color_grayscale_f` SHALL convert an ARGB8888 color to grayscale ARGB using BT.601 luma. | Nominal test cases. |
| \anchor GFX_030 GFX_030  | `si32_gfx_premultiply_alpha_f` SHALL pre-multiply RGB channels of an ARGB8888 value by its alpha. | Nominal test cases. |
| \anchor GFX_031 GFX_031  | `si32_gfx_color_lerp_f` SHALL linearly interpolate between two ARGB8888 colors. | Nominal test cases. |
| \anchor GFX_032 GFX_032  | `si32_gfx_gamma_encode_f` SHALL approximate sRGB gamma encoding (linear to sRGB). | Nominal test cases. |
| \anchor GFX_033 GFX_033  | `si32_gfx_gamma_decode_f` SHALL approximate sRGB gamma decoding (sRGB to linear). | Nominal test cases. |
| \anchor GFX_034 GFX_034  | `si32_gfx_edge_function_f` SHALL compute the 2D cross product (b-a) x (p-a) for triangle rasterization. | Nominal test cases. |
| \anchor GFX_035 GFX_035  | `si32_gfx_rgb565_to_argb_f` SHALL expand RGB565 to full ARGB8888 with alpha set to 255. | Nominal test cases. |
| \anchor GFX_036 GFX_036  | `si32_gfx_argb_to_rgb565_f` SHALL compress ARGB8888 to RGB565, dropping the alpha channel. | Nominal test cases. |
| \anchor GFX_037 GFX_037  | `si32_gfx_cohen_sutherland_code_f` SHALL compute the 4-bit Cohen-Sutherland outcode for a point against a clip rectangle. | Nominal test cases. |
| \anchor GFX_038 GFX_038  | `si32_gfx_additive_blend_f` SHALL additively blend two ARGB8888 colors with per-channel saturation at 255. | Nominal test cases. |

### 9.36 HLT -- System Health Aggregation and SIL Tracking (15 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor HLT_001 HLT_001  | All health-aggregation functions SHALL produce correct health scores and SIL designations for valid inputs. | Nominal test cases. |
| \anchor HLT_002 HLT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor HLT_003 HLT_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid SIL levels and `SI32_ERROR_DOMAIN` for inconsistent health states. | Error-path tests. |
| \anchor HLT_004 HLT_004  | Functions SHALL behave correctly at minimum health (degraded), maximum health (nominal), and SIL transition boundaries. | Boundary tests. |

### 9.37 INT -- Software Self-Integrity and Control-Flow Checking (9 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor INT_001 INT_001  | All integrity-checking functions SHALL produce correct control-flow signatures and memory-integrity results for valid inputs. | Nominal test cases. |
| \anchor INT_002 INT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor INT_003 INT_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for signature mismatches and control-flow violations. | Error-path tests. |
| \anchor INT_004 INT_004  | Functions SHALL behave correctly for initial signature, expected final signature, and maximum sequence length. | Boundary tests. |

### 9.38 IVL -- Interval Arithmetic (18 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor IVL_001 IVL_001  | All interval-arithmetic functions SHALL produce correct interval bounds for valid inputs. | Nominal test cases. |
| \anchor IVL_002 IVL_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor IVL_003 IVL_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for invalid intervals (lo > hi) and `SI32_ERROR_OVERFLOW` for results exceeding range. | Error-path tests. |
| \anchor IVL_004 IVL_004  | Functions SHALL behave correctly for zero-width intervals, [INT32_MIN, INT32_MAX], and adjacent intervals. | Boundary tests. |

### 9.39 KF -- Scalar Kalman Filter (Q16) (15 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor KF_001 KF_001  | All Kalman filter functions SHALL produce correct state estimates and covariance updates for valid inputs. | Nominal test cases. |
| \anchor KF_002 KF_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor KF_003 KF_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for covariance exceeding range and `SI32_ERROR_DIVIDE_BY_ZERO` for invalid normalization terms. | Error-path tests. |
| \anchor KF_004 KF_004  | Functions SHALL behave correctly at zero innovation, maximum covariance, and unity gain. | Boundary tests. |

### 9.40 LIN -- LIN Bus PID Parity and Checksums (11 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor LIN_001 LIN_001  | All LIN bus functions SHALL produce correct PID parity bits and frame checksums matching the LIN specification. | Nominal test cases with known-answer tests. |
| \anchor LIN_002 LIN_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor LIN_003 LIN_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for frame IDs outside [0, 63]; verification helpers (`si32_lin_pid_check_f`, `si32_lin_checksum_verify_f`) SHALL return `SI32_FALSE` for parity or checksum mismatches. | Error-path tests. |
| \anchor LIN_004 LIN_004  | Functions SHALL behave correctly for frame ID 0, frame ID 63, and all-zero/all-0xFF data bytes. | Boundary tests. |

### 9.41 LA -- Linear Algebra (27 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor LA_001 LA_001  | All linear-algebra functions SHALL produce correct vector/matrix results for valid inputs. | Nominal test cases. |
| \anchor LA_002 LA_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor LA_003 LA_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for dot-product or matrix-multiply overflow, `SI32_ERROR_DOMAIN` for invalid matrix domains, and `SI32_ERROR_NOT_INVERTIBLE` when inversion is not possible. | Error-path tests. |
| \anchor LA_004 LA_004  | Functions SHALL behave correctly for zero vectors, identity matrices, and maximum-magnitude elements. | Boundary tests. |

### 9.42 MTH -- Math (54 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor MTH_001 MTH_001  | All math functions SHALL produce correct results (integer sqrt, log2, abs, min, max, clamp, etc.) for valid inputs. | Nominal test cases. |
| \anchor MTH_002 MTH_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor MTH_003 MTH_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for negative sqrt inputs, `SI32_ERROR_OVERFLOW` for results exceeding range. | Error-path tests. |
| \anchor MTH_004 MTH_004  | Functions SHALL behave correctly for 0, 1, INT32_MIN, INT32_MAX, and perfect squares. | Boundary tests. |

### 9.43 MSR -- MISRA C:2012 Support Primitives (8 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor MSR_001 MSR_001  | All MISRA-support functions SHALL produce correct results for MISRA-compliant code patterns. | Nominal test cases. |
| \anchor MSR_002 MSR_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor MSR_003 MSR_003  | Narrowing-conversion functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for source values outside the target type range (e.g., value < 0 or value > 255 for u8, value > 65535 for u16). | Error-path tests. |
| \anchor MSR_004 MSR_004  | Functions SHALL behave correctly at type-width boundaries and cast limits. | Boundary tests. |

### 9.44 ML -- Machine Learning (50 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor ML_001 ML_001  | All ML functions SHALL produce correct activation, loss, and layer computation results for valid inputs. | Nominal test cases. |
| \anchor ML_002 ML_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor ML_003 ML_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for saturated activations and `SI32_ERROR_INVALID_ARGUMENT` for invalid dimensions. | Error-path tests. |
| \anchor ML_004 ML_004  | Functions SHALL behave correctly at zero weights, maximum activations, and single-element layers. | Boundary tests. |

### 9.45 MP -- Multiprecision (30 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor MP_001 MP_001  | All multiprecision functions SHALL produce correct multi-word arithmetic results for valid inputs. | Nominal test cases. |
| \anchor MP_002 MP_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor MP_003 MP_003  | Functions SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors, `SI32_ERROR_INVALID_ARGUMENT` for invalid limb counts and for byte-count/limb-count sizing mismatches (e.g., ceil(byte_count/4) > limb_count, or byte_count ≠ limb_count × 4). | Error-path tests. |
| \anchor MP_004 MP_004  | Functions SHALL behave correctly for single-limb values, maximum-limb values, and carry propagation chains. | Boundary tests. |

### 9.46 NAV -- Dead Reckoning and Navigation (15 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor NAV_001 NAV_001  | All navigation functions SHALL produce correct position, heading, and distance results for valid inputs. | Nominal test cases. |
| \anchor NAV_002 NAV_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor NAV_003 NAV_003  | Functions SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero-speed or zero-time divisors, and `SI32_ERROR_DOMAIN` for non-physical inputs or unsupported heading transformations. | Error-path tests. |
| \anchor NAV_004 NAV_004  | Functions SHALL behave correctly at the origin, maximum coordinate range, and heading wrap (0/360). | Boundary tests. |

### 9.47 NET -- Networking (43 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor NET_001 NET_001  | All networking functions SHALL produce correct checksum, field-extraction, and protocol results for valid inputs. | Nominal test cases. |
| \anchor NET_002 NET_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor NET_003 NET_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for malformed headers and `SI32_ERROR_OUT_OF_RANGE` for invalid port/address values. | Error-path tests. |
| \anchor NET_004 NET_004  | Functions SHALL behave correctly for zero-length payloads, maximum MTU, and broadcast addresses. | Boundary tests. |

### 9.48 NTH -- Number Theory (50 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor NTH_001 NTH_001  | All number-theory functions SHALL produce correct GCD, LCM, modular arithmetic, and primality results for valid inputs. | Nominal test cases. |
| \anchor NTH_002 NTH_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor NTH_003 NTH_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for LCM overflow, `SI32_ERROR_DOMAIN` for non-coprime modular inverse inputs, and `SI32_ERROR_DIVIDE_BY_ZERO` for zero modulus. | Error-path tests. |
| \anchor NTH_004 NTH_004  | Functions SHALL behave correctly for GCD(0,n), prime boundaries, and INT32_MAX primality. | Boundary tests. |

### 9.49 NUM -- Numerical Methods (16 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor NUM_001 NUM_001  | All numerical-method functions SHALL produce correct iterative approximation results for valid inputs. | Nominal test cases. |
| \anchor NUM_002 NUM_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor NUM_003 NUM_003  | Functions SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero denominators in iteration, `SI32_ERROR_OUT_OF_RANGE` for invalid iteration parameters, `SI32_ERROR_OVERFLOW` for non-representable results, and `SI32_ERROR_CONVERGENCE` when iteration limits are exhausted. | Error-path tests. |
| \anchor NUM_004 NUM_004  | Functions SHALL behave correctly for exact solutions (zero iterations), maximum iteration count, and near-convergence thresholds. | Boundary tests. |

### 9.50 PHY -- Physics & Simulation (45 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor PHY_001 PHY_001  | All physics functions SHALL produce correct force, energy, motion, and thermodynamic results for valid inputs. | Nominal test cases. |
| \anchor PHY_002 PHY_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor PHY_003 PHY_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for results exceeding range and `SI32_ERROR_INVALID_ARGUMENT` for non-physical inputs (negative mass, etc.). | Error-path tests. |
| \anchor PHY_004 PHY_004  | Functions SHALL behave correctly at zero velocity, maximum force, and unit-value inputs. | Boundary tests. |

### 9.51 PWR -- Power Management and Coulomb Counting (14 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor PWR_001 PWR_001  | All power-management functions SHALL produce correct charge, energy, and state-of-charge results for valid inputs. | Nominal test cases. |
| \anchor PWR_002 PWR_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor PWR_003 PWR_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for accumulated charge overflow, `SI32_ERROR_DIVIDE_BY_ZERO` for zero capacity divisors, and `SI32_ERROR_DOMAIN` for invalid scaling parameters. | Error-path tests. |
| \anchor PWR_004 PWR_004  | Functions SHALL behave correctly at zero charge, full capacity, and charge rollover boundaries. | Boundary tests. |
| \anchor PWR_005 PWR_005  | `si32_pwr_budget_replenish_f` SHALL add a replenishment amount to the current budget without exceeding the capacity ceiling, and SHALL return `SI32_ERROR_DOMAIN` for negative replenishment or non-positive capacity. | Nominal, error-path, and boundary tests. |
| \anchor PWR_006 PWR_006  | `si32_pwr_energy_step_f` SHALL correctly integrate power over time (mW × ms → μJ) and SHALL detect accumulation overflow. | Nominal and overflow tests. |
| \anchor PWR_007 PWR_007  | `si32_pwr_thermal_derate_f` SHALL compute the temperature-derated remaining capacity from nominal capacity, thermal coefficient, and temperature delta. | Nominal and boundary tests. |
| \anchor PWR_008 PWR_008  | `si32_pwr_inrush_ok_f` SHALL return `SI32_TRUE` when current is within limit or within the inrush time window, and `SI32_FALSE` when the inrush limit is exceeded. | Nominal and alarm-condition tests. |
| \anchor PWR_009 PWR_009  | `si32_pwr_vi_to_mw_f` SHALL correctly compute milliwatts from millivolts and milliamps without signed overflow. | Nominal and boundary tests. |
| \anchor PWR_010 PWR_010  | `si32_pwr_cell_balance_ok_f` SHALL scan all cell voltages and return `SI32_FALSE` if any cell deviates from the mean by more than the maximum permitted deviation. | Nominal, scan, and deviation-check tests. |
| \anchor PWR_011 PWR_011  | `si32_pwr_pack_temperature_ok_f` SHALL return `SI32_TRUE` when temperature is within [low_limit_mc, high_limit_mc] and `SI32_FALSE` otherwise. | Nominal and limit tests. |
| \anchor PWR_012 PWR_012  | `si32_pwr_soh_estimate_f` SHALL compute the permille ratio of measured capacity to rated capacity and SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero rated capacity. | Nominal, zero-denominator, and boundary tests. |
| \anchor PWR_013 PWR_013  | `si32_pwr_low_soc_warning_f` SHALL classify the SoC into normal (0), warning (1), and critical (2) zones using configurable threshold permille values. | Nominal and threshold-boundary tests. |
| \anchor PWR_014 PWR_014  | `si32_pwr_cutoff_holdoff_f` SHALL assert the cutoff flag only when the cutoff condition has been continuously present for at least the configured hold-off period. | Nominal and hysteresis tests. |

### 9.52 LOW -- Primitives (39 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor LOW_001 LOW_001  | All primitive functions SHALL produce correct basic arithmetic and logic results for valid inputs. | Nominal test cases. |
| \anchor LOW_002 LOW_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor LOW_003 LOW_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for arithmetic overflow and `SI32_ERROR_INVALID_ARGUMENT` for invalid arguments. | Error-path tests. |
| \anchor LOW_004 LOW_004  | Functions SHALL behave correctly for 0, 1, -1, INT32_MIN, and INT32_MAX. | Boundary tests. |
| \anchor LOW_005 LOW_005  | `si32_low_feistel_round_f` SHALL apply a single Feistel cipher round using XOR, addition, and shift operations without memory allocation. | Nominal tests. |
| \anchor LOW_006 LOW_006  | `si32_low_carrying_mul_f` SHALL produce the correct double-word product (low word and high carry word) for any pair of 32-bit inputs. | Nominal and full-range tests. |
| \anchor LOW_007 LOW_007  | `si32_low_shift_left_array_f` SHALL shift a little-endian word array left by a given number of bits and SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative length or shift. | Nominal and shift-boundary tests. |
| \anchor LOW_008 LOW_008  | `si32_low_shift_right_array_f` SHALL shift a little-endian word array right by a given number of bits and SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative length or shift. | Nominal and shift-boundary tests. |
| \anchor LOW_009 LOW_009  | `si32_low_add_array_f` SHALL produce the element-wise sum of two word arrays with carry propagation. | Nominal and overflow tests. |
| \anchor LOW_010 LOW_010  | `si32_low_sub_array_f` SHALL produce the element-wise difference of two word arrays with borrow propagation. | Nominal and underflow tests. |
| \anchor LOW_011 LOW_011  | `si32_low_dot_product_f` SHALL compute the inner product of two integer arrays with overflow detection. | Nominal and overflow tests. |
| \anchor LOW_012 LOW_012  | `si32_low_carrying_add_chain_f` SHALL propagate an input carry across a full word array and write the updated array. | Nominal and full-carry tests. |
| \anchor LOW_013 LOW_013  | `si32_low_borrow_sub_chain_f` SHALL propagate an input borrow across a full word array and write the updated array. | Nominal and full-borrow tests. |
| \anchor LOW_014 LOW_014  | `si32_low_div_word_rem_f` SHALL compute the quotient and remainder of a two-word dividend divided by a single-word divisor, and SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for a zero divisor. | Nominal, zero-divisor, and boundary tests. |
| \anchor LOW_015 LOW_015  | `si32_low_mul_word_add_word_f` SHALL compute a×b + c with a double-word result without unsigned overflow. | Nominal and full-range tests. |
| \anchor LOW_016 LOW_016  | `si32_low_load_u24_le_f` SHALL read three bytes and assemble a 24-bit unsigned value in little-endian order. | Nominal and byte-order tests. |
| \anchor LOW_017 LOW_017  | `si32_low_store_u24_le_f` SHALL write the low 24 bits of a value into a three-byte buffer in little-endian order. | Nominal and byte-order tests. |
| \anchor LOW_018 LOW_018  | `si32_low_memxor_bytes_f` SHALL apply XOR between two input buffers of equal length into a destination buffer. | Nominal and identity tests. |
| \anchor LOW_019 LOW_019  | `si32_low_fill_array_f` SHALL set all elements of a word array to the given fill value. | Nominal and zero-fill tests. |
| \anchor LOW_020 LOW_020  | `si32_low_memxor_window_f` SHALL XOR a source window into a destination window with configurable starting offsets and element count. | Nominal and offset tests. |
| \anchor LOW_021 LOW_021  | `si32_low_compare_array_f` SHALL compare two word arrays lexicographically and return `SI32_LESS`, `SI32_EQUAL`, or `SI32_GREATER`. | Nominal and boundary tests. |
| \anchor LOW_022 LOW_022  | `si32_low_reverse_array_f` SHALL reverse a word array in place by swapping elements symmetrically around the midpoint. | Nominal and single-element tests. |
| \anchor LOW_023 LOW_023  | `si32_low_swap_array_words_f` SHALL exchange the values at two given indices in a word array. | Nominal and same-index tests. |
| \anchor LOW_025 LOW_025  | `si32_low_mix_hash_f` SHALL compute a bijective bit-mixing transformation on a 32-bit word. | Nominal and bijectivity tests. |
| \anchor LOW_026 LOW_026  | `si32_low_splat_byte_f` SHALL replicate the low 8 bits of the input into all four bytes of a 32-bit word. | Nominal tests. |
| \anchor LOW_027 LOW_027  | `si32_low_ternary_logic_f` SHALL implement the bitwise expression `(a & s) \| (b & ~s)`. | Nominal and identity tests. |
| \anchor LOW_028 LOW_028  | `si32_low_funnel_shl_f` SHALL compute a funnel left-shift of a 64-bit value formed from two 32-bit words and return the upper 32 bits. | Nominal and boundary tests. |
| \anchor LOW_029 LOW_029  | `si32_low_funnel_shr_f` SHALL compute a funnel right-shift of a 64-bit value formed from two 32-bit words and return the lower 32 bits. | Nominal and boundary tests. |
| \anchor LOW_030 LOW_030  | `si32_low_wang_hash_f` SHALL produce a deterministic, reversible Wang integer hash of a 32-bit input. | Nominal and determinism tests. |
| \anchor LOW_031 LOW_031  | `si32_low_xorshift32_f` SHALL advance the Xorshift32 PRNG state by one step using XOR and shift operations. | Nominal and period-length tests. |
| \anchor LOW_034 LOW_034  | `si32_low_galois_lfsr_step_f` SHALL advance a Galois LFSR state by one step using the provided tap polynomial. | Nominal tests. |
| \anchor LOW_036 LOW_036  | `si32_low_lcg_step_f` SHALL advance a linear congruential generator state and return the next PRNG value. | Nominal tests. |
| \anchor LOW_038 LOW_038  | `si32_low_hash_finalize_f` SHALL apply an avalanche-mixing pass to produce a well-distributed final hash value. | Nominal and distribution tests. |
| \anchor LOW_046 LOW_046  | `si32_low_unmix_hash_f` SHALL compute the exact inverse of `si32_low_mix_hash_f` such that `unmix(mix(x)) == x` for all x. | Nominal and roundtrip tests. |
| \anchor LOW_047 LOW_047  | `si32_low_hash_combine_f` SHALL merge two hash values into a single combined hash using an injective mixing step. | Nominal tests. |
| \anchor LOW_048 LOW_048  | `si32_low_fnv1a_step_f` SHALL advance a running FNV-1a hash by one byte using the standard 32-bit FNV prime. | Nominal and known-vector tests. |
| \anchor LOW_049 LOW_049  | `si32_low_murmur3_fmix_f` SHALL apply the MurmurHash3 fmix32 avalanche finalisation pass to a 32-bit value. | Nominal and known-vector tests. |
| \anchor LOW_050 LOW_050  | `si32_low_sbox_lookup_ct_f` SHALL return the S-box entry at the given index without data-dependent branching and in constant time. | Nominal and constant-time tests. |
| \anchor LOW_051 LOW_051  | `si32_low_pcg_step_f` SHALL advance a PCG (permuted congruential generator) state and return the next output value. | Nominal tests. |

### 9.53 PROT -- Encoded and Protected Variable Primitives (10 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor PROT_001 PROT_001  | All protected-variable functions SHALL correctly encode, decode, and verify integrity of protected values. | Nominal test cases. |
| \anchor PROT_002 PROT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor PROT_003 PROT_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for corrupted protected values and invalid encoding keys. | Error-path tests. |
| \anchor PROT_004 PROT_004  | Functions SHALL behave correctly for zero value, INT32_MIN, INT32_MAX, and single-bit corruption. | Boundary tests. |
| \anchor PROT_005 PROT_005  | `si32_prot_triple_read_f` SHALL recover a consistent value by 2oo3 majority vote and SHALL return `SI32_ERROR_DOMAIN` when no majority can be established. | Nominal, single-fault, and majority tests. |
| \anchor PROT_006 PROT_006  | `si32_prot_checksum_f` SHALL compute a 4-bit XOR-fold checksum of a 32-bit value by folding through 16-, 8-, and 4-bit stages. | Nominal and fold tests. |
| \anchor PROT_007 PROT_007  | `si32_prot_checksum_ok_f` SHALL return `SI32_TRUE` when the stored checksum matches the computed checksum and `SI32_FALSE` otherwise. | Nominal, match, and mismatch tests. |
| \anchor PROT_008 PROT_008  | `si32_prot_encode_f` SHALL insert the data-ID nibble into the high nibble of the protected word encoding. | Nominal and boundary tests. |
| \anchor PROT_009 PROT_009  | `si32_prot_decode_f` SHALL extract and return the value field from an encoded protected word. | Nominal and boundary tests. |
| \anchor PROT_010 PROT_010  | `si32_prot_triple_consistent_f` SHALL return `SI32_TRUE` when all three copies hold identical values and `SI32_FALSE` when any copy differs. | Nominal, all-match, and single-bit-flip tests. |

### 9.54 PRT -- Framing and Transport-Field Helpers (27 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor PRT_001 PRT_001  | All protocol-framing functions SHALL produce correct field extraction, insertion, and framing results for valid inputs. | Nominal test cases. |
| \anchor PRT_002 PRT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor PRT_003 PRT_003  | Functions SHALL return `SI32_ERROR_OUT_OF_RANGE` for fields exceeding frame bounds and `SI32_ERROR_INVALID_ARGUMENT` for invalid field widths. | Error-path tests. |
| \anchor PRT_004 PRT_004  | Functions SHALL behave correctly at frame start, frame end, maximum field width, and zero-length payloads. | Boundary tests. |
| \anchor PRT_005 PRT_005  | `si32_prt_slip_decode_step_f` SHALL decode one input byte of a SLIP stream, outputting the decoded byte and an emitted flag, and return SI32_SUCCESS for valid inputs. | Nominal tests: ESC byte, ESC_END, ESC_ESC, END byte, normal byte. |
| \anchor PRT_006 PRT_006  | `si32_prt_hdlc_bitstuff_step_f` SHALL apply HDLC bit-stuffing rules to one input bit, inserting a zero-stuffing bit after five consecutive ones, and return SI32_SUCCESS for valid inputs. | Nominal tests: stuffing trigger, non-stuffing input, run counter reset. |
| \anchor PRT_007 PRT_007  | `si32_prt_uart_even_parity_f` SHALL compute and return the even-parity bit for the given 8-bit data value. | Nominal and boundary tests: 0x00, 0xFF, 0xAA, 0x55. |
| \anchor PRT_008 PRT_008  | `si32_prt_uart_odd_parity_f` SHALL compute and return the odd-parity bit for the given 8-bit data value. | Nominal and boundary tests: 0x00, 0xFF, 0xAA, 0x55. |
| \anchor PRT_009 PRT_009  | `si32_prt_can_dlc_to_len_f` SHALL convert a CAN DLC value (0–8) to the corresponding data length in bytes and return SI32_ERROR_OUT_OF_RANGE for DLC > 8. | Error-path tests: DLC=9, DLC=15. |
| \anchor PRT_010 PRT_010  | `si32_prt_can_len_to_dlc_f` SHALL convert a CAN data length in bytes (0–8) to the corresponding DLC value and return SI32_ERROR_OUT_OF_RANGE for length > 8. | Error-path tests: length=9. |
| \anchor PRT_011 PRT_011  | `si32_prt_can_id11_pack_f` SHALL pack a standard 11-bit CAN identifier and return SI32_ERROR_OUT_OF_RANGE for base_id > 0x7FF. | Error-path tests: base_id=0x800. |
| \anchor PRT_012 PRT_012  | `si32_prt_can_id29_pack_f` SHALL pack an extended 29-bit CAN identifier from base, extension, and priority fields for valid inputs. | Nominal test cases. |
| \anchor PRT_013 PRT_013  | `si32_prt_j1939_pgn_from_id_f` SHALL extract the J1939 Parameter Group Number (PGN) from a 29-bit CAN identifier. | Nominal test cases. |
| \anchor PRT_014 PRT_014  | `si32_prt_j1939_source_from_id_f` SHALL extract the J1939 source address from a 29-bit CAN identifier. | Nominal test cases. |
| \anchor PRT_015 PRT_015  | `si32_prt_arinc429_word_pack_f` SHALL pack an ARINC-429 word from label, SDI, data, SSM, and parity fields. | Nominal test cases. |
| \anchor PRT_016 PRT_016  | `si32_prt_arinc429_parity_ok_f` SHALL verify the odd parity of an ARINC-429 word, returning SI32_TRUE for valid parity and SI32_FALSE otherwise. | Boundary tests: valid and invalid parity words. |
| \anchor PRT_017 PRT_017  | `si32_prt_arinc429_label_reverse_f` SHALL reverse the bit order of an 8-bit ARINC-429 label field. | Boundary tests: 0x00, 0xFF, 0xAA, 0x55. |
| \anchor PRT_018 PRT_018  | `si32_prt_mil1553_word_parity_ok_f` SHALL verify the odd parity of a MIL-STD-1553 word, returning SI32_TRUE for valid parity and SI32_FALSE otherwise. | Boundary tests. |
| \anchor PRT_019 PRT_019  | `si32_prt_modbus_crc16_finalize_f` SHALL byte-swap the accumulated Modbus CRC-16 value into transmission order. | Nominal test cases. |
| \anchor PRT_020 PRT_020  | `si32_prt_crc_guard_ok_f` SHALL compare a computed CRC value against an expected value and return SI32_TRUE for a match and SI32_FALSE for a mismatch. | Boundary tests: match and mismatch. |
| \anchor PRT_021 PRT_021  | `si32_prt_manchester_encode_f` SHALL encode one input bit into a two-bit Manchester symbol and store the result. | Nominal tests: bit=0, bit=1. |
| \anchor PRT_022 PRT_022  | `si32_prt_manchester_decode_f` SHALL decode a two-bit Manchester symbol, returning SI32_SUCCESS for valid transitions and SI32_ERROR_DOMAIN for invalid (non-transition) symbols. | Error-path tests: both-zero and both-one inputs. |
| \anchor PRT_023 PRT_023  | `si32_prt_nmea_checksum_step_f` SHALL XOR one input byte into the running NMEA checksum accumulator. | Nominal test cases. |
| \anchor PRT_024 PRT_024  | `si32_prt_nmea_checksum_ok_f` SHALL compare an accumulated NMEA checksum against a reference byte and return SI32_TRUE for a match and SI32_FALSE otherwise. | Boundary tests. |
| \anchor PRT_025 PRT_025  | `si32_prt_clock_divider_f` SHALL compute the smallest integer clock divider such that the resulting frequency does not exceed target_hz and return SI32_ERROR_DIVIDE_BY_ZERO when target_hz is zero. | Error-path tests: target_hz=0. |
| \anchor PRT_026 PRT_026  | `si32_prt_i2c_addr_valid_f` SHALL validate a 7-bit I2C address against reserved ranges and return SI32_TRUE for valid addresses and SI32_FALSE otherwise. | Boundary tests: reserved and non-reserved addresses. |
| \anchor PRT_027 PRT_027  | `si32_prt_slip_escape_count_f` SHALL count the number of bytes in a SLIP payload that require escaping (END or ESC bytes) in O(n) time. | Nominal test cases. |

### 9.55 PWM -- PWM and BLDC Commutation (13 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor PWM_001 PWM_001  | All PWM functions SHALL produce correct duty-cycle and commutation-sector results for valid inputs. | Nominal test cases. |
| \anchor PWM_002 PWM_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor PWM_003 PWM_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for invalid sector numbers, `SI32_ERROR_DIVIDE_BY_ZERO` for zero period, `SI32_ERROR_DOMAIN` for invalid commutation angles, and `SI32_ERROR_OUT_OF_RANGE` for duty-cycle values exceeding valid bounds. | Error-path tests. |
| \anchor PWM_004 PWM_004  | Functions SHALL behave correctly at 0% duty, 100% duty, sector boundaries, and maximum period. | Boundary tests. |
| \anchor PWM_005 PWM_005  | `si32_pwm_servo_pulse_us_f` SHALL compute the servo pulse width in microseconds from a Q16 position fraction and full-scale range and return SI32_ERROR_DIVIDE_BY_ZERO when full_scale_q16 is zero. | Error-path tests: full_scale_q16=0. |
| \anchor PWM_006 PWM_006  | `si32_pwm_prescaler_f` SHALL determine a valid (prescaler, ARR) pair that achieves the desired PWM frequency and return SI32_ERROR_DOMAIN when the frequency constraints are unachievable. | Error-path tests: desired_hz=0, no valid pair. |
| \anchor PWM_007 PWM_007  | `si32_pwm_duty_clamp_f` SHALL clamp a duty-cycle value to the valid [0, period] range and store the result. | Boundary tests: duty=0, duty=period, duty > period. |
| \anchor PWM_008 PWM_008  | `si32_pwm_phase_shift_f` SHALL compute a phase-shifted duty cycle from a period and shift fraction (Q16) and return SI32_ERROR_DOMAIN when period is not positive. | Error-path tests: period=0, period<0. |
| \anchor PWM_009 PWM_009  | `si32_pwm_frequency_hz_f` SHALL compute the PWM output frequency in Hz from prescaler and ARR values and return SI32_ERROR_DIVIDE_BY_ZERO when either is zero. | Error-path tests: prescaler=0, arr=0. |
| \anchor PWM_010 PWM_010  | `si32_pwm_duty_percent_x100_f` SHALL compute the duty cycle as a percent x100 (fixed-point) value from duty and period and return SI32_ERROR_DIVIDE_BY_ZERO when period is zero. | Error-path tests: period=0. |
| \anchor PWM_011 PWM_011  | `si32_pwm_soft_start_step_f` SHALL advance the current duty cycle one step toward the target value by the specified step size and store the updated duty. | Nominal tests: step up, step down, already at target. |
| \anchor PWM_012 PWM_012  | `si32_pwm_bldc_hall_sector_f` SHALL decode a three-bit Hall-sensor pattern into a BLDC commutation sector (1-6). Each Hall sensor input SHALL be constrained to {0, 1}; any value outside this set SHALL return `SI32_ERROR_INVALID_ARGUMENT`. Combined patterns 000 and 111 SHALL also return `SI32_ERROR_INVALID_ARGUMENT`. | Error-path tests: non-binary inputs, pattern=0, pattern=7. |
| \anchor PWM_015 PWM_015  | `si32_pwm_bldc_sector_f` SHALL compute the motor commutation sector (0-5) from an electrical angle with no runtime errors. | Boundary tests: angle=0, angle=INT32_MAX, sector transitions. |

### 9.56 Q -- Lock-Free Ring Queue and Binary-Heap Helpers (14 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| Q_001 | All queue functions SHALL produce correct enqueue, dequeue, and occupancy results for valid inputs. | Nominal test cases. |
| Q_002 | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| Q_003 | Functions SHALL return `SI32_ERROR_OVERFLOW` for full queues and `SI32_ERROR_OUT_OF_RANGE` for empty dequeue attempts. | Error-path tests. |
| Q_004 | Functions SHALL behave correctly at capacity=1, full queue, empty queue, and index wraparound. | Boundary tests. |
| Q_005 | `si32_q_enqueue_slot_f` SHALL compute the next write-slot index for a non-full ring buffer and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid. | Nominal tests: single-element capacity, wrap-around. |
| Q_006 | `si32_q_enqueue_commit_f` SHALL advance the tail counter to commit a previously acquired write slot and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid. | Nominal test cases. |
| Q_007 | `si32_q_dequeue_slot_f` SHALL compute the next read-slot index for a non-empty ring buffer and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid. | Nominal tests: wrap-around. |
| Q_008 | `si32_q_dequeue_commit_f` SHALL advance the head counter to commit a previously acquired read slot and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid. | Nominal test cases. |
| Q_009 | `si32_q_peek_slot_f` SHALL compute the slot index for the n-th element without removing it and return SI32_ERROR_OUT_OF_RANGE for out-of-bounds n. | Error-path tests: n < 0, n >= occupancy. |
| Q_010 | `si32_q_heap_parent_f` SHALL compute the zero-based parent node index in a binary heap and return SI32_ERROR_OUT_OF_RANGE when i <= 0 (root has no parent). | Error-path tests: i=0. |
| Q_011 | `si32_q_heap_left_f` SHALL compute the zero-based left-child index of node i in a binary heap and return SI32_ERROR_OVERFLOW if the index exceeds SI32_MAX. | Boundary tests: i=0, large i. |
| Q_012 | `si32_q_heap_right_f` SHALL compute the zero-based right-child index of node i in a binary heap and return SI32_ERROR_OVERFLOW if the index exceeds SI32_MAX. | Boundary tests: i=0, large i. |
| Q_013 | `si32_q_heap_sift_down_index_f` SHALL traverse a binary heap in O(log n) time to find the final position of a sifted-down element and return SI32_ERROR_OUT_OF_RANGE for invalid inputs. | Error-path tests: i < 0, size=0. |
| Q_014 | `si32_q_heap_bubble_up_needed_f` SHALL return SI32_TRUE when the element at index i violates the min-heap property with respect to its parent and SI32_FALSE otherwise. | Boundary tests: heap-ordered pair, i=1. |

### 9.57 RND -- Randomness and Sampling (14 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor RND_001 RND_001  | All randomness functions SHALL produce correct PRNG outputs and range-limited samples for valid inputs. | Nominal test cases. |
| \anchor RND_002 RND_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor RND_003 RND_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for invalid ranges (`min > max`) and `SI32_ERROR_OUT_OF_RANGE` for unsupported sampling parameters. Full-range requests (`min == INT32_MIN`, `max == INT32_MAX`) SHALL be handled without error. | Error-path tests. |
| \anchor RND_004 RND_004  | Functions SHALL behave correctly for single-value ranges, full INT32 range, and seed=0. | Boundary tests. |
| \anchor RND_005 RND_005  | `si32_rnd_shuffle_step_f` SHALL perform one Fisher-Yates shuffle step, generating a random swap target in [0, index] from the PRNG state and swapping values[index] with values[j]. | Nominal, boundary, and error-path tests. |
| \anchor RND_006 RND_006  | `si32_rnd_sample_discrete_q16_f` SHALL sample from a discrete distribution by linear scan of a cumulative Q16 probability array and return the first index where cumulative_q16[i] > ticket_q16. | Nominal, boundary, and error-path tests. |
| \anchor RND_007 RND_007  | `si32_rnd_choose_index_from_hash_f` SHALL map a hash value into [0, count) via unsigned modulo reduction and return SI32_ERROR_DOMAIN when count <= 0. | Nominal, error-path, and boundary tests. |
| \anchor RND_008 RND_008  | `si32_rnd_xorshift32_step_f` SHALL advance a 32-bit XORshift32 PRNG state in place using the (13, 17, 5) shift triple, substituting 1 for a zero state before the shift sequence. | Nominal, zero-state recovery, and NULL tests. |
| \anchor RND_009 RND_009  | `si32_rnd_whitening_step_f` SHALL de-bias two raw entropy bits at caller-specified positions using the von Neumann extractor, returning -1 in out_bit when the pair is discarded; SHALL return `SI32_ERROR_OUT_OF_RANGE` when `bit_a` or `bit_b` is outside [0, 31]. | Nominal, discard-path, range-error, and NULL tests. |
| \anchor RND_010 RND_010  | `si32_rnd_bernoulli_q16_f` SHALL return SI32_TRUE with probability prob_q16 / 65536 and SI32_FALSE otherwise using a threshold comparison on the uniform random ticket. | Nominal and boundary tests. |
| \anchor RND_011 RND_011  | `si32_rnd_reservoir_step_f` SHALL perform one step of Knuth's reservoir sampling (Algorithm R, k=1), updating the reservoir to candidate with probability 1 / n. | Nominal, boundary, and NULL tests. |
| \anchor RND_012 RND_012  | `si32_rnd_seed_mix_f` SHALL improve the bit distribution of a raw seed value using a deterministic mixing transform and return the mixed seed. | Nominal and determinism tests. |
| \anchor RND_013 RND_013  | `si32_rnd_splitmix32_step_f` SHALL advance a SplitMix32 PRNG by one step and return the next pseudo-random value (which is also the new state). | Nominal and determinism tests. |
| \anchor RND_017 RND_017  | `si32_rnd_pcg_jump_f` SHALL advance a PCG-style PRNG state forward by delta steps using a closed-form jump function and return the resulting state. | Nominal, zero-delta, and determinism tests. |

### 9.58 RNG -- Range & Interpolation (22 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor RNG_001 RNG_001  | All range/interpolation functions SHALL produce correct clamp, lerp, map, and containment results for valid inputs. | Nominal test cases. |
| \anchor RNG_002 RNG_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor RNG_003 RNG_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for invalid ranges (lo > hi) and `SI32_ERROR_OVERFLOW` for interpolation overflow. | Error-path tests. |
| \anchor RNG_004 RNG_004  | Functions SHALL behave correctly at range boundaries, midpoint, and INT32_MIN/INT32_MAX ranges. | Boundary tests. |
| \anchor RNG_005 RNG_005  | `si32_rng_align_up_pow2_f` SHALL round a value up to the nearest power-of-two boundary and return SI32_ERROR_OVERFLOW when the result would exceed INT32_MAX. | Nominal, overflow, and alignment tests. |
| \anchor RNG_006 RNG_006  | `si32_rng_is_aligned_pow2_f` SHALL return SI32_TRUE when value is an exact multiple of a power-of-two boundary and SI32_FALSE otherwise, including for non-power-of-two alignment. | Nominal and false-path tests. |
| \anchor RNG_007 RNG_007  | `si32_rng_map_range_f` SHALL linearly map a value from [in_min, in_max] to [out_min, out_max] and return SI32_ERROR_DIVIDE_BY_ZERO when in_min == in_max. | Nominal, edge, and divide-by-zero tests. |
| \anchor RNG_008 RNG_008  | `si32_rng_wrap_range_f` SHALL wrap a value into the half-open interval [lo, hi) and return SI32_ERROR_DOMAIN when hi <= lo. | Nominal, negative, and domain tests. |
| \anchor RNG_009 RNG_009  | `si32_rng_distance_wrapped_f` SHALL compute the shortest circular distance between two values modulo period and return SI32_ERROR_DOMAIN when period <= 0. | Nominal, null, and domain tests. |
| \anchor RNG_010 RNG_010  | `si32_rng_next_multiple_f` SHALL return the smallest non-negative multiple of multiple that is >= value and return SI32_ERROR_DOMAIN when multiple <= 0. | Nominal, boundary, and domain tests. |
| \anchor RNG_011 RNG_011  | `si32_rng_smoothstep_i_f` SHALL compute the integer Hermite smoothstep between edge0 and edge1 and return SI32_ERROR_DOMAIN when edge0 >= edge1. | Nominal, coverage, and domain tests. |
| \anchor RNG_012 RNG_012  | `si32_rng_inverse_lerp_f` SHALL compute the interpolation parameter t such that lerp(a, b, t) == x and return SI32_ERROR_DIVIDE_BY_ZERO when a == b. | Nominal, overflow, and divide-by-zero tests. |
| \anchor RNG_013 RNG_013  | `si32_rng_bezier2_f` SHALL evaluate a quadratic Bezier curve at Q16 parameter t using De Casteljau's algorithm and return SI32_ERROR_OVERFLOW when intermediates exceed 64-bit range. | Nominal, null, and overflow tests. |
| \anchor RNG_014 RNG_014  | `si32_rng_within_tolerance_f` SHALL return SI32_TRUE when \|a - b\| <= tolerance and SI32_FALSE otherwise, with unsigned-safe difference computation. | Nominal and boundary tests. |
| \anchor RNG_015 RNG_015  | `si32_rng_map_range_clamp_f` SHALL map and clamp a value from one range to another, clamping the output to [out_min, out_max], and return SI32_ERROR_DIVIDE_BY_ZERO when in_min == in_max. | Nominal, null, and divide-by-zero tests. |
| \anchor RNG_016 RNG_016  | `si32_rng_lerp3_f` SHALL compute a barycentric weighted interpolation of three values and return SI32_ERROR_DIVIDE_BY_ZERO when w_total == 0. | Nominal, null, overflow, and divide-by-zero tests. |
| \anchor RNG_017 RNG_017  | `si32_rng_cubic_interp_f` SHALL evaluate a cubic Hermite spline at Q16 parameter t using 64-bit intermediates and return SI32_ERROR_OVERFLOW when the result exceeds INT32 range. | Nominal, null, and overflow tests. |
| \anchor RNG_018 RNG_018  | `si32_rng_wrap_range_inc_f` SHALL wrap a value into the inclusive interval [lo, hi] and return SI32_ERROR_DOMAIN when hi < lo. | Nominal, null, and domain tests. |
| \anchor RNG_026 RNG_026  | `si32_rng_ramp_f(value, slope, offset)` SHALL return `max(0, slope * value + offset)`, clamping to `[0, INT32_MAX]` using 64-bit intermediate arithmetic. | Nominal and boundary tests. |
| \anchor RNG_027 RNG_027  | `si32_rng_max_f` SHALL return the greater of two values with no overflow. | Nominal and boundary tests. |
| \anchor RNG_028 RNG_028  | `si32_rng_min_f` SHALL return the lesser of two values with no overflow. | Nominal and boundary tests. |
| \anchor RNG_029 RNG_029  | `si32_rng_step_f` SHALL return 0 when x < edge and 1 when x >= edge, implementing the Heaviside step function. | Nominal and boundary tests. |

### 9.59 RAT -- Rational Arithmetic (13 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor RAT_001 RAT_001  | All rational-arithmetic functions SHALL produce correct reduced-fraction results for valid inputs. | Nominal test cases. |
| \anchor RAT_002 RAT_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor RAT_003 RAT_003  | Functions SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero denominators and `SI32_ERROR_OVERFLOW` for results exceeding representable range. | Error-path tests. |
| \anchor RAT_004 RAT_004  | Functions SHALL behave correctly for 0/1, 1/1, INT32_MAX/1, and irreducible fractions. | Boundary tests. |
| \anchor RAT_005 RAT_005  | `si32_rat_sub_f` SHALL subtract two rational numbers using cross-multiplication, returning SI32_ERROR_OVERFLOW when the numerator or denominator would exceed 32-bit range. | Nominal and overflow tests. |
| \anchor RAT_006 RAT_006  | `si32_rat_mul_f` SHALL multiply two rational numbers with pre-reduction to prevent intermediate overflow, returning SI32_ERROR_OVERFLOW when the result cannot be represented. | Nominal, reduction, and overflow tests. |
| \anchor RAT_007 RAT_007  | `si32_rat_div_f` SHALL divide two rational numbers by inverting the divisor, returning SI32_ERROR_DIVIDE_BY_ZERO when the divisor numerator is zero. | Nominal, divide-by-zero, and overflow tests. |
| \anchor RAT_008 RAT_008  | `si32_rat_rescale_floor_f` SHALL rescale a rational to a new denominator rounding toward negative infinity, returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator. | Nominal, negative, and error tests. |
| \anchor RAT_009 RAT_009  | `si32_rat_rescale_ceil_f` SHALL rescale a rational to a new denominator rounding toward positive infinity, returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator. | Nominal, negative, and error tests. |
| \anchor RAT_010 RAT_010  | `si32_rat_rescale_nearest_f` SHALL rescale a rational to a new denominator rounding to nearest (ties away from zero), returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator. | Nominal, half, negative, and error tests. |
| \anchor RAT_011 RAT_011  | `si32_rat_rescale_bankers_f` SHALL rescale a rational to a new denominator using banker's rounding (ties to even), returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator. | Nominal, tie, and error tests. |
| \anchor RAT_012 RAT_012  | `si32_rat_mediant_f` SHALL compute the mediant fraction (a+c)/(b+d) of two rationals, returning SI32_ERROR_OVERFLOW for sum overflow. | Nominal, overflow, and zero-denominator tests. |
| \anchor RAT_013 RAT_013  | `si32_rat_best_rational_approx_q16_f` SHALL find the best rational approximation to a Q16 fixed-point value within max_denominator using the Stern-Brocot tree, returning SI32_ERROR_DOMAIN when max_denominator <= 0. | Nominal, pi-approximation, and domain tests. |

### 9.60 RED -- Redundancy Voting and Sensor Cross-Checking (15 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor RED_001 RED_001  | All redundancy functions SHALL produce correct voted/cross-checked results for valid inputs. | Nominal test cases. |
| \anchor RED_002 RED_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor RED_003 RED_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for disagreement beyond threshold and `SI32_ERROR_OUT_OF_RANGE` for invalid channel counts. | Error-path tests. |
| \anchor RED_004 RED_004  | Functions SHALL behave correctly for unanimous agreement, single-channel deviation, and maximum sensor values. | Boundary tests. |
| \anchor RED_005 RED_005  | `si32_red_outlier_index3_f` SHALL identify the index of the outlier in a three-channel set using pairwise agreement, returning SI32_ERROR_NOT_FOUND when all three channels agree within tolerance. | Nominal, null, and no-outlier tests. |
| \anchor RED_006 RED_006  | `si32_red_channel_disagreement_span_f` SHALL compute the maximum pairwise disagreement across count channels, returning SI32_ERROR_OUT_OF_RANGE for count < 1. | Nominal, null, overflow, and range tests. |
| \anchor RED_007 RED_007  | `si32_red_confidence_weighted_mean_q16_f` SHALL compute a Q16 confidence-weighted average across count channels, returning SI32_ERROR_DOMAIN when total weight is zero. | Nominal, null, range, and domain tests. |
| \anchor RED_008 RED_008  | `si32_red_confidence_update_q16_f` SHALL update a Q16 confidence level by a scaled delta, clamping the result to [0, SI32_Q16_ONE]. | Nominal and null tests. |
| \anchor RED_009 RED_009  | `si32_red_crosscheck_rate_f` SHALL compare two sensor values within tolerance and store SI32_TRUE or SI32_FALSE based on agreement. | Nominal and null tests. |
| \anchor RED_010 RED_010  | `si32_red_sensor_fuse_dual_q16_f` SHALL fuse two sensor channels weighted by Q16 confidence values, falling back to primary when channels diverge beyond tolerance_q16. | Nominal, divergence, null, and fallback tests. |
| \anchor RED_011 RED_011  | `si32_red_sensor_fuse_triple_median_f` SHALL select the median of three sensor channels as the fused output. | Nominal, null, and all-same tests. |
| \anchor RED_012 RED_012  | `si32_red_vote_2oo4_f` SHALL select the value agreed upon by at least one pair among four channels, returning SI32_ERROR_DOMAIN when no pair agrees within tolerance. | Nominal, no-agree, and null tests. |
| \anchor RED_013 RED_013  | `si32_red_vote_masked_f` SHALL perform majority voting across up to 32 channels using a validity bitmask, returning SI32_ERROR_DOMAIN when no majority exists. | Nominal, masked, majority, and range tests. |
| \anchor RED_014 RED_014  | `si32_red_disagreement_matrix_f` SHALL populate an N×N symmetric pairwise disagreement matrix for count channels, returning SI32_ERROR_OUT_OF_RANGE for count < 1 or > 32. | Nominal, null, and range tests. |
| \anchor RED_015 RED_015  | `si32_red_agreement_count_f` SHALL count the number of channel pairs that agree within tolerance, returning SI32_ERROR_OUT_OF_RANGE for count < 1. | Nominal, null, and range tests. |

### 9.61 SS -- Safe-State Enforcement and Dwell-Time Primitives (8 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SS_001 SS_001  | All safe-state functions SHALL produce correct transition decisions and dwell-time results for valid inputs. | Nominal test cases. |
| \anchor SS_002 SS_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor SS_003 SS_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for premature exit attempts and invalid dwell parameters. | Error-path tests. |
| \anchor SS_004 SS_004  | Functions SHALL behave correctly at dwell-time=0, dwell-time=MAX, and immediate safe-state entry. | Boundary tests. |
| \anchor SS_005 SS_005  | `si32_ss_is_safe_f` SHALL return `SI32_TRUE` for all states designated safe in the transition table, and `SI32_FALSE` otherwise. | Nominal and boundary test cases. |
| \anchor SS_006 SS_006  | `si32_ss_guard_and_f` SHALL return `SI32_TRUE` if and only if both input conditions are `SI32_TRUE`. | Exhaustive two-input truth-table test. |
| \anchor SS_007 SS_007  | `si32_ss_guard_or_f` SHALL return `SI32_TRUE` if at least one input condition is `SI32_TRUE`. | Exhaustive two-input truth-table test. |
| \anchor SS_008 SS_008  | `si32_ss_recheck_budget_f` SHALL return the correct remaining tick budget and decrement correctly at each call; SHALL return `SI32_ERROR_INVALID_ARGUMENT` when `max_dwell_ticks < 0`. | Nominal, error-path, and boundary tests. |

### 9.62 SCH -- Scheduling, Jitter, and Budget Helpers (18 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SCH_001 SCH_001  | All scheduling functions SHALL produce correct deadline, jitter, and budget results for valid inputs. | Nominal test cases. |
| \anchor SCH_002 SCH_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor SCH_003 SCH_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for time accumulation overflow and `SI32_ERROR_INVALID_ARGUMENT` for zero period. | Error-path tests. |
| \anchor SCH_004 SCH_004  | Functions SHALL behave correctly at zero jitter, maximum period, and budget exhaustion boundary. | Boundary tests. |
| \anchor SCH_005 SCH_005  | `si32_sch_slot_index_f` SHALL return the correct slot index for valid epoch, period, and count inputs; SHALL return `SI32_ERROR_INVALID_ARGUMENT` or `SI32_ERROR_DOMAIN` for invalid inputs. | Nominal, boundary, and error-path tests. |
| \anchor SCH_006 SCH_006  | `si32_sch_budget_consume_f` SHALL decrement the budget by the exact cost and return `SI32_ERROR_DOMAIN` when cost exceeds remaining budget. | Nominal and error-path tests. |
| \anchor SCH_007 SCH_007  | `si32_sch_budget_replenish_f` SHALL increase the budget by refill clamped to capacity; SHALL return `SI32_ERROR_DOMAIN` for non-positive capacity. | Nominal, saturation, and error-path tests. |
| \anchor SCH_008 SCH_008  | `si32_sch_age_of_information_f` SHALL return `0` when `now < sample_time`; otherwise it SHALL return `now - sample_time` as the non-negative age; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output. | Nominal, boundary (now < sample_time), and null-pointer tests. |
| \anchor SCH_009 SCH_009  | `si32_sch_timestamp_fresh_f` SHALL return `SI32_TRUE` when `(now - sample_time) <= max_age`, `SI32_FALSE` otherwise. | Nominal and boundary tests. |
| \anchor SCH_010 SCH_010  | `si32_sch_hyperperiod_lcm_f` SHALL return the exact LCM of all periods; SHALL return `SI32_ERROR_OVERFLOW` when the LCM exceeds `INT32_MAX`; SHALL return `SI32_ERROR_DOMAIN` for any zero period. | Nominal, overflow, and error-path tests. |
| \anchor SCH_011 SCH_011  | `si32_sch_period_miss_count_f` SHALL return the number of missed periods; SHALL return `SI32_ERROR_DOMAIN` for zero or negative period. | Nominal, zero-miss, and error-path tests. |
| \anchor SCH_012 SCH_012  | `si32_sch_backoff_exp2_f` SHALL return a delay clamped to `cap_delay` for any exponent; SHALL return `SI32_ERROR_DOMAIN` for invalid bound relationships. | Nominal, saturation, and error-path tests. |
| \anchor SCH_013 SCH_013  | `si32_sch_phase_error_mod_f` SHALL return the signed phase error in `(-period/2, period/2]`; SHALL return `SI32_ERROR_DOMAIN` for zero or negative period. | Nominal, wrap-around, and error-path tests. |
| \anchor SCH_014 SCH_014  | `si32_sch_schedule_slack_f` SHALL return `deadline - (now + wcet)`; the result is defined for negative slack (deadline already missed); SHALL return `SI32_ERROR_NULL_POINTER` for NULL output. | Nominal and negative-slack tests. |
| \anchor SCH_015 SCH_015  | `si32_sch_tdm_slot_f` SHALL return the correct slot index for the current frame time; SHALL return `SI32_ERROR_DOMAIN` for non-positive `num_slots` or `slot_duration`. | Nominal, zero-offset, and error-path tests. |
| \anchor SCH_016 SCH_016  | `si32_sch_utilization_sum_q16_f` SHALL return the sum of `wcet_i / period_i` in Q16 format; SHALL return `SI32_ERROR_OVERFLOW` when the total utilization exceeds 100% (65536 Q16) or when the running sum underflows INT32_MIN. | Nominal, overflow, underflow, and boundary tests. |
| \anchor SCH_017 SCH_017  | `si32_sch_overrun_step_f` SHALL set `*tripped = SI32_TRUE` when accumulated overrun reaches threshold; SHALL return `SI32_ERROR_DOMAIN` for non-positive threshold. | Nominal, threshold, and error-path tests. |
| \anchor SCH_018 SCH_018  | `si32_sch_earliest_deadline_f` SHALL return the index of the task with the smallest deadline; SHALL return `SI32_ERROR_OUT_OF_RANGE` for empty task set. | Nominal, single-task, and error-path tests. |

### 9.63 SEC -- SECDED (39,32) ECC (10 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SEC_001 SEC_001  | All SECDED functions SHALL produce correct syndrome, encode, and correction results for valid inputs. | Nominal test cases with known-error patterns. |
| \anchor SEC_002 SEC_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor SEC_003 SEC_003  | `si32_sec_correct_32_f` SHALL return `SI32_SUCCESS` for structurally valid inputs and report an uncorrectable double-bit error by setting `*is_double_error` to `SI32_TRUE`; on double-bit detection, `*corrected` is set to the input `data` word unchanged. `SI32_ERROR_NULL_POINTER` is returned for NULL pointer arguments. | Error-path tests. |
| \anchor SEC_004 SEC_004  | Functions SHALL behave correctly for zero data, all-ones data, and every single-bit error position. | Boundary tests. |
| \anchor SEC_005 SEC_005  | `si32_sec_is_double_error_f` SHALL return `SI32_TRUE` when syndrome is non-zero and overall parity is even (indicating a double-bit error). | Nominal test with known double-error vectors. |
| \anchor SEC_006 SEC_006  | `si32_sec_is_single_error_f` SHALL return `SI32_TRUE` when syndrome is non-zero and overall parity is odd (indicating a correctable single-bit error). | Nominal test with known single-error vectors. |
| \anchor SEC_007 SEC_007  | `si32_sec_ecc_only_error_f` SHALL return `SI32_TRUE` when the syndrome identifies an ECC-check-bit position, indicating no data-bit corruption. | Nominal test with known ECC-only-error vectors. |
| \anchor SEC_008 SEC_008  | `si32_sec_count_errors_f` SHALL set `*result` to 0 (no error), 1 (single-bit), or 2 (double-bit) based on the syndrome and overall parity; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output. | Nominal and error-path tests for all three outcomes. |
| \anchor SEC_009 SEC_009  | `si32_sec_encode_16_f` SHALL compute the correct SECDED check bits for any 16-bit data word; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output. | Nominal tests with known 16-bit encode vectors. |
| \anchor SEC_010 SEC_010  | `si32_sec_flip_bit_f` SHALL invert bit `bit_pos` in a 32-bit data word; SHALL return `SI32_ERROR_OUT_OF_RANGE` for `bit_pos` outside [0, 31]; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output. | Nominal, boundary (0 and 31), and error-path tests. |

### 9.64 SER -- Serialization (23 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SER_001 SER_001  | `si32_ser_zigzag_encode_f` SHALL map signed integers to unsigned using ZigZag encoding; result is deterministic for all inputs. | Nominal and boundary tests. |
| \anchor SER_002 SER_002  | `si32_ser_zigzag_decode_f` SHALL reconstruct the original signed integer from a ZigZag-encoded unsigned value. | Nominal and boundary tests. |
| \anchor SER_003 SER_003  | `si32_ser_varint_size_u32_f` SHALL return the number of bytes required to encode an unsigned value as a variable-length integer (1–5 bytes). | Nominal and boundary tests. |
| \anchor SER_004 SER_004  | `si32_ser_varint_encode_u32_f` SHALL encode a 32-bit unsigned integer into a byte buffer using LEB128 format; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output; SHALL return `SI32_ERROR_OUT_OF_RANGE` for insufficient buffer space. | Nominal, error-path, and boundary tests. |
| \anchor SER_005 SER_005  | `si32_ser_varint_encode_si32_f` SHALL encode a signed integer using ZigZag + LEB128; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output; SHALL return `SI32_ERROR_OUT_OF_RANGE` for insufficient buffer space. | Nominal, error-path, and boundary tests. |
| \anchor SER_006 SER_006  | `si32_ser_varint_decode_u32_f` SHALL decode a LEB128 unsigned varint from a byte buffer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for values exceeding 32 bits; SHALL return `SI32_ERROR_TRUNCATED` for incomplete encoding. | Nominal, error-path, and boundary tests. |
| \anchor SER_007 SER_007  | `si32_ser_varint_decode_si32_f` SHALL decode a ZigZag+LEB128 signed varint; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for values exceeding 32 bits; SHALL return `SI32_ERROR_TRUNCATED` for incomplete encoding. | Nominal, error-path, and boundary tests. |
| \anchor SER_008 SER_008  | `si32_ser_bitstream_get_f` SHALL extract a bit field of width `width` from a bit stream at `bit_offset`; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds access. | Nominal, error-path, and boundary tests. |
| \anchor SER_009 SER_009  | `si32_ser_bitstream_put_f` SHALL insert a bit field of width `width` into a bit stream at `bit_offset`; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds access. | Nominal, error-path, and boundary tests. |
| \anchor SER_010 SER_010  | `si32_ser_packed_u32_get_be_f` SHALL read a packed big-endian unsigned 32-bit value from a byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SER_011 SER_011  | `si32_ser_packed_u32_put_be_f` SHALL write a packed big-endian unsigned 32-bit value into a byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SER_012 SER_012  | `si32_ser_tlv_next_f` SHALL advance to the next TLV entry in a buffer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for access past buffer; SHALL return `SI32_ERROR_TRUNCATED` for incomplete entry. | Nominal, error-path, and boundary tests. |
| \anchor SER_013 SER_013  | `si32_ser_tlv_skip_f` SHALL skip a TLV entry and advance the offset; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for access past buffer; SHALL return `SI32_ERROR_TRUNCATED` for incomplete entry. | Nominal, error-path, and boundary tests. |
| \anchor SER_014 SER_014  | `si32_ser_bitstream_align_up_f` SHALL advance a bit stream offset to the next `align_bits`-aligned boundary; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero alignment. | Nominal, error-path, and boundary tests. |
| \anchor SER_015 SER_015  | `si32_ser_packed_field_get_f` SHALL extract a packed field using a field descriptor; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid field bounds. | Nominal, error-path, and boundary tests. |
| \anchor SER_016 SER_016  | `si32_ser_packed_field_put_f` SHALL insert a value into a packed field using a field descriptor; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid field bounds. | Nominal, error-path, and boundary tests. |
| \anchor SER_017 SER_017  | `si32_ser_varint_decode_bounded_f` SHALL decode a varint and enforce a maximum decoded value; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` if decoded value exceeds `max_value`; SHALL return `SI32_ERROR_OVERFLOW` or `SI32_ERROR_TRUNCATED` for malformed input; on success, `*value` SHALL be `<= max_value`. | Nominal, error-path, and boundary tests. |
| \anchor SER_018 SER_018  | `si32_ser_checksum_window_update_f` SHALL update a running checksum over a sliding window of bytes; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SER_019 SER_019  | `si32_ser_le32_encode_f` SHALL encode a 32-bit integer into a 4-byte little-endian byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SER_020 SER_020  | `si32_ser_le32_decode_f` SHALL decode a 4-byte little-endian byte array into a 32-bit integer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SER_021 SER_021  | `si32_ser_le16_encode_f` SHALL encode a 16-bit integer into a 2-byte little-endian byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SER_022 SER_022  | `si32_ser_le16_decode_f` SHALL decode a 2-byte little-endian byte array into a 16-bit integer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SER_023 SER_023  | `si32_ser_additive_checksum_f` SHALL compute an additive checksum over an array of bytes in O(n); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |

### 9.65 SIG -- Signal Processing (42 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SIG_001 SIG_001  | `si32_sig_biquad_step_q16_f` SHALL advance one biquad filter step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_002 SIG_002  | `si32_sig_fir_tap_q16_f` SHALL compute one FIR filter tap accumulation in Q16; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_003 SIG_003  | `si32_sig_ema_step_q16_f` SHALL advance one exponential moving average step in Q16; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_004 SIG_004  | `si32_sig_moving_sum_step_f` SHALL advance one moving-sum step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_005 SIG_005  | `si32_sig_peak_hold_step_f` SHALL update a peak detector holding the maximum value seen; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_006 SIG_006  | `si32_sig_zero_crossing_f` SHALL detect a sign change between successive samples; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_007 SIG_007  | `si32_sig_zc_count_step_f` SHALL increment a zero-crossing counter when a crossing is detected; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_008 SIG_008  | `si32_sig_schmitt_trigger_f` SHALL apply Schmitt trigger hysteresis and return the new output state; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_009 SIG_009  | `si32_sig_cordic_rotate_step_f` SHALL perform one CORDIC rotation step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for iteration index > 15. | Nominal, error-path, and boundary tests. |
| \anchor SIG_010 SIG_010  | `si32_sig_goertzel_step_f` SHALL advance one Goertzel filter step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_011 SIG_011  | `si32_sig_goertzel_mag_sq_q16_f` SHALL compute the squared magnitude of a Goertzel result in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_012 SIG_012  | `si32_sig_fft_butterfly_q16_f` SHALL compute one FFT butterfly operation in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_013 SIG_013  | `si32_sig_bit_rev_index_f` SHALL compute the bit-reversed index for a given log2 size; SHALL return `SI32_ERROR_OUT_OF_RANGE` when `i < 0` or `i >= (1 << log2n)`, or when `log2n` is outside [1, 30]. | Nominal, error-path (i<0, i>=N, log2n invalid), and boundary tests. |
| \anchor SIG_014 SIG_014  | `si32_sig_wht_butterfly_f` SHALL compute one Walsh-Hadamard transform butterfly; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_015 SIG_015  | `si32_sig_nco_step_f` SHALL advance a numerically controlled oscillator phase accumulator; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_016 SIG_016  | `si32_sig_sin_lut8_f` SHALL return a Q16 sine approximation using an 8-bit lookup table; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_017 SIG_017  | `si32_sig_cos_lut8_f` SHALL return a Q16 cosine approximation using an 8-bit lookup table; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_018 SIG_018  | `si32_sig_atan2_q16_f` SHALL compute the Q16 arctangent of y/x; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_019 SIG_019  | `si32_sig_rms_accumulate_f` SHALL accumulate a squared sample for RMS computation; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for accumulator saturation. | Nominal, error-path, and boundary tests. |
| \anchor SIG_020 SIG_020  | `si32_sig_dtmf_decode_f` SHALL decode a DTMF tone pair from two Goertzel magnitudes; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_021 SIG_021  | `si32_sig_median_filter3_f` SHALL return the median of three values; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_022 SIG_022  | `si32_sig_dc_block_step_q16_f` SHALL advance one DC-blocking filter step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_023 SIG_023  | `si32_sig_agc_step_q16_f` SHALL advance one AGC gain step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_024 SIG_024  | `si32_sig_slew_rate_limit_f` SHALL apply slew-rate limiting to a signal sample; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_025 SIG_025  | `si32_sig_resonator_step_q16_f` SHALL advance one resonator filter step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_026 SIG_026  | `si32_sig_window_hann_q16_f` SHALL compute a Hann window coefficient array in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero window length. | Nominal, error-path, and boundary tests. |
| \anchor SIG_027 SIG_027  | `si32_sig_window_hamming_q16_f` SHALL compute a Hamming window coefficient array in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero window length. | Nominal, error-path, and boundary tests. |
| \anchor SIG_028 SIG_028  | `si32_sig_crest_factor_sq_f` SHALL compute the squared crest factor from peak and RMS-squared values; returns -1 for zero or negative RMS. | Nominal and boundary tests. |
| \anchor SIG_029 SIG_029  | `si32_sig_energy_accumulate_f` SHALL accumulate signal energy (squared sample); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for accumulator saturation. | Nominal, error-path, and boundary tests. |
| \anchor SIG_030 SIG_030  | `si32_sig_corr_step_f` SHALL accumulate one cross-correlation product step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for accumulator saturation. | Nominal, error-path, and boundary tests. |
| \anchor SIG_031 SIG_031  | `si32_sig_resample_linear_step_f` SHALL advance one linear resampling step using fractional interpolation; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_032 SIG_032  | `si32_sig_pll_step_q16_f` SHALL advance one phase-locked loop step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_033 SIG_033  | `si32_sig_iq_magnitude_sq_f` SHALL compute the squared magnitude of an I/Q sample pair; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for magnitude overflow. | Nominal, error-path, and boundary tests. |
| \anchor SIG_034 SIG_034  | `si32_sig_iq_phase_q16_f` SHALL compute the Q16 phase angle of an I/Q sample pair; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_035 SIG_035  | `si32_sig_window_blackman_q16_f` SHALL compute a Blackman window coefficient array in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero window length. | Nominal, error-path, and boundary tests. |
| \anchor SIG_036 SIG_036  | `si32_sig_dc_estimator_step_q16_f` SHALL advance one DC estimator step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_037 SIG_037  | `si32_sig_rms_finalize_q16_f` SHALL finalize an RMS computation from accumulated squares and count in O(n); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero count. | Nominal, error-path, and boundary tests. |
| \anchor SIG_038 SIG_038  | `si32_sig_notch_step_q16_f` SHALL advance one IIR notch filter step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SIG_039 SIG_039  | `si32_sig_median5_f` SHALL return the median of five values; result is deterministic. | Nominal and boundary tests. |
| \anchor SIG_040 SIG_040  | `si32_sig_variance_welford_step_f` SHALL advance one Welford online variance step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero count. | Nominal, error-path, and boundary tests. |
| \anchor SIG_041 SIG_041  | `si32_sig_quantize_dither_f` SHALL quantize with triangular dithering; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid bit width. | Nominal, error-path, and boundary tests. |
| \anchor SIG_042 SIG_042  | `si32_sig_envelope_step_q16_f` SHALL advance one envelope follower step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |

### 9.66 SLW -- Rate Limiting and Slew Control (10 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SLW_001 SLW_001  | All slew-control functions SHALL produce correct rate-limited output transitions for valid inputs. | Nominal test cases. |
| \anchor SLW_002 SLW_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor SLW_003 SLW_003  | Functions SHALL return `SI32_ERROR_INVALID_ARGUMENT` for zero or negative rate limits. | Error-path tests. |
| \anchor SLW_004 SLW_004  | Functions SHALL behave correctly at zero rate change, maximum step, and target already reached. | Boundary tests. |
| \anchor SLW_005 SLW_005  | `si32_slw_ramp_finished_f` SHALL return `SI32_TRUE` if \|current - target\| <= tolerance, `SI32_FALSE` otherwise; result is deterministic. | Nominal and boundary tests. |
| \anchor SLW_006 SLW_006  | `si32_slw_limit_step_q16_f` SHALL advance one Q16 slew-rate-limited step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SLW_007 SLW_007  | `si32_slw_clamp_rate_f` SHALL clamp the rate of change to a maximum absolute rate; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SLW_008 SLW_008  | `si32_slw_delta_f` SHALL compute the bounded delta between current and target values; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SLW_009 SLW_009  | `si32_slw_steps_to_target_f` SHALL compute the number of steps required to reach a target value at a given rate; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |
| \anchor SLW_010 SLW_010  | `si32_slw_ramp_position_f` SHALL compute the ramp output value at a given step along a defined ramp; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal and boundary tests. |

### 9.67 SPC -- Space and Aerospace Protocol Helpers (9 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SPC_001 SPC_001  | `si32_spc_ccsds_version_f` SHALL extract the 3-bit CCSDS version field from the primary header word; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor SPC_002 SPC_002  | `si32_spc_ccsds_apid_f` SHALL extract the 11-bit APID from the primary header word; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor SPC_003 SPC_003  | `si32_spc_ccsds_seq_ok_f` SHALL return `SI32_TRUE` when the modular sequence delta equals the expected increment; `SI32_FALSE` on gap or repeat. | Nominal, gap, and rollover tests. |
| \anchor SPC_004 SPC_004  | `si32_spc_ccsds_length_ok_f` SHALL return `SI32_TRUE` when the data length field is non-negative and the implied payload does not exceed the maximum; `SI32_FALSE` otherwise. | Nominal, overflow, and boundary tests. |
| \anchor SPC_005 SPC_005  | `si32_spc_spw_logical_addr_ok_f` SHALL return `SI32_TRUE` for addresses in [0, 254]; `SI32_FALSE` for 255 (broadcast) and negative values. | Nominal and boundary tests. |
| \anchor SPC_006 SPC_006  | `si32_spc_spw_rmap_crc8_step_f` SHALL advance the RMAP CRC-8 accumulator by one byte using polynomial 0x07. | Nominal and multi-byte roundtrip tests. |
| \anchor SPC_007 SPC_007  | `si32_spc_a653_window_ok_f` SHALL return `SI32_TRUE` when the partition window fits within the minor frame and has positive duration; `SI32_FALSE` otherwise. | Nominal and boundary tests. |
| \anchor SPC_008 SPC_008  | `si32_spc_a653_budget_remaining_f` SHALL compute the remaining ticks clamped to zero; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal, clamp, and NULL-pointer tests. |
| \anchor SPC_009 SPC_009  | `si32_spc_tm_seq_gap_f` SHALL return `SI32_TRUE` when the telemetry frame sequence modular delta is not 1; `SI32_FALSE` on correct increment. | Nominal, gap, and wraparound tests. |

### 9.68 STK -- Stack and Memory Region Protection (9 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor STK_001 STK_001  | `si32_stk_canary_init_f` SHALL write the pattern into the canary word; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer, `SI32_ERROR_DOMAIN` for zero pattern. | Nominal, NULL-pointer, and domain tests. |
| \anchor STK_002 STK_002  | `si32_stk_canary_ok_f` SHALL return `SI32_TRUE` when the canary equals the expected pattern; `SI32_FALSE` on mismatch. | Nominal and corruption tests. |
| \anchor STK_003 STK_003  | `si32_stk_regions_overlap_f` SHALL return `SI32_TRUE` when two memory regions share at least one byte; `SI32_FALSE` when disjoint. | Nominal, adjacent, and overflow-safe boundary tests. |
| \anchor STK_004 STK_004  | `si32_stk_region_contained_f` SHALL return `SI32_TRUE` when the inner region is fully within the container; `SI32_FALSE` otherwise. | Nominal and boundary tests. |
| \anchor STK_005 STK_005  | `si32_stk_hwm_update_f` SHALL update the high-water-mark if the current usage exceeds it; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer, `SI32_ERROR_DOMAIN` for negative usage. | Nominal, NULL-pointer, and domain tests. |
| \anchor STK_006 STK_006  | `si32_stk_budget_exceeded_f` SHALL return `SI32_TRUE` when current usage exceeds the budget; `SI32_FALSE` otherwise. | Nominal and boundary tests. |
| \anchor STK_007 STK_007  | `si32_stk_fill_remaining_f` SHALL count words still holding the fill pattern from the buffer start; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, all-intact, and partial-corruption tests. |
| \anchor STK_008 STK_008  | `si32_stk_frame_valid_f` SHALL return `SI32_TRUE` when frame_base >= 0, frame_size > 0, and their sum does not overflow; `SI32_FALSE` otherwise. | Nominal, zero-size, and overflow boundary tests. |
| \anchor STK_009 STK_009  | `si32_stk_guard_intact_count_f` SHALL count consecutive intact guard words from the buffer start; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, all-intact, and first-word-broken tests. |

### 9.69 STA -- Statistics (25 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor STA_001 STA_001  | `si32_sta_sum_array_f` SHALL accumulate array values into a 64-bit sum and return the 32-bit result; SHALL return `SI32_ERROR_OVERFLOW` on range excess, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, overflow, and NULL-pointer tests. |
| \anchor STA_002 STA_002  | `si32_sta_mean_array_f` SHALL compute the truncated integer mean; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, zero-count, and NULL-pointer tests. |
| \anchor STA_003 STA_003  | `si32_sta_minmax_array_f` SHALL find the minimum and maximum values in a single pass; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, single-element, and NULL-pointer tests. |
| \anchor STA_004 STA_004  | `si32_sta_welford_init_q16_f` SHALL zero-initialise the Welford accumulator state; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal and NULL-pointer tests. |
| \anchor STA_005 STA_005  | `si32_sta_welford_update_q16_f` SHALL update mean and M2 in Q16; SHALL return `SI32_ERROR_OVERFLOW` on accumulator overflow, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, overflow, and NULL-pointer tests. |
| \anchor STA_006 STA_006  | `si32_sta_welford_variance_q16_f` SHALL compute the sample variance (Bessel-corrected) in Q16; SHALL return `SI32_ERROR_DOMAIN` when count < 2, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, insufficient-count, and NULL-pointer tests. |
| \anchor STA_007 STA_007  | `si32_sta_stddev_q16_f` SHALL compute the integer-approximated standard deviation in Q16; SHALL return `SI32_ERROR_DOMAIN` when count < 2, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, insufficient-count, and NULL-pointer tests. |
| \anchor STA_008 STA_008  | `si32_sta_median_sorted_f` SHALL return the middle element for odd count and the average of the two middle elements for even count; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal odd/even, single-element, and NULL-pointer tests. |
| \anchor STA_009 STA_009  | `si32_sta_percentile_sorted_q16_f` SHALL return the linearly interpolated percentile value in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, boundary percentile, and NULL-pointer tests. |
| \anchor STA_010 STA_010  | `si32_sta_trimmed_mean_sorted_f` SHALL compute the mean excluding the outer trim_each_side elements; SHALL return `SI32_ERROR_OUT_OF_RANGE` or `SI32_ERROR_DIVIDE_BY_ZERO` on invalid trim, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, trim-exceeds-count, and NULL-pointer tests. |
| \anchor STA_011 STA_011  | `si32_sta_mad_sorted_f` SHALL compute the median absolute deviation for arrays up to 32 elements; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero or oversized count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, boundary size, and NULL-pointer tests. |
| \anchor STA_012 STA_012  | `si32_sta_histogram_cdf_step_f` SHALL compute the normalised cumulative value in Q16; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero bin_count, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, zero-bins, and NULL-pointer tests. |
| \anchor STA_013 STA_013  | `si32_sta_covariance_q16_f` SHALL compute the sample covariance in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_OVERFLOW` on accumulator overflow, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, edge count, overflow, and NULL-pointer tests. |
| \anchor STA_014 STA_014  | `si32_sta_correlation_q16_f` SHALL compute the Pearson correlation coefficient in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_DIVIDE_BY_ZERO` for zero variance, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, constant series, and NULL-pointer tests. |
| \anchor STA_015 STA_015  | `si32_sta_linear_regression_q16_f` SHALL compute the OLS slope and intercept in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_DIVIDE_BY_ZERO` for zero denominator, `SI32_ERROR_OVERFLOW` on accumulator overflow, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, collinear input, overflow, and NULL-pointer tests. |
| \anchor STA_016 STA_016  | `si32_sta_iqr_sorted_f` SHALL compute Q3 minus Q1 from sorted data; SHALL return `SI32_ERROR_OUT_OF_RANGE` for insufficient count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, small array, and NULL-pointer tests. |
| \anchor STA_017 STA_017  | `si32_sta_quartile_sorted_f` SHALL compute Q1, Q2, or Q3 for quartile_index in {1, 2, 3}; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid count or index, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, invalid index, and NULL-pointer tests. |
| \anchor STA_018 STA_018  | `si32_sta_percentile_rank_sorted_f` SHALL compute the percentile rank of a value as count_below / count in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, boundary rank, and NULL-pointer tests. |
| \anchor STA_019 STA_019  | `si32_sta_zscore_q16_f` SHALL compute the z-score in Q16; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero stddev, `SI32_ERROR_OVERFLOW` on intermediate overflow, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, zero-stddev, overflow, and NULL-pointer tests. |
| \anchor STA_020 STA_020  | `si32_sta_ewma_step_q16_f` SHALL advance the exponentially weighted moving average by one sample in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, saturation, and NULL-pointer tests. |
| \anchor STA_021 STA_021  | `si32_sta_ewvar_step_q16_f` SHALL advance both the exponentially weighted mean and variance by one sample in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, saturation, and NULL-pointer tests. |
| \anchor STA_022 STA_022  | `si32_sta_mode_from_histogram_f` SHALL return the index of the highest bin; ties resolved by first occurrence; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero bin_count, `SI32_ERROR_NULL_POINTER` for NULL pointers. | Nominal, tie, and NULL-pointer tests. |
| \anchor STA_023 STA_023  | `si32_sta_cusum_step_f` SHALL advance the one-sided CUSUM accumulator; SHALL return `SI32_ERROR_DOMAIN` for negative slack, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, domain, and NULL-pointer tests. |
| \anchor STA_024 STA_024  | `si32_sta_threshold_crossed_f` SHALL return `SI32_TRUE` on a rising or falling threshold crossing; `SI32_FALSE` if no crossing occurred. | Rising, falling, no-crossing, and boundary tests. |
| \anchor STA_025 STA_025  | `si32_sta_histogram_bucket_f` SHALL map a value to a bucket index clamped to [0, bucket_count-1]; SHALL return `SI32_ERROR_DOMAIN` for non-positive bucket_width or bucket_count, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, clamp, domain, and NULL-pointer tests. |

### 9.70 SUP -- Watchdog, Freshness, and Data Supervision (18 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor SUP_001 SUP_001  | All supervision functions SHALL produce correct freshness, timeout, and alive-status results for valid inputs. | Nominal test cases. |
| \anchor SUP_002 SUP_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor SUP_003 SUP_003  | Functions SHALL return `SI32_ERROR_DOMAIN` for stale data detection and `SI32_ERROR_INVALID_ARGUMENT` for invalid timeout parameters. | Error-path tests. |
| \anchor SUP_004 SUP_004  | Functions SHALL behave correctly at freshness=0, timeout expiry boundary, and maximum sequence counter. | Boundary tests. |
| \anchor SUP_005 SUP_005  | `si32_sup_sequence_counter_next_f` SHALL return (counter + 1) % modulus; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for modulus <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, error-path, and NULL-pointer tests. |
| \anchor SUP_006 SUP_006  | `si32_sup_sequence_counter_delta_f` SHALL return (current - previous + modulus) % modulus; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for modulus <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, wrap, error-path, and NULL-pointer tests. |
| \anchor SUP_007 SUP_007  | `si32_sup_sequence_counter_valid_f` SHALL return `SI32_TRUE` when 0 < delta <= max_skip; `SI32_FALSE` otherwise. | Nominal, exact boundary, and skip-exceeded tests. |
| \anchor SUP_008 SUP_008  | `si32_sup_stale_data_f` SHALL return `SI32_TRUE` when (now - sample_time) > max_age; `SI32_FALSE` otherwise. | Fresh, stale, and boundary tests. |
| \anchor SUP_009 SUP_009  | `si32_sup_stuck_signal_step_f` SHALL increment same_count when \|current - previous\| <= deadband; SHALL set result to `SI32_TRUE` when same_count >= threshold; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative deadband or threshold, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, threshold-trip, error-path, and NULL-pointer tests. |
| \anchor SUP_010 SUP_010  | `si32_sup_glitch_filter_step_f` SHALL update accepted when stable_count reaches required_count; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative tolerance or required_count, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, stable, glitch, error-path, and NULL-pointer tests. |
| \anchor SUP_011 SUP_011  | `si32_sup_debounce_ticks_step_f` SHALL transition state after reaching on_ticks or off_ticks; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative on_ticks or off_ticks, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Set, clear, hold, error-path, and NULL-pointer tests. |
| \anchor SUP_012 SUP_012  | `si32_sup_monoflop_step_f` SHALL reload counter to hold_ticks on trigger and decrement each step; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative hold_ticks, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Trigger, hold, expire, error-path, and NULL-pointer tests. |
| \anchor SUP_013 SUP_013  | `si32_sup_trip_counter_step_f` SHALL increment counter on event, clear on clear, and set result to `SI32_TRUE` when counter >= limit; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative limit, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, trip, clear, error-path, and NULL-pointer tests. |
| \anchor SUP_014 SUP_014  | `si32_sup_data_loss_ratio_q16_f` SHALL compute (expected - received) * 65536 / expected and clamp the result to [INT32_MIN, INT32_MAX]; a negative result indicates over-delivery (received > expected); SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for expected == 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, zero-loss, full-loss, over-delivery (negative result), and error-path tests. |
| \anchor SUP_015 SUP_015  | `si32_sup_hysteresis_step_f` SHALL implement a Schmitt-trigger comparator; SHALL return `SI32_ERROR_DOMAIN` for lo > hi, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Set, clear, hold, domain-error, and NULL-pointer tests. |
| \anchor SUP_016 SUP_016  | `si32_sup_window_comparator_f` SHALL return `SI32_TRUE` if lo <= value <= hi; `SI32_FALSE` otherwise. | Inside, outside, and boundary tests. |
| \anchor SUP_017 SUP_017  | `si32_sup_rate_plausibility_f` SHALL return `SI32_TRUE` if \|curr - prev\| <= max_change; `SI32_FALSE` otherwise. | Plausible, implausible, and boundary tests. |
| \anchor SUP_018 SUP_018  | `si32_sup_nmr_vote_f` SHALL return the majority-voted value from N channels within tolerance; SHALL return `SI32_ERROR_DOMAIN` for no majority, `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Majority, tie, no-majority, count-error, and NULL-pointer tests. |

### 9.71 TIM -- Time and Counters (21 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor TIM_001 TIM_001  | All time functions SHALL produce correct elapsed-time, deadline, and counter results for valid inputs. | Nominal test cases. |
| \anchor TIM_002 TIM_002  | All functions accepting pointer parameters SHALL return `SI32_ERROR_NULL_POINTER` when any pointer is NULL. | NULL pointer tests. |
| \anchor TIM_003 TIM_003  | Functions SHALL return `SI32_ERROR_OVERFLOW` for time accumulation overflow, `SI32_ERROR_DIVIDE_BY_ZERO` for zero rate parameters, and `SI32_ERROR_DOMAIN` for invalid duration values. | Error-path tests. |
| \anchor TIM_004 TIM_004  | Functions SHALL behave correctly at time=0, counter wraparound (UINT32_MAX), and minimum tick resolution. | Boundary tests. |
| \anchor TIM_005 TIM_005  | `si32_tim_periodic_next_f` SHALL compute the next multiple of period after now; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, period-error, and NULL-pointer tests. |
| \anchor TIM_006 TIM_006  | `si32_tim_align_period_floor_f` SHALL compute floor(tick / period) * period; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_OVERFLOW` when the floor result is below INT32_MIN, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, boundary, overflow, period-error, and NULL-pointer tests. |
| \anchor TIM_007 TIM_007  | `si32_tim_align_period_ceil_f` SHALL compute ceil(tick / period) * period; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer, `SI32_ERROR_OVERFLOW` when the aligned result exceeds INT32_MAX. | Nominal, boundary, overflow, period-error, and NULL-pointer tests. |
| \anchor TIM_008 TIM_008  | `si32_tim_phase_accumulate_f` SHALL advance phase by increment modulo modulus; SHALL return `SI32_ERROR_DOMAIN` for modulus <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, wrap, domain-error, and NULL-pointer tests. |
| \anchor TIM_009 TIM_009  | `si32_tim_timer_remaining_f` SHALL return max(deadline - now, 0) using unsigned subtraction; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, expired, zero, and NULL-pointer tests. |
| \anchor TIM_010 TIM_010  | `si32_tim_monotonic_interval_valid_f` SHALL return `SI32_TRUE` when elapsed(start, end) <= max_span; `SI32_FALSE` otherwise. | Valid, exceeded, and boundary tests. |
| \anchor TIM_011 TIM_011  | `si32_tim_tick_distance_signed_f` SHALL return signed modular distance as (si32_t)((si32_u32_t)b - (si32_u32_t)a); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, wrap, and NULL-pointer tests. |
| \anchor TIM_012 TIM_012  | `si32_tim_tick_within_window_f` SHALL return `SI32_TRUE` when (value - start) as unsigned < width; `SI32_FALSE` otherwise. | Inside, outside, and boundary tests. |
| \anchor TIM_013 TIM_013  | `si32_tim_deadline_window_ok_f` SHALL return `SI32_TRUE` when earliest <= now <= latest using modular comparison; `SI32_FALSE` otherwise. | Inside, outside, and boundary tests. |
| \anchor TIM_014 TIM_014  | `si32_tim_period_phase_f` SHALL return now mod period in [0, period); SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, negative-now, domain-error, and NULL-pointer tests. |
| \anchor TIM_015 TIM_015  | `si32_tim_timeout_extend_f` SHALL return deadline + extension via 64-bit widening; SHALL return `SI32_ERROR_OVERFLOW` on overflow, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, overflow, and NULL-pointer tests. |
| \anchor TIM_016 TIM_016  | `si32_tim_timeout_shrink_f` SHALL return deadline - reduction using wrapping unsigned subtraction; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, underflow, and NULL-pointer tests. |
| \anchor TIM_017 TIM_017  | `si32_tim_rate_hz_q16_f` SHALL compute tick_freq_hz / period_ticks in Q16; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for period_ticks == 0, `SI32_ERROR_DOMAIN` for period_ticks < 0 or tick_freq_hz <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, divide-by-zero, domain-error, and NULL-pointer tests. |
| \anchor TIM_018 TIM_018  | `si32_tim_format_ms_f` SHALL decompose total_ms into days/hours/minutes/seconds/millis; SHALL return `SI32_ERROR_NULL_POINTER` for any NULL output pointer. | Nominal, zero, boundary, and NULL-pointer tests. |
| \anchor TIM_019 TIM_019  | `si32_tim_jitter_window_ok_f` SHALL return `SI32_TRUE` when actual_tick is within [expected + early_jitter, expected + late_jitter]; `SI32_FALSE` otherwise. | Inside, early, late, and boundary tests. |
| \anchor TIM_020 TIM_020  | `si32_tim_elapsed_since_f` SHALL compute (now - reference) using 64-bit widening; if the raw delta is below INT32_MIN (indicating a 32-bit counter wrap), one 2^32 wrap period SHALL be added before clamping; the result SHALL be clamped to [INT32_MIN, INT32_MAX]; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, wrap, clamp, and NULL-pointer tests. |
| \anchor TIM_021 TIM_021  | `si32_tim_next_aligned_f` SHALL return the smallest tick t > now such that (t - phase) mod period == 0; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, phase-aligned, domain-error, and NULL-pointer tests. |

### 9.72 TMR -- Triple Modular Redundancy (SEU-Hardened Storage) (12 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor TMR_001 TMR_001  | `si32_tmr_decode_bit_f` SHALL return the majority-voted bit from copies at positions 0, 1, and 2; a single-bit SEU SHALL be corrected. | All-agree, one-flip, and boundary tests. |
| \anchor TMR_002 TMR_002  | `si32_tmr_encode_nibble_f` SHALL place three copies of nibble into [3:0],[7:4],[11:8]; SHALL return `SI32_ERROR_OUT_OF_RANGE` for nibble > 15 or < 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, range-error, and NULL-pointer tests. |
| \anchor TMR_003 TMR_003  | `si32_tmr_decode_nibble_f` SHALL return the bit-wise majority-voted nibble from three copies; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | All-agree, one-flip, and NULL-pointer tests. |
| \anchor TMR_004 TMR_004  | `si32_tmr_scrub_bit_f` SHALL decode and re-encode a TMR bit word to restore consistency; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Clean, one-flip, and NULL-pointer tests. |
| \anchor TMR_005 TMR_005  | `si32_tmr_scrub_nibble_f` SHALL decode and re-encode a TMR nibble word; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal and NULL-pointer tests. |
| \anchor TMR_006 TMR_006  | `si32_tmr_has_disagreement_f` SHALL return `SI32_TRUE` if any 3-bit group in the low 30 bits contains a disagreement; `SI32_FALSE` otherwise. | Clean, one-flip, multi-flip, and all-agree tests. |
| \anchor TMR_007 TMR_007  | `si32_tmr_nibble_disagreement_f` SHALL return `SI32_TRUE` if any bit across the three nibble copies disagrees; `SI32_FALSE` otherwise. | Clean, one-flip, and boundary tests. |
| \anchor TMR_008 TMR_008  | `si32_tmr_compare_bits_f` SHALL return `SI32_TRUE` if both TMR words majority-vote to the same bit; `SI32_FALSE` otherwise. | Equal, unequal, and SEU-corrected tests. |
| \anchor TMR_009 TMR_009  | `si32_tmr_encode_byte_f` SHALL split a byte into low and high nibbles and encode each as a TMR word; SHALL return `SI32_ERROR_OUT_OF_RANGE` for byte > 255 or < 0, `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, range-error, and NULL-pointer tests. |
| \anchor TMR_010 TMR_010  | `si32_tmr_decode_byte_f` SHALL decode two TMR nibble words and reassemble the byte; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Nominal, SEU-corrected, and NULL-pointer tests. |
| \anchor TMR_011 TMR_011  | `si32_tmr_upset_count_f` SHALL count the number of 3-bit groups with disagreement in the low 30 bits; result SHALL be in [0, 10]. | Clean, one-flip, multi-flip, and maximum-upset tests. |
| \anchor TMR_012 TMR_012  | `si32_tmr_encode_bit_f` SHALL replicate bit into positions 0, 1, and 2 with all other bits zero; result SHALL round-trip via `si32_tmr_decode_bit_f`. | `SI32_BIT_HIGH`, `SI32_BIT_LOW`, and roundtrip tests. |

### 9.73 UNI -- Units and Calibration (27 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor UNI_001 UNI_001  | `si32_uni_ppm_scale_f` SHALL scale a value by a parts-per-million factor using a 64-bit intermediate; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_002 UNI_002  | `si32_uni_ppb_scale_f` SHALL scale a value by a parts-per-billion factor; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_003 UNI_003  | `si32_uni_bps_scale_f` SHALL scale a value by a bits-per-second factor; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_004 UNI_004  | `si32_uni_scale_pow10_f` SHALL multiply a value by a power-of-ten factor; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_005 UNI_005  | `si32_uni_scale_pow2_f` SHALL shift a value by a signed power-of-two exponent in [-31, 31]; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_OUT_OF_RANGE` for exponent outside [-31, 31]. | Nominal, boundary, and error-path tests. |
| \anchor UNI_006 UNI_006  | `si32_uni_calibrate_linear_f` SHALL apply a linear calibration offset; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_007 UNI_007  | `si32_uni_calibrate_two_point_q16_f` SHALL compute a Q16 linear interpolation between two calibration points; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` when the two raw points are identical. | Nominal, divide-by-zero, and NULL-pointer tests. |
| \anchor UNI_008 UNI_008  | `si32_uni_calibrate_piecewise_f` SHALL interpolate within a sorted piecewise-linear calibration table; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_OUT_OF_RANGE` for insufficient breakpoints; complexity is O(n) where n is the breakpoint count. | Nominal, boundary, and error-path tests. |
| \anchor UNI_009 UNI_009  | `si32_uni_rate_of_change_ok_f` SHALL return `SI32_TRUE` when \|current − previous\| ≤ limit, `SI32_FALSE` otherwise. | Within-limit, exceeds-limit, and equality-boundary tests. |
| \anchor UNI_010 UNI_010  | `si32_uni_plausibility_window_f` SHALL return `SI32_TRUE` when value is within [minimum − tolerance, maximum + tolerance], `SI32_FALSE` otherwise. | In-window, out-of-window, and boundary tests. |
| \anchor UNI_011 UNI_011  | `si32_uni_percent_to_q16_f` SHALL convert a percentage (0–100) to a Q16 fraction; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_012 UNI_012  | `si32_uni_q16_to_percent_f` SHALL convert a Q16 fraction to a percentage; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_013 UNI_013  | `si32_uni_kmh_to_mmps_f` SHALL convert kilometres per hour to millimetres per second; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_014 UNI_014  | `si32_uni_mmps_to_kmh_q16_f` SHALL convert millimetres per second to a Q16 km/h value; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_015 UNI_015  | `si32_uni_rpm_to_q16_rad_per_s_f` SHALL convert revolutions per minute to Q16 radians per second; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_016 UNI_016  | `si32_uni_q16_rad_per_s_to_rpm_f` SHALL convert Q16 radians per second to revolutions per minute; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_017 UNI_017  | `si32_uni_celsius_to_kelvin_checked_f` SHALL convert centi-Celsius to centi-Kelvin; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for input below absolute zero (< −27315). | Nominal, below-absolute-zero, and NULL-pointer tests. |
| \anchor UNI_018 UNI_018  | `si32_uni_kelvin_to_celsius_checked_f` SHALL convert centi-Kelvin to centi-Celsius; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for negative Kelvin input. | Nominal, negative-kelvin, and NULL-pointer tests. |
| \anchor UNI_019 UNI_019  | `si32_uni_ms_to_hz_q16_f` SHALL convert a period in milliseconds to a Q16 frequency in Hz; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` for zero period. | Nominal, zero-period, and NULL-pointer tests. |
| \anchor UNI_020 UNI_020  | `si32_uni_hz_to_period_us_f` SHALL convert a frequency in Hz to a period in microseconds; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` for zero frequency. | Nominal, zero-frequency, and NULL-pointer tests. |
| \anchor UNI_021 UNI_021  | `si32_uni_mg_to_q16_ms2_f` SHALL convert milligravity to Q16 m/s²; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_022 UNI_022  | `si32_uni_q16_ms2_to_mg_f` SHALL convert Q16 m/s² to milligravity; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_023 UNI_023  | `si32_uni_pa_to_mbar_f` SHALL convert Pascals to millibars; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_024 UNI_024  | `si32_uni_mbar_to_pa_f` SHALL convert millibars to Pascals; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_025 UNI_025  | `si32_uni_mph_to_mmps_f` SHALL convert miles per hour to millimetres per second; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_026 UNI_026  | `si32_uni_celsius_to_fahrenheit_f` SHALL convert centi-Celsius to centi-Fahrenheit; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor UNI_027 UNI_027  | `si32_uni_fahrenheit_to_celsius_f` SHALL convert centi-Fahrenheit to centi-Celsius; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |

### 9.74 VIS -- Computer Vision (42 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor VIS_001 VIS_001  | `si32_vis_ycbcr_to_argb_f` SHALL convert YCbCr BT.601 to packed ARGB8888 using Q16 matrix arithmetic, clamping each channel to [0, 255] and setting alpha to 255. | Nominal and saturation-boundary tests. |
| \anchor VIS_002 VIS_002  | `si32_vis_argb_to_y_f` SHALL extract the BT.601 luma component Y = (77·R + 150·G + 29·B) >> 8 from a packed ARGB8888 value. | Nominal and primary-colour tests. |
| \anchor VIS_003 VIS_003  | `si32_vis_argb_to_sv_f` SHALL extract HSV saturation and value from ARGB8888; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal, black-pixel, and NULL-pointer tests. |
| \anchor VIS_004 VIS_004  | `si32_vis_sobel_x_f` SHALL compute the Sobel horizontal gradient Gx = (tr+2·mr+br) − (tl+2·ml+bl) from six neighbouring pixels. | Nominal and zero-gradient tests. |
| \anchor VIS_005 VIS_005  | `si32_vis_sobel_y_f` SHALL compute the Sobel vertical gradient Gy = (bl+2·bc+br) − (tl+2·tc+tr) from six neighbouring pixels. | Nominal and zero-gradient tests. |
| \anchor VIS_006 VIS_006  | `si32_vis_gradient_mag_sq_f` SHALL compute Gx²+Gy² using 64-bit intermediates, clamping to `INT32_MAX` on overflow. | Nominal, overflow-clamp, and zero-gradient tests. |
| \anchor VIS_007 VIS_007  | `si32_vis_laplacian_f` SHALL compute L = top+left+right+bottom − 4·center for a 3×3 cross kernel. | Nominal and uniform-region tests. |
| \anchor VIS_008 VIS_008  | `si32_vis_box_filter_step_f` SHALL compute sum + add_col − remove_col for an incremental sliding-window box filter; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_009 VIS_009  | `si32_vis_bilinear_interp_f` SHALL interpolate four pixel values using Q16 fractional coordinates with 64-bit intermediates; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal, corner, and NULL-pointer tests. |
| \anchor VIS_010 VIS_010  | `si32_vis_census_bit_f` SHALL return `SI32_TRUE` if neighbor < center, `SI32_FALSE` otherwise. | Less-than, equal, and greater-than tests. |
| \anchor VIS_011 VIS_011  | `si32_vis_lbp_bit_f` SHALL return `SI32_TRUE` if neighbor >= center, `SI32_FALSE` otherwise. | Less-than, equal, and greater-than tests. |
| \anchor VIS_012 VIS_012  | `si32_vis_harris_measure_f` SHALL compute the Harris response R = det(M) − k·trace(M)² using 64-bit intermediates; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_013 VIS_013  | `si32_vis_fast_pixel_class_f` SHALL return +1 if pixel > center+threshold, −1 if pixel < center−threshold, 0 otherwise. | Bright, dark, and neutral tests. |
| \anchor VIS_014 VIS_014  | `si32_vis_sad_step_f` SHALL accumulate acc + \|a − b\|; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_015 VIS_015  | `si32_vis_ssd_step_f` SHALL accumulate acc + (a−b)² using a 64-bit intermediate for the squaring step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_016 VIS_016  | `si32_vis_ncc_step_f` SHALL accumulate acc + a·b; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_017 VIS_017  | `si32_vis_histogram_increment_f` SHALL increment hist[index] by 1; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer and `SI32_ERROR_OUT_OF_RANGE` for index > 255. | Nominal, boundary-255, and error-path tests. |
| \anchor VIS_018 VIS_018  | `si32_vis_otsu_step_f` SHALL compute the inter-class variance for threshold t in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` for zero total_pixels. | Nominal, zero-pixels, and NULL-pointer tests. |
| \anchor VIS_019 VIS_019  | `si32_vis_uf_find_f` SHALL traverse the union-find parent chain to the root with path compression; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer, `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds x, and `SI32_ERROR_DOMAIN` for invalid parent chain; complexity is O(n). | Nominal, path-compression, and error-path tests. |
| \anchor VIS_020 VIS_020  | `si32_vis_uf_union_f` SHALL merge two union-find trees by rank; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer and `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds x or y. | Nominal, already-same-root, and error-path tests. |
| \anchor VIS_021 VIS_021  | `si32_vis_ssim_luminance_q16_f` SHALL compute the SSIM luminance term (2·μx·μy+C1)/(μx²+μy²+C1) in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for zero denominator. | Nominal, identical-means, and zero-denominator tests. |
| \anchor VIS_022 VIS_022  | `si32_vis_ssim_contrast_q16_f` SHALL compute the SSIM contrast-structure term in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for zero denominator. | Nominal and zero-denominator tests. |
| \anchor VIS_023 VIS_023  | `si32_vis_scharr_x_f` SHALL compute the Scharr horizontal gradient (3·tr+10·mr+3·br) − (3·tl+10·ml+3·bl) for improved isotropy. | Nominal and zero-gradient tests. |
| \anchor VIS_024 VIS_024  | `si32_vis_scharr_y_f` SHALL compute the Scharr vertical gradient (3·bl+10·bc+3·br) − (3·tl+10·tc+3·tr). | Nominal and zero-gradient tests. |
| \anchor VIS_025 VIS_025  | `si32_vis_prewitt_x_f` SHALL compute the Prewitt horizontal gradient (tr+mr+br) − (tl+ml+bl). | Nominal and zero-gradient tests. |
| \anchor VIS_026 VIS_026  | `si32_vis_prewitt_y_f` SHALL compute the Prewitt vertical gradient (bl+bc+br) − (tl+tc+tr). | Nominal and zero-gradient tests. |
| \anchor VIS_027 VIS_027  | `si32_vis_erosion_step_f` SHALL return min(center, n0, n1, n2, n3) for 4-connected morphological erosion. | Nominal and all-equal tests. |
| \anchor VIS_028 VIS_028  | `si32_vis_dilation_step_f` SHALL return max(center, n0, n1, n2, n3) for 4-connected morphological dilation. | Nominal and all-equal tests. |
| \anchor VIS_029 VIS_029  | `si32_vis_integral_image_step_f` SHALL compute above+left−above_left+current using inclusion-exclusion; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_030 VIS_030  | `si32_vis_nms_1d_f` SHALL return `SI32_TRUE` if curr > prev AND curr > next (strict local maximum), `SI32_FALSE` otherwise. | Maximum, non-maximum, and equality-boundary tests. |
| \anchor VIS_031 VIS_031  | `si32_vis_argb_to_hsv_h_f` SHALL extract the hue angle (0–360 scaled) from an ARGB8888 color using piecewise-linear mapping; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_032 VIS_032  | `si32_vis_adaptive_threshold_step_f` SHALL return 255 if pixel > local_mean − c, 0 otherwise. | Above-threshold and below-threshold tests. |
| \anchor VIS_033 VIS_033  | `si32_vis_nms_3x3_f` SHALL set *result to `SI32_TRUE` if the center element of a 9-sample row-major window is strictly greater than all 8 neighbors, `SI32_FALSE` otherwise; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer. | Maximum, non-maximum, and NULL-pointer tests. |
| \anchor VIS_034 VIS_034  | `si32_vis_edge_direction_bin_f` SHALL quantize a gradient vector (gx, gy) to a discrete orientation bin using octant classification; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_035 VIS_035  | `si32_vis_canny_threshold_pair_f` SHALL classify magnitude as 0 (< low), 1 (between), or 2 (≥ high); SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | All three regions and NULL-pointer tests. |
| \anchor VIS_036 VIS_036  | `si32_vis_hough_rho_q16_f` SHALL compute rho = x·cos(theta)+y·sin(theta) in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_037 VIS_037  | `si32_vis_pyramid_down2_step_f` SHALL average four pixels as (a+b+c+d+2)/4; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_038 VIS_038  | `si32_vis_integral_box_sum_f` SHALL compute the inclusion-exclusion box sum br−tr−bl+tl from integral image corners; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor VIS_039 VIS_039  | `si32_vis_connected_component_bbox_step_f` SHALL expand a bounding box to include point (x, y) by updating min/max x and y pointers; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal, expanding, and NULL-pointer tests. |
| \anchor VIS_040 VIS_040  | `si32_vis_connected_component_area_step_f` SHALL increment area by 1 if pixel_on is `SI32_TRUE`, otherwise leave area unchanged; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Set, unset, and NULL-pointer tests. |
| \anchor VIS_041 VIS_041  | `si32_vis_color_threshold_hsv_f` SHALL return `SI32_TRUE` if h_min ≤ H ≤ h_max, S ≥ s_min, and V ≥ v_min, `SI32_FALSE` otherwise. | Pass, fail-hue, fail-saturation, and fail-value tests. |
| \anchor VIS_042 VIS_042  | `si32_vis_lbp_code8_f` SHALL compute an 8-bit LBP code from a center pixel and 8 neighbors, setting bit k if neighbor k ≥ center. | All-set, all-clear, and alternating-pattern tests. |

### 9.75 WDG -- Windowed Watchdog Arithmetic and Challenge-Response (14 functions)

| ID | Requirement | Verification |
| -- | ----------- | ------------ |
| \anchor WDG_001 WDG_001  | `si32_wdg_window_open_f` SHALL compute the tick count at which the service window opens given a period and open fraction; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_INVALID_ARGUMENT` for non-positive period or fraction outside [0, 65535]. | Nominal, boundary-fraction, and error-path tests. |
| \anchor WDG_002 WDG_002  | `si32_wdg_window_close_f` SHALL compute the tick count at which the service window closes; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_INVALID_ARGUMENT` for non-positive period. | Nominal, boundary, and error-path tests. |
| \anchor WDG_003 WDG_003  | `si32_wdg_in_window_f` SHALL return `SI32_TRUE` if the service tick falls within the open window, `SI32_FALSE` otherwise. | Within-window, before-open, and after-close tests. |
| \anchor WDG_004 WDG_004  | `si32_wdg_double_service_f` SHALL return `SI32_TRUE` if a double-service violation is detected (two services within the same window), `SI32_FALSE` otherwise. | Single-service, double-service, and boundary tests. |
| \anchor WDG_005 WDG_005  | `si32_wdg_missed_service_f` SHALL return `SI32_TRUE` if the window has closed without a service, `SI32_FALSE` otherwise. | Serviced, missed, and boundary tests. |
| \anchor WDG_006 WDG_006  | `si32_wdg_prescaler_f` SHALL compute a hardware timer reload value and prescaler divider from timing parameters; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer, `SI32_ERROR_INVALID_ARGUMENT` for non-positive inputs, and `SI32_ERROR_OUT_OF_RANGE` when the computed reload exceeds max_reload. | Nominal, boundary-reload, and error-path tests. |
| \anchor WDG_007 WDG_007  | `si32_wdg_token_f` SHALL generate a challenge-response token deterministically from a seed; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor WDG_008 WDG_008  | `si32_wdg_token_ok_f` SHALL return `SI32_TRUE` if the supplied token matches the expected response, `SI32_FALSE` otherwise. | Correct-token, wrong-token, and off-by-one tests. |
| \anchor WDG_009 WDG_009  | `si32_wdg_miss_step_f` SHALL advance the missed-service counter by one step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor WDG_010 WDG_010  | `si32_wdg_expiry_margin_f` SHALL compute the remaining ticks before watchdog expiry; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor WDG_011 WDG_011  | `si32_wdg_jitter_ok_f` SHALL return `SI32_TRUE` if the service jitter is within the allowed jitter bound, `SI32_FALSE` otherwise. | Within-bound, exceeds-bound, and equality-boundary tests. |
| \anchor WDG_012 WDG_012  | `si32_wdg_reset_cause_valid_f` SHALL return `SI32_TRUE` if all bits in cause_mask are covered by expected_causes, `SI32_FALSE` otherwise. | All-covered, uncovered-bit, and zero-mask tests. |
| \anchor WDG_013 WDG_013  | `si32_wdg_service_count_step_f` SHALL increment the service counter by one; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer. | Nominal and NULL-pointer tests. |
| \anchor WDG_014 WDG_014  | `si32_wdg_recovery_timeout_f` SHALL compute a back-off timeout from a base timeout and retry count; SHALL return `SI32_ERROR_INVALID_ARGUMENT` when `reset_count < 0`, `base_timeout <= 0`, or `max_timeout < base_timeout`. | Nominal, zero-retries, and error-path tests (reset_count<0, base_timeout=0, max_timeout<base_timeout). |

---

## 10. Non-Functional Requirements

### 10.1 Performance Requirements

| ID | Requirement | Rationale | Verification |
| -- | ----------- | --------- | ------------ |
| \anchor PERF_001 PERF_001  | All functions SHALL execute in bounded time (no data-dependent loops without proven termination). | WCET analysability for hard real-time systems. | Static analysis; loop-bound annotation audit. |
| \anchor PERF_002 PERF_002  | Constant-time functions (si32_constant_time module) SHALL NOT contain data-dependent branches or memory accesses. | Side-channel resistance. | Timing analysis; assembly inspection. |
| \anchor PERF_003 PERF_003  | The library SHALL NOT require hardware floating-point support. | Applicability to integer-only microcontrollers. | Build on `-msoft-float` targets. |

### 10.2 Portability Requirements

| ID | Requirement | Rationale | Verification |
| -- | ----------- | --------- | ------------ |
| \anchor PORT_001 PORT_001  | The library SHALL compile on ILP32, LP64, and LLP64 data models without modification. | Cross-platform deployment. | CI builds on 32-bit and 64-bit targets. |
| \anchor PORT_002 PORT_002  | The library SHALL NOT use compiler-specific extensions unless guarded by `#ifdef`. | Compiler independence. | Build with multiple compilers (GCC, Clang, MSVC). |
| \anchor PORT_003 PORT_003  | The library SHALL assume only CHAR_BIT == 8 and two's-complement signed integers. | Minimal platform assumptions. | Static assertion in si32_types.h. |

### 10.3 Quality Requirements

| ID | Requirement | Rationale | Verification |
| -- | ----------- | --------- | ------------ |
| \anchor QUAL_001 QUAL_001  | 100% statement coverage SHALL be achieved. | DO-178C DAL A, ISO 26262 ASIL D requirement. | gcov/lcov coverage report. |
| \anchor QUAL_002 QUAL_002  | 100% branch coverage SHALL be achieved. | DO-178C DAL A, ISO 26262 ASIL D requirement. | gcov/lcov coverage report. |
| \anchor QUAL_010 QUAL_010  | 100% decision (MC/DC) coverage SHALL be achieved. | DO-178C DAL A requires MC/DC; gcovr `--decisions` with `--fail-under-decision 100` CI gate. | gcovr `--fail-under-decision 100` coverage gate. |
| \anchor QUAL_003 QUAL_003  | Zero cppcheck findings above "style" severity SHALL remain unaddressed. | Static analysis cleanliness. | cppcheck CI gate. |
| \anchor QUAL_004 QUAL_004  | Zero compiler warnings SHALL be present under `-Wall -Wextra -Werror -pedantic`. | Warning-free safety code. | CI build gate. |
| \anchor QUAL_005 QUAL_005  | All MISRA C:2012 violations SHALL be documented with justification in `docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md`. | MISRA compliance evidence. | MISRA audit. |
| \anchor QUAL_006 QUAL_006  | Bidirectional traceability SHALL exist between requirements and test cases. | DO-178C §6.4.2, ISO 26262-6 §9.4.3. | `docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` generation. |
| \anchor QUAL_007 QUAL_007  | All public functions SHALL have Doxygen documentation with `@brief`, `@param`, `@return`, and `@pre`/`@post`. | Interface completeness. | Doxygen strict mode (`WARN_AS_ERROR=YES`). |
| \anchor QUAL_008 QUAL_008  | Cyclomatic complexity of any function SHALL NOT exceed 15. | Maintainability; testability. | Static analysis. |
| \anchor QUAL_009 QUAL_009  | No function SHALL exceed 75 lines of executable code. | Readability; review efficiency. | Line-count audit. |

### 10.4 Safety Classification

This section satisfies NASA-STD-8719.13 §4.1 (criticality classification)
and ISO 26262-6:2018 §7.4.3 (ASIL decomposition rationale).

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor SCLS_001 SCLS_001  | All library requirements SHALL be classified at the highest integrity level: DAL A (DO-178C), ASIL D (ISO 26262), SIL 4 (EN 50128/IEC 61508), Category A (ECSS), Class A (NASA). | The library provides foundational integer operations; any failure propagates to the calling safety function without attenuation. No ASIL decomposition applies. | Documented in this section; verified by coverage and analysis gates (QUAL_001--QUAL_010). | NASA-STD-8719.13 §4.1, ISO 26262-6 §7.4.3, DO-178C §2.3 |
| \anchor SCLS_002 SCLS_002  | No normative requirement statement in this document SHALL use classification keywords below mandatory ("SHALL"). | All requirements are safety-relevant at the stated integrity level; optional or advisory requirement language is not permitted in normative statement cells. | Keyword audit of normative requirement statement cells for absence of "SHOULD" and "MAY". | EN 50128 §7.2.4, NASA-STD-8719.13 §4.1 |
| \anchor SCLS_003 SCLS_003  | The library SHALL be treated as a Safety Element out of Context (SEooC) per ISO 26262-10. | The library is developed without a specific vehicle project; assumptions are documented in §3A. | Integration safety manual verification (`docs/ISM-LIBSI32-001_Integration-Safety-Manual.md`). | ISO 26262-10 §6, ECSS-E-ST-40C §5.3.3 |

### 10.5 Reliability Requirements

| ID | Requirement | Rationale | Verification | Standard Reference |
| -- | ----------- | --------- | ------------ | ------------------ |
| \anchor REL_001 REL_001  | The library SHALL produce identical outputs for identical inputs across all supported platforms and compiler versions. | Bit-exact reproducibility is required for redundancy cross-checking and regression confidence. | Cross-platform test comparison (32-bit vs. 64-bit; GCC vs. Clang). | DO-178C §6.3.3.f, ISO 26262-6 §7.4.8 |
| \anchor REL_002 REL_002  | The library SHALL exhibit no latent faults detectable by static analysis at severity above "style". | Zero tolerance for latent defects at DAL A / ASIL D. | cppcheck CI gate (QUAL_003). | IEC 61508-3 §7.4.4, EN 50128 Table A.5 |

---

## 11. Traceability Index

### 11.1 Requirement-to-Source Mapping

| Requirement Category | Source Location |
| -------------------- | --------------- |
| SYS_* | Library-wide (build system, CI gates) |
| ARCH_* | `si32/si32_types.h`, all headers |
| SAFE_* | All source files (`src/si32_*.c`) |
| ERR_* | `si32/si32_types.h` (error code definitions) |
| TYPE_* | `si32/si32_types.h` |
| ASM_* | `si32/si32_types.h` (static assertions) |
| DEP_* | `docs/ISM-LIBSI32-001_Integration-Safety-Manual.md` |
| DER_* | Multiple source files (design-level decisions) |
| IF_* | All headers (interface contracts) |
| XXX_001-004 | `src/si32_<module>.c`, `si32/si32_<module>.h` |
| PERF_* | All source files |
| PORT_* | `si32/si32_types.h`, build configuration |
| QUAL_* | CI pipeline, test infrastructure |
| SCLS_* | This document (classification statement) |
| REL_* | CI pipeline, cross-platform testing |

### 11.2 Requirement-to-Test Mapping

| Requirement Category | Test Location |
| -------------------- | ------------- |
| SYS_* | CI pipeline validation |
| ARCH_* | Per-header compilation, umbrella-header inclusion tests, signature/attribute audits, and build-gate validation. |
| IF_* | Interface signature audits, umbrella-header inclusion tests, and per-header compilation tests. |
| SAFE_001 | `tests/test_si32_*.c` (null-pointer test cases in every module) |
| SAFE_002-004 | `tests/test_si32_*.c` (overflow and boundary test cases) |
| SAFE_005 | `tests/test_si32_bitwise.c`, `tests/test_si32_bit_operations.c` (shift-range tests) |
| SAFE_006 | All `tests/test_si32_*.c` (error-check order verified structurally) |
| SAFE_007 | All `tests/test_si32_*.c` (output-unchanged-on-error tests) |
| SAFE_008-009 | CI pipeline (grep for `goto`; `-Werror=vla` compiler flag) |
| SAFE_010 | CI build gate (`-Wconversion -Werror`) |
| SAFE_011 | `tests/test_si32_arithmetic_wrapping.c` (unsigned-cast wrapping tests) |
| SAFE_012 | `tests/test_si32_constant_time.c` (constant-time tests) |
| ERR_001-012 | `tests/test_si32_*.c` (error-code return value verification) |
| TYPE_* | Compile-time static-assertion checks and data-model configuration tests across supported targets. |
| XXX_001 | `tests/test_si32_<source_filename>.c` (nominal tests) |
| XXX_002 | `tests/test_si32_<source_filename>.c` (null-pointer tests) |
| XXX_003 | `tests/test_si32_<source_filename>.c` (overflow/error-path tests) |
| XXX_004 | `tests/test_si32_<source_filename>.c` (boundary tests) |
| QUAL_001-002, QUAL_010 | `run_coverage.sh` (coverage gate) |
| QUAL_003-004 | `run_qa.sh` (static analysis + build gate) |
| SCLS_* | Audit-script verification of integrity classification, mandatory SHALL usage, and linkage to quality-gate evidence. |
| REL_* | Cross-platform and cross-compiler CI validation across the supported build matrix. |

---

## 12. Standard Compliance Mapping

| Standard | Section | Requirement Coverage |
| -------- | ------- | -------------------- |
| DO-178C | §6.3.1 (SW Requirements Data) | SYS_*, ARCH_*, ERR_*, TYPE_*, all XXX_001-004 |
| DO-178C | §6.3.2 (Derived Requirements) | SAFE_001-012, DER_001-006 |
| DO-178C | §6.3.3 (Design Constraints) | SYS_003-008, SYS_014, ARCH_010 |
| DO-178C | §6.4.2 (Traceability) | QUAL_006 |
| DO-178C | §6.4.4.2 (Structural Coverage) | QUAL_001-002, QUAL_010 |
| ISO C99 | ISO/IEC 9899:1999 language baseline | SYS_001-004, ASM_001-004, PORT_001-003 |
| ISO 26262-6 | §7.4.1 (Design principles) | SYS_001, ARCH_008, PORT_001-003 |
| ISO 26262-6 | §7.4.3 (ASIL decomposition) | SCLS_001-003 |
| ISO 26262-6 | §7.4.5 (Error detection) | SAFE_001-007, ERR_001-012 |
| ISO 26262-6 | §7.4.8 (Timing) | SYS_011, PERF_001-002, REL_001 |
| ISO 26262-6 | §9.4.3 (Traceability) | QUAL_006 |
| ISO 26262-6 | §9.4.5 (Coverage) | QUAL_001-002, QUAL_010 |
| EN 50128 | §7.2 (SW Requirements) | SYS_*, ARCH_*, SAFE_* |
| EN 50128 | §7.2.4.2 (Assumptions) | ASM_001-005, DEP_001-003 |
| EN 50128 | §7.2.4.4 (Interface Specification) | IF_001-007 |
| EN 50128 | Table A.3 (Techniques) | SYS_004, PERF_003, SYS_014 |
| EN 50129 | §5.3 (Requirements Specification) | SYS_*, ARCH_*, SAFE_*, SCLS_* |
| EN 50657 | §6.3 (Software Requirements) | SYS_*, SAFE_*, TYPE_* |
| ECSS-Q-ST-80C | §4.5 (SW Requirements) | SYS_008, ARCH_006, TYPE_006, QUAL_001-009 |
| ECSS-Q-ST-80C | §5.2.3 (Maturity) | QUAL_006, SCLS_001-003 |
| ECSS-E-ST-40C | §5.3.3 (SW Requirements) | SYS_008, ARCH_006, TYPE_006, DER_005-006 |
| ECSS-E-ST-40C | §5.3.3.2 (Interface Requirements) | IF_005-007 |
| ARP4754A | §5.2 (SW Requirements) | SYS_*, ARCH_*, SAFE_*, DER_* |
| ARP4754A | §5.2.3 (Derived Requirements) | DER_001-006 |
| NASA-STD-8719.13 | §4 (SW Safety Requirements) | SYS_013-014, ASM_*, DER_*, SCLS_* |
| NASA-STD-8719.13 | §4.1 (Criticality Classification) | SCLS_001-003 |
| NASA-STD-8719.13 | §4.2 (Derived Requirements) | DER_001-006 |
| NPR 7150.2 | §3.1 (SW Requirements) | SYS_*, ARCH_*, SAFE_*, QUAL_* |
| NPR 7150.2 | §3.1.4 (Safety-Critical Classification) | SCLS_001-003 |
| JERG-2-610 | §4.3 (SW Requirements) | SYS_*, ARCH_*, TYPE_*, SAFE_* |
| JERG-2-610 | §4.3.2 (Requirements Maturity) | QUAL_006 |
| JPL-C-STD | §2 (Coding Requirements) | ARCH_010, SAFE_002-011, QUAL_005 |
| ISO/IEC 33002 | Process areas SWE.1-SWE.7 | SYS_*, ARCH_*, QUAL_001-009 |
| IEC 61508-3 | §7.2 (SW Safety Requirements) | SAFE_*, ERR_*, REL_* |
| IEC 61508-3 | §7.4.4 (Systematic Capability) | REL_002, QUAL_003 |
| CERT C | Multiple secure-coding rules | SYS_002-009, SAFE_001-012, QUAL_003, REL_002 |
| CWE | CWE-476 / CWE-190 / CWE-369 / CWE-758 / CWE-665 | SYS_002, SYS_008, SAFE_001-010, QUAL_003 |
| MISRA C:2012 | Multiple rules | SAFE_002-011, ARCH_010, QUAL_005 |

---

## Appendix A: Requirement Summary

| Category | Count | ID Range |
| -------- | ----- | -------- |
| System-Level (SYS) | 14 | SYS_001 -- SYS_014 |
| Architectural (ARCH) | 10 | ARCH_001 -- ARCH_010 |
| Safety (SAFE) | 12 | SAFE_001 -- SAFE_012 |
| Error Handling (ERR) | 12 | ERR_001 -- ERR_012 |
| Type System (TYPE) | 7 | TYPE_001 -- TYPE_007 |
| Assumptions (ASM) | 5 | ASM_001 -- ASM_005 |
| Dependencies (DEP) | 3 | DEP_001 -- DEP_003 |
| Derived (DER) | 6 | DER_001 -- DER_006 |
| Interface (IF) | 7 | IF_001 -- IF_007 |
| Per-Module Functional | 1092 | 75 modules × 4 base plus expanded per-function entries in modules with function-specific contracts |
| Performance (PERF) | 3 | PERF_001 -- PERF_003 |
| Portability (PORT) | 3 | PORT_001 -- PORT_003 |
| Quality (QUAL) | 10 | QUAL_001 -- QUAL_010 |
| Safety Classification (SCLS) | 3 | SCLS_001 -- SCLS_003 |
| Reliability (REL) | 2 | REL_001 -- REL_002 |
| **Total** | **1189** | |

## Appendix B: Non-Normative Requirement Examples

This appendix is informative only and does not define additional requirements.
It illustrates the writing style used in this SRS for review and training.

| Example Objective | Example |
| ----------------- | ------- |
| Specific and verifiable constraint | `ASM_005` requires the exact minimum compiler flags and the additional GCC/Clang safety flags that SHALL be enabled. |
| Atomic error-handling behaviour | `SAFE_003` states a single observable rule: the divisor SHALL be validated as non-zero before division or modulus executes. |
| Boundary-oriented acceptance criterion | `DIV_004` identifies concrete boundary cases (`INT32_MIN`, `INT32_MAX`, `±1`) that tests SHALL exercise. |
| Design-independent interface rule | `IF_001` constrains the externally visible error-reporting contract without mandating internal implementation structure. |

---

## Appendix C: Retired Requirements

The following requirement IDs were allocated during prior SRS baselines and subsequently removed. They are recorded here to satisfy DO-178C §6.3.1 change management and ISO 26262-6 §7.4.3 requirements-management closure. Retirement rationale was not individually recorded in the originating baseline; these IDs are designated **"gap identified — retirement rationale not previously captured"** by independent review IRR-LIBSI32-001 (2026-05-21). No requirements were inadvertently omitted; all per-function requirements for the affected modules are present.

**Total retired IDs: 109 across 17 modules.**

| Module Section | Retired Requirement IDs |
| -------------- | ----------------------- |
| 9.15 CMP | CMP_23, CMP_24, CMP_25 |
| 9.17 CT | CT_35, CT_36, CT_37, CT_38, CT_39, CT_40, CT_41, CT_44, CT_45, CT_47, CT_48, CT_51, CT_52, CT_58, CT_60, CT_67, CT_69, CT_70, CT_71 |
| 9.19 CTL | CTL_24 |
| 9.20 CVT | CVT_24, CVT_25, CVT_26, CVT_27, CVT_28, CVT_30 |
| 9.21 CRY | CRY_37, CRY_38, CRY_39, CRY_40, CRY_41, CRY_44, CRY_45, CRY_49, CRY_51, CRY_52, CRY_54, CRY_55, CRY_56 |
| 9.23 DIAG | DIAG_11, DIAG_12, DIAG_13, DIAG_14 |
| 9.26 E2E | E2E_12, E2E_14, E2E_15, E2E_17 |
| 9.27 DSP | DSP_18, DSP_20, DSP_24, DSP_26, DSP_27, DSP_28, DSP_29, DSP_30, DSP_32, DSP_33, DSP_34, DSP_41, DSP_47 |
| 9.28 END | END_13, END_14, END_15 |
| 9.29 COD | COD_16, COD_18, COD_20, COD_21, COD_22, COD_23 |
| 9.31 FLT | FLT_16, FLT_17, FLT_18, FLT_19 |
| 9.33 FSM | FSM_15, FSM_17, FSM_18 |
| 9.35 GFX | GFX_15, GFX_17, GFX_21, GFX_22, GFX_23, GFX_25 |
| 9.52 LOW | LOW_24, LOW_32, LOW_33, LOW_35, LOW_37, LOW_39, LOW_40, LOW_41, LOW_42, LOW_43, LOW_44, LOW_45 |
| 9.55 PWM | PWM_13, PWM_14 |
| 9.57 RND | RND_14, RND_15, RND_16 |
| 9.58 RNG | RNG_19, RNG_20, RNG_21, RNG_22, RNG_23, RNG_24, RNG_25 |

---

## Revision History

| Version | Date | Author | Changes |
| ------- | ---- | ------ | ------- |
| 1.0.0 | 2026-05-12 | _Auto-generated_ | Initial release. |
| 1.1.0 | 2026-05-15 | Review | Corrected the core error-code table; fixed module and API counts; resolved section-prefix collisions; refined the Q16 glossary entry, ARCH_005 convention note, and traceability mappings. |
| 1.2.0 | 2026-05-15 | Review | Corrected residual §9 module `_003` error-path requirements to match source-level error semantics; aligned §9.50 and §9.58 section titles with `docs/API-LIBSI32-001_Complete-Function-Reference.md`; removed unsupported error-code names from historical change text. |
| 1.3.0 | 2026-05-15 | QA Review | Multi-standard compliance review: added NASA-STD-8739.8 and IEC 61508-3 references (§1.1, §3, §12); added §3A Assumptions and Dependencies (ASM_001--005, DEP_001--003); added §3B Derived Requirements (DER_001--005); added §3C Interface Requirements (IF_001--007); added SYS_013 (reentrancy) and SYS_014 (WCSU); added §10.4 Safety Classification (SCLS_001--003) and §10.5 Reliability (REL_001--002); replaced all ambiguous 'appropriate'/'documented' error wording in §9 with specific `si32_error_t` codes; added §9.0 universal acceptance criteria preamble per NASA-STD-8739.8 §4.4.2.2; expanded §11.1 source mapping and §12 compliance mapping; updated Appendix A totals (368→395). |
| 1.4.0 | 2026-05-15 | QA Review | Corrected the Section 1.2 public API count to 1695; clarified ASM_005, DEP_001, TYPE_006, and SCLS_002 with specific, auditable wording; tightened the §9.0 error-code applicability rule; removed duplicate Appendix A rows/totals; added informative Appendix B requirement-writing examples; aligned linear algebra module requirement prefixes with the traceability mapping and introduced dedicated requirements-audit automation. |
| 1.5.0 | 2026-05-20 | QA Review | Expanded §9 per-module requirements for SPC (SPC_001--009), STK (STK_001--009), STA (STA_001--025), SUP (SUP_001--018), TIM (TIM_001--021), and TMR (TMR_001--012) from 4-entry generic contracts to full per-function specifications; added DER_006 (`si32_vec2_t`); updated compliance mapping references to DER_001--006; updated Appendix A totals (395→466). |
| 1.6.0 | 2026-05-20 | QA Review | Expanded §9 per-module requirements for UNI (UNI_001--027), VIS (VIS_001--042), and WDG (WDG_001--014) from 4-entry generic contracts to full per-function specifications; re-sequenced VIS requirement IDs to strict source-declaration order; updated Appendix A totals (466→537). |
| 1.7.0 | 2026-05-21 | IRR-LIBSI32-001 | Applied independent review findings: added per-function requirements CVT_020--CVT_023 for `si32_cvt_from_u32_checked_f`, `si32_cvt_from_u16_checked_f`, `si32_cvt_from_u8_checked_f`, and `si32_cvt_to_u32_checked_f`; updated `@req` tags in `si32/si32_convert.h` accordingly; added fully-qualified `si32_` prefix to 24 bare function references in SS_005--008, SCH_005--018, and SEC_005--010; replaced prohibited "MAY" modality in SCH_014 with descriptive wording; added Appendix C listing 109 retired requirement IDs across 17 modules. |
| 1.8.0 | 2026-05-22 | QA Review | Multi-standard compliance gap closure: corrected NASA-STD-8739.8 (hardware workmanship standard) to NASA-STD-8719.13 (NASA Software Safety Standard) in all 12 body-level references (§1.1, §3B, §9.0, §10.4, §12); expanded Integrity Levels metadata field to include all README compliance targets: ARP4754A DAL A, ISO/IEC 33002 ASPICE Level 3, EN 50129 SIL 4, EN 50657 SIL 4, ECSS-Q-ST-80C Cat A, NPR 7150.2 Class A, JERG-2-610 Category I, JPL Coding Standard Class A; added normative references [ARP4754A], [ISO/IEC 33002], [EN 50129], [EN 50657], [ECSS-Q-ST-80C], [NPR 7150.2], [JERG-2-610], [JPL-C-STD] to §3; expanded §1.1 to cite ARP4754A §5.2, ISO/IEC 33002, EN 50129 §5.3, EN 50657 §6.3, ECSS-Q-ST-80C §4.5, NPR 7150.2 §3.1, JERG-2-610 §4.3, and JPL-C-STD §2; expanded §12 compliance mapping with EN 50129, EN 50657, ECSS-Q-ST-80C, ARP4754A, NPR 7150.2, JERG-2-610, JPL-C-STD, and ISO/IEC 33002 rows. |
| 1.8.1 | 2026-05-22 | QA Review | Closed README-to-SRS propagation gaps: added normative §3 references for CERT C and CWE; added §12 compliance-mapping rows for ISO C99, CERT C, and CWE; clarified in §1.2, DEP_001, and SYS_008 that the library has no operating-system-service dependencies or OS calls; updated the baseline identifier to match the active 1.8.x SRS baseline. |
| 1.8.2 | 2026-05-22 | QA Review | Corrected `si32_linalg` traceability function-prefix mapping from `LA` to `LIN`; updated Appendix A summary counts to match the current requirement corpus (Per-Module Functional 1092, Total 1188); refined the matrix duplicate audit so tests are only flagged when repeated within the same requirement bucket, not when legitimately traced to multiple requirements. |
| 1.8.3 | 2026-05-22 | QA Review | Added explicit Verification fields for dependency and derived-requirement tables to satisfy Phase 1 completeness checks; retained the 1.8.x baseline while improving auditability of §3A and §3B requirement metadata. |
| 1.8.4 | 2026-05-22 | QA Review | Rewrote shorthand EVL, FLT, and FIX per-function entries as normative SHALL statements so all active requirement rows in §9 satisfy the SRS requirement-writing rules enforced by the unified audit. |
| 1.8.5 | 2026-05-22 | QA Review | Clarified §11.2 category-level test allocation for `ARCH_*` and `SCLS_*` requirements and aligned the unified audit with the SRS traceability-index model for high-level `SYS_*`, `ARCH_*`, `SAFE_*`, and `SCLS_*` requirements. |
| 1.8.6 | 2026-05-22 | QA Review | Added category-level §11.2 test-allocation rows for `IF_*`, `TYPE_*`, and `REL_*` requirements and aligned the testability audit with the documented high-level verification model. |
| 1.8.7 | 2026-05-22 | QA Review | Refined `CT_003` verification wording to match the evidence model used by the module tables and synchronized the phase-7 test-prefix audit with the accepted requirement-prefix naming pattern used by selected tests. |
| 1.8.8 | 2026-05-22 | QA Review | Added explicit `Status` and `Type` metadata to the system-level requirements table so requirement maturity and classification are directly auditable within the SRS baseline. |

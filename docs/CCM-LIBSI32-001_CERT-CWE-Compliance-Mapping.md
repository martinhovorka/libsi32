@page ccm_page CERT C and CWE Compliance Mapping

# CERT C and CWE Compliance Mapping

| Field | Value |
| ----- | ----- |
| Document ID | CCM-LIBSI32-001 |
| Version | 1.0.0 |
| Date | 2026-05-24 |
| Status | Active |
| Classification | Safety-Critical |
| Integrity Levels | DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS-E-ST-40C Cat A, NASA-STD-8739.8 Class A |
| Approval Authority | _Pending -- Safety Review Board_ |
| Configuration Item | CI-LIBSI32-CCM |
| Prepared By | libsi32 Documentation Maintainers |

---

This document provides a high-level secure-coding compliance cross-reference for
`libsi32` requirements and verification evidence. It complements
`docs/SRS-LIBSI32-001_System-Requirements-Specification.md` and
`docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md`.

Where this document references per-module `XXX_002` or `XXX_003` families, the
notation follows the universal per-module requirement families defined in §9.0
of `docs/SRS-LIBSI32-001_System-Requirements-Specification.md`; those labels denote requirement families rather than
single concrete requirement IDs.

## CERT C Mapping

| CERT C Rule | Related Requirement(s) / Families | Implementation / Verification Basis |
| --- | --- | --- |
| EXP34-C -- Do not dereference null pointers | `SAFE_001`, `IF_003`, `ERR_002`, per-module `XXX_002` family | All pointer parameters are validated against `SI32_NULL_PTR`; null-pointer behavior is verified by per-module NULL tests. |
| INT32-C -- Ensure operations on signed integers do not result in overflow | `SAFE_002`, `SAFE_004`, `SAFE_011`, `ERR_004`, per-module `XXX_003` family | Overflow-prone operations use 64-bit widening or explicit unsigned-wrap patterns and are covered by overflow-path and boundary tests. |
| INT33-C -- Ensure division and remainder operations do not result in divide-by-zero | `SAFE_003`, `ERR_006`, `DIV_003`, per-module `XXX_003` family | Divisors are validated before use and zero-divisor behavior is verified by error-path tests. |
| INT34-C -- Do not shift an expression by a negative number of bits or by greater than or equal to the number of bits that exist in the operand | `SAFE_005`, `ERR_003`, `BIT_003`, per-module `XXX_003` family | Shift counts are range-checked and boundary-tested for 32-bit operands. |
| DCL30-C -- Declare objects with appropriate storage durations | `SYS_005`, `SYS_013` | Mutable static storage is prohibited; reentrancy and absence of global mutable state are reviewed structurally. |
| MSC24-C -- Do not use deprecated or obsolescent functions | `SYS_008`, `DEP_001` | The library forbids standard-library and OS-service dependencies, preventing use of unsafe external runtime helpers. |

## CWE Mapping

| CWE | Related Requirement(s) / Families | Mitigation |
| --- | --- | --- |
| CWE-476 -- NULL Pointer Dereference | `SAFE_001`, `IF_003`, `ERR_002`, per-module `XXX_002` family | Entry-point null checks and explicit error returns prevent null-pointer dereference. |
| CWE-190 -- Integer Overflow or Wraparound | `SAFE_002`, `SAFE_004`, `SAFE_011`, `ERR_004`, per-module `XXX_003` family | Signed-overflow cases are detected or avoided through 64-bit widening and explicit unsigned-wrap patterns. |
| CWE-369 -- Divide by Zero | `SAFE_003`, `ERR_006`, `DIV_003`, per-module `XXX_003` family | Division and modulus operations reject zero divisors before evaluation. |
| CWE-758 -- Reliance on Undefined, Unspecified, or Implementation-Defined Behavior | `SYS_002`, `SAFE_004`, `SAFE_005`, `SAFE_011` | The requirements prohibit undefined behavior and codify explicit handling for overflow, shifts, and wrapping arithmetic. |
| CWE-242 -- Use of Inherently Dangerous Function | `SYS_008`, `DEP_001` | The library is self-contained and excludes standard-library and OS-service calls from the implementation baseline. |
| CWE-665 -- Improper Initialization | `IF_002`, `SAFE_007`, `DER_003`, `DEP_002` | Output parameters are defined only on success, error paths preserve prior caller-visible state, and integration guidance requires callers to check return codes before consuming outputs. |

## Notes

- This mapping is requirement-centric and does not replace detailed code review.
- MISRA deviations remain documented separately in `docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md`.
- Standard-compliance requirements and verification methods remain normative in
  `docs/SRS-LIBSI32-001_System-Requirements-Specification.md`.

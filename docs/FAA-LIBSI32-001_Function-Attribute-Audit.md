@page faa_page Function Attribute Audit Workflow

# Function Attribute Audit Workflow

| Field | Value |
| ----- | ----- |
| Document ID | FAA-LIBSI32-001 |
| Version | 1.0.0 |
| Date | 2026-05-24 |
| Status | Active |
| Classification | Safety-Critical |
| Integrity Levels | DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS-E-ST-40C Cat A, NASA-STD-8739.8 Class A |
| Approval Authority | _Pending -- Safety Review Board_ |
| Configuration Item | CI-LIBSI32-FAA |
| Prepared By | libsi32 Documentation Maintainers |

---

## Purpose

This document defines how libsi32 enforces function-attribute coverage for deterministic and auditable APIs.

The audit classifies **every canonical function** (public headers + source/test definitions) as either:

- **eligible and compliant** (attribute required and present), or
- **non-eligible with explicit justification code**.

The function-attribute audit is implemented as **Phase 7** of the unified
requirements and traceability audit. The current workflow is provided by:

- `scripts/requirement_and_traceability_audit.py` (Phase 7)
- `run_req_trace_audit.sh`

`run_qa.sh` executes `run_req_trace_audit.sh` as part of the repository QA
sequence.

## Canonical Function Set

The audit inspects:

- `si32/*.h` declarations
- `src/*.c` definitions
- `tests/*.c` definitions

Canonical rows are built as:

- declarations in `si32/`
- definitions in `src/` and `tests/`

This avoids duplicate counting of forward declarations in implementation files.

## Attribute Semantics

The audit recognizes these attribute macros (defined in `si32/si32_types.h`):

- `SI32_ATTR_CONST`
- `SI32_ATTR_PURE`
- `SI32_ATTR_RETURNS_NONNULL`
- `SI32_ATTR_RETURNS_CONST_NONNULL`

Semantic normalization rule:

- `SI32_ATTR_RETURNS_CONST_NONNULL` implies both `SI32_ATTR_CONST` and `SI32_ATTR_RETURNS_NONNULL`.

## Eligibility Rules

A function is **eligible** only when all of the following hold:

1. Symbol name follows `si32_*` naming.
2. It is not a test-harness function.
3. It is not a static/internal source helper.
4. It has no `volatile` parameter.
5. It has no mutable-pointee pointer parameter.
6. It does not return `si32_error_t`.
7. It does not return plain `void`.

Expected attributes for eligible functions:

- Pointer-return functions: must satisfy non-null-return semantics
  (`SI32_ATTR_RETURNS_NONNULL` or `SI32_ATTR_RETURNS_CONST_NONNULL`).
- Non-pointer value-return functions: must satisfy pure/const semantics
  (`SI32_ATTR_CONST`, `SI32_ATTR_PURE`, or equivalent normalized semantics via
  `SI32_ATTR_RETURNS_CONST_NONNULL`).

## Justification Codes (Non-Eligible)

Non-eligible rows are explicitly tagged with one of:

- `J_TEST_HARNESS_FUNCTION`
- `J_STATIC_INTERNAL_FUNCTION`
- `J_NON_LIBRARY_SYMBOL`
- `J_VOLATILE_PARAMETER_API`
- `J_MUTABLE_POINTER_PARAMETER`
- `J_FALLIBLE_OUTPUT_PARAMETER_API`
- `J_VOID_SIDE_EFFECT_API`

## Cross-checks

The audit also performs consistency checks against:

- public header/source attribute parity
- `docs/API-LIBSI32-001_Complete-Function-Reference.md`
- `docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md`

Hard-fail policy defaults:

- fail on eligible-function attribute violations
- fail on header/source attribute parity issues
- fail on duplicate symbol issues

Optional strict modes:

- `--strict-doc-sync` (docs/header mismatches become hard-fail)
- `--strict-traceability` (traceability mismatches become hard-fail)

## Commands

Run the full unified audit:

- `./run_req_trace_audit.sh`

Run only the function-attribute phase:

- `./run_req_trace_audit.sh --phases 7`

Generate a Phase 7 report without failing the build:

- `./run_req_trace_audit.sh --phases 7 --report-only`

Enable strict documentation synchronization:

- `./run_req_trace_audit.sh --phases 7 --strict-doc-sync`

Enable strict traceability synchronization:

- `./run_req_trace_audit.sh --phases 7 --strict-traceability`

Run the full QA sequence (includes the unified audit step):

- `./run_qa.sh`

Default artifacts:

- `artifacts/req_traceability_combined_audit.json`
- `artifacts/req_traceability_combined_audit.md`

Function-attribute details are recorded in the combined JSON report under the
`function_attribute_audit` object; the Markdown report records the overall
Phase 7 status in the phase summary.

## Maintainer Workflow for New Functions

When adding or changing a function:

1. Add/update declaration in `si32/si32_<module>.h`.
2. Add/update definition in `src/si32_<module>.c`.
3. If the function is eligible, add the required attribute macro.
4. If non-eligible, ensure it clearly falls into one of the justification categories.
5. Update `docs/API-LIBSI32-001_Complete-Function-Reference.md` for public API changes.
6. Update `docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md` mappings/tests when module surface changes.
7. Run `./run_req_trace_audit.sh --phases 7`.
8. Run `./run_qa.sh` before merge.

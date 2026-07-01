# libsi32 Documentation Hub

\anchor docs_index_page

`libsi32` documentation is organized to support API discovery, requirements traceability, verification review, and safety-critical integration.

## Quick navigation

| Area | Purpose | Entry point |
| ---- | ------- | ----------- |
| Project README | Overview, build instructions, module reference, and design rationale | [README](readme_page.html) |
| Requirements | Canonical software requirements with anchored requirement IDs | [SRS-LIBSI32-001](srs_page.html) |
| API reference | Complete function reference and module organization | [API-LIBSI32-001](api_page.html) |
| Test traceability | Bidirectional requirement-to-test mapping | [TTM-LIBSI32-001](ttm_page.html) |
| Verification evidence | Cross-cutting verification artifacts and coverage basis | [SVE-LIBSI32-001](sve_page.html) |
| Integration guidance | Build, integration, and deployment constraints | [ISM-LIBSI32-001](ism_page.html) |
| Attribute audit | Function attribute eligibility and conformance workflow | [FAA-LIBSI32-001](faa_page.html) |
| Secure coding mapping | CERT C and CWE compliance mapping | [CCM-LIBSI32-001](ccm_page.html) |
| MISRA deviations | Controlled MISRA C:2012 deviation summary | [MVR-LIBSI32-001](mvr_page.html) |
| Independent review | Verification independence evidence, defect tracking, and module coverage | [IRR-LIBSI32-001](irr_page.html) |

## API browsing views

- [Module groups](modules.html) -- domain-oriented browsing across the public interface.
- [Files](files.html) -- header/source oriented browsing with include relationships.
- [Globals](globals.html) -- symbol-oriented browsing for C declarations and definitions.
- [Formal pages](pages.html) -- generated index of project assurance and process documents.
- [Test list](test.html) -- extracted test cases documented with `@test` tags.

## Traceability model

- Requirement references in API and test documentation use `@req{REQ_ID}` and link directly to anchored rows in [SRS-LIBSI32-001](srs_page.html).
- Module-level grouping pages cross-link public APIs, implementation files, source listings, and call/caller relationships.
- The formal document set links requirements, verification evidence, traceability, integration guidance, compliance mapping, and MISRA deviation rationale.
- A Doxygen tag file is generated at `artifacts/doxygen/libsi32.tag` so external documentation sets can deep-link into this reference.

## Suggested reading paths

### For API users

1. Start with [Module groups](modules.html).
2. Drill into the relevant function page.
3. Follow the requirement link back to [SRS-LIBSI32-001](srs_page.html).
4. Use [TTM-LIBSI32-001](ttm_page.html) and [SVE-LIBSI32-001](sve_page.html) for verification context.

### For assessors and reviewers

1. Start with [SRS-LIBSI32-001](srs_page.html).
2. Move to [TTM-LIBSI32-001](ttm_page.html) for requirement-to-test allocation.
3. Use [SVE-LIBSI32-001](sve_page.html) for cross-cutting artifact evidence.
4. Consult [FAA-LIBSI32-001](faa_page.html), [ISM-LIBSI32-001](ism_page.html), [CCM-LIBSI32-001](ccm_page.html), [MVR-LIBSI32-001](mvr_page.html), and [IRR-LIBSI32-001](irr_page.html) as supporting assurance documents.

@page readme_page Project README

# libsi32

A portable, safety-critical C99 library that enforces deterministic 32-bit signed integer semantics -- eliminating the hazards of C's implicit type conversions, promotions, and undefined behavior.

## The Problem

The C language performs implicit integer promotions and arithmetic conversions that silently change operand types, widths, and signedness. These automatic retyping rules are a well-documented source of catastrophic defects in safety-critical systems:

- **Implicit promotion** -- operands narrower than `int` are silently widened, changing overflow behavior.
- **Usual arithmetic conversions** -- mixed signed/unsigned expressions silently convert signed operands to unsigned, inverting negative values.
- **Implementation-defined behavior** -- signed overflow, right-shift of negative values, and truncating casts vary between targets.
- **Silent truncation** -- assigning a wider result back to a narrower type discards high bits without warning in many configurations.

These hazards violate the determinism and traceability requirements of every major safety standard.

## The Solution

`libsi32` provides a complete function library where **every operation uses `si32_t` (a 32-bit signed integer) as the single canonical type**. Other types are used only when absolutely necessary -- unsigned intermediates for overflow-safe arithmetic, 64-bit widening for multiplication and overflow detection, and size types for buffer indexing. The programmer never encounters implicit conversions because all operations are explicit function calls with checked semantics.

### Design Principles

1. **One type by default** -- `si32_t` is the universal operand and result type. Auxiliary types (`si32_u32_t`, `si32_i64_t`, `si32_size_t`) exist solely for internal correctness and are not exposed in typical usage.
2. **No implicit conversions** -- every operation is an explicit function call. No operator overloading, no promotion surprises, no silent truncation.
3. **Every path is defined** -- overflow returns an error code, never invokes undefined behavior. Division by zero returns an error code. Null pointers return an error code. There are no traps, no aborts, no silent corruption.
4. **Deterministic across all targets** -- identical inputs produce identical outputs on any conforming C99 platform regardless of word size, endianness, or compiler.

### Key Properties

- **Highest-integrity safety** -- targets DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A, NASA Class A
- **Single canonical type** -- `si32_t` for all values; other widths used only where mathematically unavoidable
- **Explicit error propagation** -- all fallible operations return `si32_error_t`; results via output pointers
- **Zero external dependencies** -- no libc, no heap, no OS calls
- **No dynamic allocation** -- all functions operate on stack or caller-provided buffers
- **No global state** -- all functions are reentrant and thread-safe
- **Portable C99** -- compiles on any conforming C99 (or later) toolchain

## Type Policy

| Type | Purpose | When Used |
| ---- | ------- | --------- |
| `si32_t` | Primary signed 32-bit integer | All values, parameters, and results |
| `si32_u32_t` | Unsigned 32-bit | Internal wrapping arithmetic to avoid signed overflow UB |
| `si32_i64_t` | Signed 64-bit | Internal widening for overflow detection in multiply/accumulate |
| `si32_size_t` | Platform size | Buffer lengths, array indices (ABI boundary requirement) |
| `si32_bool_t` | Boolean | Predicate results (`SI32_TRUE` / `SI32_FALSE`) |
| `si32_error_t` | Error code | Return value of all fallible functions |

No other types shall appear in the public API. Floating-point types are prohibited.

## Safety Criticality Targets

The library targets the highest integrity levels across all major safety domains:

**Automotive:**

- ISO 26262 ASIL D (Automotive Safety Integrity Level D)
- ISO/IEC 33002 ASPICE Level 3

**Aerospace (Aviation):**

- RTCA DO-178C Level A (catastrophic failure condition)
- SAE ARP4754A Development Assurance Level A

**Space (ESA/ECSS):**

- ECSS-Q-ST-80C Criticality Category A

**Space (NASA/JPL):**

- NPR 7150.2 Class A (highest criticality, human-rated)
- NASA-STD-8719.13 Safety-Critical
- JPL Institutional Coding Standard Flight Software Class A

**Space (JAXA):**

- JERG-2-610 Category I (highest criticality)

**Railway (CENELEC):**

- EN 50128 SIL 4
- EN 50129 SIL 4
- EN 50657 SIL 4

## Standard Compliance

- **ISO C99** -- language baseline; no extensions required
- **MISRA C:2012** -- full compliance target for safety-critical code
- **CERT C Secure Coding Standard** -- secure coding practices
- **CWE** -- mitigation of relevant software weakness classes
- **DO-178C / ARP4754A** -- aerospace software and system development
- **ECSS-Q-ST-80C** -- space software product assurance
- **NASA-STD-8719.13 / NPR 7150.2** -- NASA software safety and engineering
- **JPL Institutional Coding Standard** -- flight software rules
- **JERG-2-610** -- JAXA spacecraft onboard software
- **ISO 26262 / ISO/IEC 33002** -- automotive functional safety and process
- **EN 50128 / EN 50129 / EN 50657** -- railway software and systems

## Prohibited Patterns

The following are strictly forbidden in library source:

- Implicit integer conversions or narrowing casts
- Floating-point types (`float`, `double`)
- Dynamic allocation (`malloc`, `calloc`, `realloc`, `free`)
- Standard library headers (`<stdlib.h>`, `<string.h>`, etc.)
- Global or file-scope mutable state (`static` variables)
- Variable-length arrays or `alloca`
- Recursion
- `goto`
- `assert()` -- use error return codes instead

## ABI and Portability

- Configurable data model via `SI32_DATA_MODEL` (defined before including `si32_types.h`):
  - `SI32_DATA_MODEL_ILP32` (default) -- `si32_size_t` / `si32_ssize_t` are 32-bit
  - `SI32_DATA_MODEL_LP64` -- `si32_size_t` / `si32_ssize_t` are 64-bit
  - `SI32_DATA_MODEL_LLP64` -- `si32_size_t` / `si32_ssize_t` are 64-bit
- `si32_t` remains fixed at 32 bits in all data models
- Endianness-aware serialization functions
- Optional compiler intrinsics with portable C fallbacks
- Comprehensive test suite validating correctness across platforms

## Repository Structure

```text
libsi32/
├── si32/                   Header files (public API)
├── src/                    Implementation sources
├── tests/                  Unit tests (one test file per module)
├── scripts/                Build and CI helper scripts
├── docs/                   Engineering documentation
├── cmake/                  CMake package configuration
├── artifacts/              Generated outputs (coverage, docs, reports)
├── CMakeLists.txt          Top-level build definition
├── Doxyfile                Doxygen configuration
└── run_*.sh                Top-level automation scripts
```

## Prerequisites

- **CMake** >= 3.16
- **GCC** >= 12 (GNU C compiler with `-fanalyzer` support)
- **Clang** >= 14 (LLVM C compiler)
- **clang-format** (code formatting)
- **clang-tidy** (static analysis)
- **cppcheck** >= 2.10 with MISRA C:2012 addon
- **gcovr** (coverage report generation)
- **Doxygen** (API documentation generation)
- **Graphviz** (call/caller graph rendering for Doxygen)
- **Python 3** (requirements/traceability audit scripts)

## Building

The library uses CMake with a header-only public include path (`si32/`) and a compiled static library from `src/`.

### Quick Build

```bash
./run_build.sh --compiler gnu
```

### Build Options

```bash
./run_build.sh [options]

Options:
    --compiler <name>     Compiler: gnu | clang (REQUIRED)
    --clean               Remove build directory before configuring
    --build-dir <dir>     Build directory (default: ./build)
    --type <type>         CMake build type (default: Release)
    --generator <name>    CMake generator (e.g. Ninja, "Unix Makefiles")
    --jobs <n>            Parallel build jobs (default: half of available CPUs)
    --target <name>       Build target (repeatable)
    --tests <mode>        Test mode: auto | on | off (default: auto)
    --run-tests           Run ctest after build
    --install             Run cmake --install after build
    --prefix <path>       CMAKE_INSTALL_PREFIX value
    --cmake-arg <arg>     Extra CMake configure argument (repeatable)
    --build-arg <arg>     Extra build tool argument (repeatable)
```

### Build Types

| Type | Flags | Purpose |
| ---- | ----- | ------- |
| `Plain` | `-O0` | No optimisation, no debug -- baseline compilation check |
| `Debug` | `-O0 -g3` | Full debug symbols for interactive debugging |
| `Release` | `-O3 -DNDEBUG` | Maximum optimisation for production |
| `RelWithDebInfo` | `-O2 -g -DNDEBUG` | Optimised with debug symbols for on-site analysis |
| `MinSizeRel` | `-Os -DNDEBUG` | Size-reducing optimisation for constrained targets |
| `Coverage` | `-O0 -g --coverage` | Instrumented for gcov/gcovr coverage collection |

### CMake Integration

```cmake
find_package(si32 REQUIRED)
target_link_libraries(your_target PRIVATE si32::si32)
```

## Testing

Every module has a corresponding test file (`tests/test_si32_<module>.c`). Tests use a lightweight custom framework (`test_framework.h` / `test_harness.h`) with no external dependencies.

```bash
./run_build.sh --compiler gnu --tests on --run-tests
```

Or directly via CTest:

```bash
cd build && ctest --output-on-failure
```

## Coverage

Coverage enforcement targets **100% line, branch, and function coverage** -- a requirement for DO-178C DAL A and ISO 26262 ASIL D structural coverage objectives.

```bash
./run_coverage.sh [options]

Options:
    --threshold-line N     Line coverage threshold (default: 100)
    --threshold-branch N   Branch coverage threshold (default: 100)
    --threshold-func N     Function coverage threshold (default: 100)
    --build-dir <dir>      Build directory (default: build-coverage)
    --html                 Generate HTML report (default: yes)
    --xml                  Generate XML report (default: yes)
    --clean                Clean build directory before building
    --timeout N            Overall suite timeout in seconds (default: 300)
```

Coverage reports are generated in `artifacts/coverage/`.

## Static Analysis

### clang-tidy

```bash
./run_tidy.sh [options]

Options:
    --build-dir <dir>   Build directory with compile_commands.json (default: ./build)
    --type <type>       CMake build type (default: Release)
    --log-file <path>   Log output path (default: artifacts/clang-tidy.log)
    --fix               Apply fixes in-place
    --fix-errors        Apply fixes even if compile errors are reported (implies --fix)
    --reconfigure       Re-run CMake configure
    --no-configure      Do not run CMake configure automatically
    --cmake-arg <arg>   Extra CMake configure argument (repeatable)
    --tidy-arg <arg>    Extra clang-tidy argument (repeatable)
```

### cppcheck (MISRA C:2012)

```bash
./run_cppcheck.sh [options]

Options:
    --build-dir <dir>       GNU compile-database build directory (default: build-cppcheck)
    --type <type>           CMake build type for compile database (default: Release)
    --src-dir <dir>         Source directory to analyse (repeatable, default: ./src)
    --include-dir <dir>     Include directory (repeatable, default: ./si32)
    --suppress <id>         Suppression id (repeatable)
    --jobs <n>              Parallel jobs
    --output <path>         Report path (default: artifacts/cppcheck-misra.log)
    --fail-on-findings      Exit non-zero on MISRA findings
    --cppcheck-arg <arg>    Extra cppcheck argument (repeatable)
```

## Code Formatting

Uses `clang-format` with global configuration lookup (`--style=file`). The
formatting wrapper currently processes the configured repository C surface:
`si32.h`, `src/`, `tests/`, and `include/` when that directory is present.

```bash
./run_format.sh           # Format all sources in-place
./run_format.sh --check   # Check only (non-zero exit on diff)
```

## Documentation

API documentation is generated via Doxygen with call/caller graphs.

```bash
./run_docs.sh [options]

Options:
    --clean               Remove previous docs before generation
    --doxyfile <path>     Doxygen config file (default: ./Doxyfile)
    --log-file <path>     Log path (default: artifacts/doxygen.log)
```

Output: `artifacts/doxygen/html/`

Logs: `artifacts/doxygen.log` and `artifacts/doxygen_warnings.log`

## Requirements Traceability

Automated requirements-to-implementation-to-test traceability audit (DO-178C §7.2 compliance):

```bash
./run_req_trace_audit.sh [options]

Options:
    --root <path>             Repository root (default: script directory)
    --json-out <path>         JSON report path (default: artifacts/req_traceability_combined_audit.json)
    --md-out <path>           Markdown report path (default: artifacts/req_traceability_combined_audit.md)
    --strict-doc-sync         Treat API doc mismatches as hard failures
    --strict-traceability     Treat attribute traceability mismatches as hard failures
    --generate-matrix         Regenerate Test-Traceability-Matrix before audit
    --validate-matrix         Validate matrix generation inputs
    --report-only             Always exit 0 after generating reports
    --skip-git                Disable git-dependent checks
    --require-clean-git       Promote dirty working tree to CRITICAL (DO-178C §7.2)
    --coverage-json <path>    gcovr JSON for MC/DC and dead-code checks
    --phases <n,n,...>        Run only specified phase numbers (1-10)
```

Reports: `artifacts/req_traceability_combined_audit.json` and `.md`

When `--coverage-json` is omitted, the Python audit engine can auto-discover
`artifacts/coverage/mcdc-coverage.json` and several legacy fallback paths.
`run_qa.sh` automatically forwards a previously generated coverage JSON when one
is available so the audit can include MC/DC and dead-code evidence before the
authoritative coverage gate is rerun.

## Full QA Gate

The unified QA pipeline runs all quality gates in sequence:

```bash
./run_qa.sh [options]
```

**Gate sequence:**

1. Formatting check (`clang-format --check`)
2. GNU compiler build (`-Werror`, full warnings, `-fanalyzer`)
3. Clang compiler build (`-Werror`, full warnings)
4. clang-tidy static analysis
5. Requirements and traceability audit
6. cppcheck MISRA C:2012 analysis
7. Coverage gate (100% line / branch / function)

**Options:**

```text
    --build-type <type>             Build type (default: Release)
    --jobs <n>                      Parallel jobs
    --coverage-timeout <sec>        Coverage timeout (default: 300)
    --no-clean-builds               Reuse existing QA build directories
    --dont-allow-cppcheck-findings  Fail on any MISRA findings (strict mode)
```

All seven gates must pass for a clean QA run.

By default, the cppcheck step reports documented MISRA findings as warnings only.
Use `--dont-allow-cppcheck-findings` to promote MISRA findings to a hard
failure. If a prior coverage JSON exists, `run_qa.sh` reports which path was
selected for the audit step before it runs the final coverage gate.

## Production Build and Packaging

### Production Build

Creates release install trees and build logs for GNU and Clang:

```bash
./run_production_build.sh [options]

Options:
    --clean             Remove previous production outputs
    --jobs <n>          Parallel jobs
    --type <type>       CMake build type (default: Release)
    --generator <name>  CMake generator
```

Outputs:

- `artifacts/production/gnu/` -- GNU install tree
- `artifacts/production/clang/` -- Clang install tree
- `artifacts/production/logs/` -- copied build logs
- `artifacts/production/manifest.txt` -- build summary manifest

### Release Package

Archives a staged release handoff package into a timestamped tarball. By
default, `run_package.sh` regenerates the production build, Doxygen output,
intermediate-representation artifacts, clang-tidy log, coverage reports,
requirements-audit reports, cppcheck report, suppression scan, and copied
markdown documentation before packaging.

```bash
./run_package.sh [options]

Options:
    --clean               Clean old package files before writing a new archive
    --skip-build          Do not regenerate artifacts; package existing outputs only
    --strict-artifacts    Fail packaging when key evidence artifacts are missing
    --jobs <n>            Parallel jobs
    --type <type>         Build type forwarded to production build (default: Release)
    --generator <name>    CMake generator forwarded to production build
    --output <path>       Output archive path
```

Output: `artifacts/libsi32-production-<UTC timestamp>.tar.gz`

When `sha256sum` is available, the script also writes a sibling checksum file:
`artifacts/libsi32-production-<UTC timestamp>.tar.gz.sha256`

## Module Reference

The library is organised into domain-specific modules, each with a header (`si32/si32_<name>.h`), implementation (`src/si32_<name>.c`), and test (`tests/test_si32_<name>.c`):

| Module | Domain |
| ---- | ---- |
| `arithmetic_checked` | Checked add, sub, mul, div with overflow detection |
| `arithmetic_saturating` | Saturating arithmetic (clamps at INT32 bounds) |
| `arithmetic_wrapping` | Wrapping arithmetic (defined two's-complement) |
| `division` | Division, modulo, rounding division variants |
| `comparison` | Relational operations, min, max, clamp |
| `bitwise` | AND, OR, XOR, NOT, shifts with defined behavior |
| `bit_operations` | Popcount, CLZ, CTZ, parity, rotation |
| `bitmap` | Bitmap set/clear/test, rank, select |
| `math` | Abs, sign, power, log2, sqrt (integer) |
| `fixed` | Q16 fixed-point arithmetic and trigonometry |
| `convert` | Type-safe conversions between widths |
| `range` | Range checks, clamping, mapping |
| `interval` | Interval arithmetic and containment |
| `array` | Array operations (search, sort steps, reduce) |
| `buffer` | Ring buffer, circular operations |
| `queue` | FIFO, priority queue, heap operations |
| `stack` | Bounded stack operations |
| `linalg` | Vector/matrix operations (integer linear algebra) |
| `stats` | Mean, variance, median, running statistics |
| `signal` | DSP filters, convolution, windowing |
| `kalman` | Integer Kalman filter operations |
| `control` | PID, slew rate, transfer functions |
| `slew` | Rate-of-change limiting |
| `random` | PRNG, range sampling, whitening |
| `cryptography` | Lightweight ciphers (XTEA, SPECK, SIMON) |
| `integrity` | CRC, checksums, data integrity |
| `e2e` | End-to-end communication protection |
| `error_coding` | Hamming, parity, ECC primitives |
| `redundancy` | TMR voting, sensor fusion |
| `tmr` | Triple modular redundancy |
| `protected` | Protected storage with integrity checks |
| `constant_time` | Constant-time comparisons (side-channel safe) |
| `time` | Timestamp arithmetic, duration, timeout |
| `schedule` | Task scheduling primitives |
| `watchdog` | Watchdog timer management |
| `fsm` | Finite state machine transitions |
| `safestate` | Safe-state management and degradation |
| `health` | System health monitoring |
| `fault` | Fault code packing and diagnostics |
| `supervision` | Alive/deadline/logical supervision |
| `bist` | Built-in self-test framework |
| `diag` | OBD/diagnostic protocol helpers |
| `calibrate` | Sensor calibration (ADC, NTC, piecewise) |
| `units` | Unit conversions (temperature, speed, pressure) |
| `physics` | Physical quantity calculations |
| `nav` | Navigation (Doppler, bearing, distance) |
| `geometry` | 2D geometry (points, lines, circles, ellipses) |
| `angle` | Angle normalisation and arithmetic |
| `space` | Orbital mechanics primitives |
| `endian` | Byte-order conversion |
| `serialization` | Wire-format encode/decode |
| `protocol` | Protocol framing (COBS, SLIP, clock divider) |
| `network` | Network address and checksum helpers |
| `byte_encoding` | Base64, hex, encoding utilities |
| `graphics` | Pixel, colour, blending operations |
| `vision` | Image processing primitives |
| `embedded` | DSP intrinsic-style operations (CLZ, packed-byte) |
| `pwm` | PWM duty cycle and BLDC sector calculation |
| `lin` | LIN bus protocol helpers |
| `comqueue` | Communication queue management |
| `eventlog` | Event logging with timestamps |
| `power` | Power management helpers |
| `decimal` | Scaled decimal arithmetic |
| `rational` | Rational number operations |
| `number_theory` | GCD, LCM, primality, modular arithmetic |
| `multiprecision` | Extended-precision building blocks |
| `numerics` | Numerical stability helpers |
| `algorithm` | Generic algorithm steps (merge, partition, choose) |
| `primitives` | Low-level primitive operations |
| `constants` | Mathematical and domain constants |
| `ml` | Integer machine-learning primitives |
| `secd` | Stack-machine evaluation primitives |
| `dimunits` | Dimensional unit tagging |
| `access` | Volatile/aligned memory access wrappers |
| `misra` | MISRA compliance helpers |

## Engineering Documentation

| Document | Purpose |
| ---- | ---- |
| [API Reference](./docs/API-LIBSI32-001_Complete-Function-Reference.md) | Complete function listing |
| [SRS](./docs/SRS-LIBSI32-001_System-Requirements-Specification.md) | Software Requirements Specification |
| [TTM](./docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md) | Test-to-Requirement Traceability Matrix |
| [SVE](./docs/SVE-LIBSI32-001_System-Verification-Evidence.md) | System Verification Evidence |
| [ISM](./docs/ISM-LIBSI32-001_Integration-Safety-Manual.md) | Integration Safety Manual |
| [FAA](./docs/FAA-LIBSI32-001_Function-Attribute-Audit.md) | Function Attribute Audit |
| [MVR](./docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md) | MISRA Violation Summary and Rationale |
| [CCM](./docs/CCM-LIBSI32-001_CERT-CWE-Compliance-Mapping.md) | CERT/CWE Compliance Mapping |
| [IRR](./docs/IRR-LIBSI32-001_Independent-Review-Report.md) | Independent Review Report |

## Error Handling Convention

All fallible functions return `si32_error_t`. Computed results are written through output pointers:

```c
si32_t result;
si32_error_t err = si32_chk_add_f(a, b, &result);
if (err != SI32_SUCCESS) {
    /* handle SI32_ERROR_OVERFLOW, SI32_ERROR_NULL_POINTER, etc. */
}
```

**Error codes:**

| Code | Meaning |
| ---- | ---- |
| `SI32_SUCCESS` | Operation completed successfully |
| `SI32_ERROR_NULL_POINTER` | A required pointer parameter is NULL |
| `SI32_ERROR_OVERFLOW` | Arithmetic overflow detected |
| `SI32_ERROR_DIVIDE_BY_ZERO` | Division by zero attempted |
| `SI32_ERROR_INVALID_ARGUMENT` | Input value is invalid for the operation |
| `SI32_ERROR_DOMAIN` | Domain violation (e.g., lo > hi) |
| `SI32_ERROR_OUT_OF_RANGE` | Value outside the valid range |

**Check order:** NULL pointers → domain/argument → overflow → compute.

## Function Naming Convention

All public functions follow the pattern:

```text
si32_<prefix>_<operation>_f
```

- `si32_` -- library namespace
- `<prefix>` -- module abbreviation (e.g., `chk` for checked arithmetic, `sat` for saturating)
- `<operation>` -- descriptive verb/noun
- `_f` -- function suffix (distinguishes from macros and types)

## License

See project license file for terms.

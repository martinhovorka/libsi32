cmake_minimum_required(VERSION 3.16)

project(libsi32
    VERSION 1.0.0
    DESCRIPTION "Portable safe 32-bit integer library for safety-critical embedded systems"
    LANGUAGES C
)

# ---------------------------------------------------------------------------
# Language standard
# ---------------------------------------------------------------------------
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# Default build type: no optimisation, no debug info
# ---------------------------------------------------------------------------
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Plain" CACHE STRING
        "Build type: Debug | Release | RelWithDebInfo | MinSizeRel | Plain | Coverage" FORCE)
endif()

# ---------------------------------------------------------------------------
# Build type flag definitions (all types explicitly specified)
# ---------------------------------------------------------------------------

# Plain: absolutely no optimisation, no debug symbols
set(CMAKE_C_FLAGS_PLAIN          "-O0"
    CACHE STRING "C flags for the Plain build type." FORCE)

# Coverage: no optimisation, debug symbols required for gcov instrumentation
set(CMAKE_C_FLAGS_COVERAGE       "-O0 -g --coverage -fprofile-arcs -ftest-coverage"
    CACHE STRING "C flags for the Coverage build type." FORCE)
set(CMAKE_EXE_LINKER_FLAGS_COVERAGE    "--coverage"
    CACHE STRING "Linker flags for the Coverage build type." FORCE)
set(CMAKE_SHARED_LINKER_FLAGS_COVERAGE "--coverage"
    CACHE STRING "Shared linker flags for the Coverage build type." FORCE)

# Debug: absolutely no optimisation, maximum debug symbols (level 3, includes macros)
set(CMAKE_C_FLAGS_DEBUG          "-O0 -g3"
    CACHE STRING "C flags for the Debug build type." FORCE)

# Release: maximum optimisation, no debug symbols
set(CMAKE_C_FLAGS_RELEASE        "-O3 -DNDEBUG"
    CACHE STRING "C flags for the Release build type." FORCE)

# RelWithDebInfo: release optimisation with full debug symbols for on-site debugging
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-O2 -g -DNDEBUG"
    CACHE STRING "C flags for the RelWithDebInfo build type." FORCE)

# MinSizeRel: size-reducing optimisations only, no debug symbols
set(CMAKE_C_FLAGS_MINSIZEREL     "-Os -DNDEBUG"
    CACHE STRING "C flags for the MinSizeRel build type." FORCE)

mark_as_advanced(
    CMAKE_C_FLAGS_COVERAGE
    CMAKE_EXE_LINKER_FLAGS_COVERAGE
    CMAKE_SHARED_LINKER_FLAGS_COVERAGE
)

# ---------------------------------------------------------------------------
# Gather sources
# ---------------------------------------------------------------------------
file(GLOB SI32_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

# ---------------------------------------------------------------------------
# Library target
# ---------------------------------------------------------------------------
add_library(si32 ${SI32_SOURCES})
add_library(si32::si32 ALIAS si32)

target_include_directories(si32
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/si32>
        $<INSTALL_INTERFACE:include>
)

# ---------------------------------------------------------------------------
# Compiler warnings (applied to si32 only; consumers inherit none)
# ---------------------------------------------------------------------------
if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    # GCC 14 - exhaustive warning set, strictest possible for C99.
    # Every flag is explicitly listed so the intent is self-documenting.
    target_compile_options(si32 PRIVATE

        # -- Static analyser (enables all -Wanalyzer-* diagnostics) ----------
        -fanalyzer

        # -- Strict aliasing analysis -----------------------------------------
        -fstrict-aliasing               # Enable strict-aliasing (needed at -O0)

        # -- Treat every warning as an error ----------------------------------
        -Werror

        # -- Base warning suites -----------------------------------------------
        -Wall                           # Large set of common warnings
        -Wextra                         # Extra warnings not enabled by -Wall
        -Wpedantic                      # Strict ISO C99 conformance

        # -- Conversion / type-system -----------------------------------------
        -Warith-conversion              # Implicit conversions in arithmetic
        -Wbad-function-cast             # Cast of function call to wrong type
        -Wcast-align=strict             # Pointer cast increases required alignment
        -Wcast-function-type            # Cast between incompatible function-ptr types
        -Wcast-qual                     # Cast that discards a type qualifier
        -Wconversion                    # Implicit value-changing conversions
        -Wdouble-promotion              # float implicitly promoted to double
        -Wenum-compare                  # Comparison between different enum types
        -Wenum-conversion               # Implicit conversion between enum types
        -Wfloat-conversion              # Implicit float <-> integer conversion
        -Wfloat-equal                   # Equality comparison of floating-point values
        -Wimplicit                      # Any implicit declaration
        -Wimplicit-function-declaration # Function called before it is declared
        -Wimplicit-int                  # Declaration without a type specifier
        -Wint-conversion                # Incompatible integer/pointer conversion
        -Wint-in-bool-context           # Integer used in a boolean context
        -Wint-to-pointer-cast           # Integer cast to pointer
        -Wnarrowing                     # Narrowing conversions in initializers
        -Wpointer-sign                  # Signed/unsigned pointer type mismatch
        -Wpointer-to-int-cast           # Pointer cast to integer
        -Wsign-compare                  # Signed/unsigned comparison
        -Wsign-conversion               # Implicit signed <-> unsigned conversion
        -Wtype-limits                   # Always-true/false comparisons due to ranges

        # -- Memory / pointer safety -------------------------------------------
        -Walloca                        # Any use of alloca(3)
        -Walloc-zero                    # Zero-size allocation calls
        -Warray-bounds=2                # Out-of-bounds array access (max checks)
        -Warray-parameter=2             # Suspicious array-type function parameters
        -Wdangling-else                 # Misleading if/else body nesting
        -Wdangling-pointer=2            # Dangling pointer detection (strict)
        -Wflex-array-member-not-at-end  # Flexible array member not at end of struct
        -Wfree-nonheap-object           # free() called on non-heap memory
        -Wmemset-elt-size               # Memset size vs element-size mismatch
        -Wmemset-transposed-args        # Transposed value/size args to memset
        -Wmismatched-dealloc            # Allocation/deallocation function mismatch
        -Wnonnull                       # NULL passed to a parameter marked nonnull
        -Wnonnull-compare               # Non-null parameter compared against NULL
        -Wnull-dereference              # Potential null pointer dereference
        -Wpointer-arith                 # Arithmetic on void* or function pointers
        -Wpointer-compare               # Pointer compared with == to integer 0
        -Wrestrict                      # Overlapping restrict-qualified arguments
        -Wreturn-local-addr             # Return address of local variable
        -Wsizeof-array-argument         # sizeof applied to an array function parameter
        -Wsizeof-array-div              # Division of sizeof array / sizeof element
        -Wsizeof-pointer-div            # sizeof(ptr) / sizeof(*ptr) looks wrong
        -Wsizeof-pointer-memaccess      # Size argument to mem* is sizeof a pointer
        -Wstack-protector               # Functions that don't get stack protection
        -Wstringop-overflow=4           # Overflows in string/memory builtins (max)
        -Wstringop-overread             # Over-read in string builtins
        -Wstringop-truncation           # String truncation by bounded copy builtins
        -Wuse-after-free=3              # Use-after-free detection (max level)
        -Wvla                           # Variable-length arrays
        -Wvla-parameter                 # VLA type used as a function parameter

        # -- Format strings ----------------------------------------------------
        -Wformat=2                      # Strict format-string checking (max)
        -Wformat-contains-nul           # Format string contains embedded NUL
        -Wformat-nonliteral             # Non-literal format string argument
        -Wformat-overflow=2             # Format-string output buffer overflow (max)
        -Wformat-security               # Dangerous format-string patterns
        -Wformat-signedness             # Signed/unsigned mismatch with %d/%u
        -Wformat-truncation=2           # Format-string output truncation (max)
        -Wformat-y2k                    # Year-2000 hazards in strftime format
        -Wformat-zero-length            # Zero-length format string

        # -- Control flow / initialisation -------------------------------------
        -Winfinite-recursion            # Infinite recursion detected
        -Winit-self                     # Variable initialised to itself
        -Wjump-misses-init              # goto jumps over a variable initialisation
        -Wmaybe-uninitialized           # Potentially uninitialised variable
        -Wmisleading-indentation        # Indentation does not match block structure
        -Wmultistatement-macros         # Multi-statement macro without braces
        -Wreturn-mismatch               # Return-type/expression type mismatch
        -Wreturn-type                   # Missing or wrong return type
        -Wsequence-point                # Undefined behaviour due to sequence points
        -Wswitch                        # Switch with missing enum cases
        -Wswitch-default                # Switch statement without a default case
        -Wswitch-enum                   # Enum switch with unhandled enumerators
        -Wswitch-outside-range          # Switch case value outside the enum range
        -Wswitch-unreachable            # Code before the first switch case
        -Wuninitialized                 # Definitely uninitialised variable
        -Wunreachable-code              # Code that can never be executed

        # -- Overflow / arithmetic ---------------------------------------------
        -Wdiv-by-zero                   # Integer division by constant zero
        -Woverflow                      # Constant overflow in an expression
        -Wshift-count-negative          # Negative shift count
        -Wshift-count-overflow          # Shift count >= bit-width of the type
        -Wshift-negative-value          # Left-shift of a negative value
        -Wshift-overflow=2              # Shift produces an overflowed result (max)
        -Wstrict-overflow=5             # Signed-overflow UB assumptions (max)
        -Wtautological-compare          # Always-true or always-false comparison
        -Wxor-used-as-pow               # XOR used where ** (power) was intended

        # -- Declarations / prototypes / linkage -------------------------------
        -Wc++-compat                    # C code that is not valid C++
        -Wdeclaration-after-statement   # Mixed declarations and code (C89 style)
        -Wdiscarded-array-qualifiers    # Qualifiers discarded on array parameter
        -Wdiscarded-qualifiers          # Qualifiers discarded from pointer target
        -Wmissing-braces                # Missing braces in aggregate initializer
        -Wmissing-declarations          # Function defined without prior declaration
        -Wmissing-field-initializers    # Struct member missing from initializer
        -Wmissing-format-attribute      # Missing __format__ attribute
        -Wmissing-noreturn              # Missing __attribute__((noreturn))
        -Wmissing-parameter-type        # K&R function with no parameter types
        -Wmissing-prototypes            # Global function lacks prior prototype
        -Wmissing-variable-declarations # Global variable lacks prior declaration
        -Wnested-externs                # extern declaration inside a function
        -Wold-style-declaration         # Old-style (pre-C89) declaration
        -Wold-style-definition          # Old-style (K&R) function definition
        -Wpacked                        # packed attribute may change alignment
        -Wpacked-bitfield-compat        # Packed bitfield ABI compatibility
        -Wpacked-not-aligned            # Packed struct has an under-aligned member
        -Wpadded                        # Padding inserted into struct/union
        -Wredundant-decls               # More than one declaration of the same thing
        -Wshadow                        # Local hides any outer declaration
        -Wstrict-prototypes             # Function declared without a prototype

        # -- Strict aliasing ---------------------------------------------------
        -Wstrict-aliasing=1             # Strictest aliasing check (most warnings)

        # -- Flexible array member strictness ---------------------------------
        -fstrict-flex-arrays=3          # Only trailing [] are flexible array members
        -Wstrict-flex-arrays            # Warn on accesses violating the above level

        # -- Suggested attributes ----------------------------------------------
        -Wsuggest-attribute=cold        # Suggest __attribute__((cold))
        -Wsuggest-attribute=const       # Suggest __attribute__((const))
        -Wsuggest-attribute=format      # Suggest __attribute__((format(...)))
        -Wsuggest-attribute=malloc      # Suggest __attribute__((malloc))
        -Wsuggest-attribute=noreturn    # Suggest __attribute__((noreturn))
        -Wsuggest-attribute=pure        # Suggest __attribute__((pure))
        -Wsuggest-attribute=returns_nonnull  # Suggest returns_nonnull attribute

        # -- Preprocessing / macros --------------------------------------------
        -Wexpansion-to-defined          # defined used outside #if / #elif
        -Wnormalized=nfkc               # Identifiers not in NFKC normalisation
        -Wtrigraphs                     # Trigraph sequences in source
        -Wundef                         # Undefined macro used in #if
        -Wunknown-pragmas               # Unrecognised #pragma directive
        -Wunused-macros                 # Macros defined but never used
        -Wvariadic-macros               # Variadic macro misuse

        # -- Unused entities ---------------------------------------------------
        -Wunused                        # All -Wunused-* sub-warnings
        -Wunused-but-set-parameter      # Parameter is set but never read
        -Wunused-but-set-variable       # Variable is set but never read
        -Wunused-const-variable=2       # Static const variable never used (max)
        -Wunused-function               # Static function never used
        -Wunused-label                  # Label defined but never referenced
        -Wunused-local-typedefs         # Typedef that is never used
        -Wunused-macros                 # Macro defined but never expanded
        -Wunused-parameter              # Function parameter never used
        -Wunused-result                 # Return value of warn_unused_result ignored
        -Wunused-value                  # Expression result is not used
        -Wunused-variable               # Variable declared but never used

        # -- Miscellaneous ------------------------------------------------------
        -Waggregate-return              # Function returns a struct or union
        -Waggressive-loop-optimizations # Loop assumes no signed overflow (UB-based)
        -Wattribute-alias=2             # attribute alias incompatibilities (max)
        -Wattribute-warning             # Calls to functions with warning attribute
        -Wbidi-chars=any,ucn            # Bidirectional control characters
        -Wcalloc-transposed-args        # Transposed nmemb/size args to calloc
        -Wdate-time                     # __DATE__/__TIME__ (reproducibility hazard)
        -Wdisabled-optimization         # Requested optimisation is not possible
        -Wduplicated-branches           # if/else branches have identical bodies
        -Wduplicated-cond               # Duplicate conditions in if/else-if chain
        -Wduplicate-decl-specifier      # Redundant declaration specifier
        -Wempty-body                    # Empty body in if/while/do statement
        -Wframe-address                 # Suspicious __builtin_frame_address use
        -Wignored-attributes            # __attribute__ that is silently ignored
        -Wignored-qualifiers            # cv-qualifier on return type has no effect
        -Wimplicit-fallthrough=5        # Fall-through: only __attribute__((fallthrough)) accepted
        -Wincompatible-pointer-types    # Incompatible pointer-type assignment
        -Winline                        # Inline function that cannot be inlined
        -Winvalid-memory-model          # Atomic operation with invalid memory model
        -Winvalid-pch                   # Precompiled header cannot be used
        -Winvalid-utf8                  # Invalid UTF-8 byte sequences in source
        -Wlogical-not-parentheses       # ! applied to a comparison expression
        -Wlogical-op                    # Suspicious logical operator in expression
        -Wmain                          # Suspicious main() declaration
        -Wmultichar                     # Multi-character character constants
        -Woverride-init                 # Field overridden in a designated initializer
        -Woverride-init-side-effects    # Side effects in an overridden initializer
        -Wparentheses                   # Parentheses recommended for clarity
        -Wpragmas                       # Misuse of #pragma
        -Wscalar-storage-order          # scalar_storage_order attribute issues
        -Wsync-nand                     # __sync_fetch_and_nand usage
        -Wtrampolines                   # Trampoline code generated for nested fn
        -Wtrivial-auto-var-init         # auto variable init that is trivially zero
        -Wunsafe-loop-optimizations     # Loop that GCC cannot prove is safe
        -Wunsuffixed-float-constants    # Float constants without f / l suffix
        -Wvarargs                       # Incorrect va_start / va_arg usage
        -Wvector-operation-performance  # Vector op performed in scalar code
        -Wvolatile-register-var         # volatile on a register variable
        -Wwrite-strings                 # String literals given type const char[]
        -Wzero-length-bounds            # Zero-length array bound in access
    )
elseif(CMAKE_C_COMPILER_ID MATCHES "Clang")
    # Clang - exhaustive warning set, strictest possible for C99.
    # Every flag is explicitly listed so the intent is self-documenting.

    # -- Static analyser via clang-tidy (uses .clang-tidy config) --------
    find_program(CLANG_TIDY_EXECUTABLE NAMES clang-tidy)
    if(CLANG_TIDY_EXECUTABLE)
        set_target_properties(si32 PROPERTIES
            C_CLANG_TIDY "${CLANG_TIDY_EXECUTABLE};-allow-enabling-analyzer-alpha-checkers"
        )
    else()
        message(WARNING "clang-tidy not found -- static analysis disabled. Install: apt install clang-tidy")
    endif()

    target_compile_options(si32 PRIVATE
    
        # -- Treat every warning as an error ----------------------------------
        -Werror

        # -- Base warning suites -----------------------------------------------
        -Wall                           # Large set of common warnings
        -Wextra                         # Extra warnings not enabled by -Wall
        -Wpedantic                      # Strict ISO C99 conformance

        # -- Conversion / type-system -----------------------------------------
        -Wbitfield-enum-conversion      # Bitfield too small for all enum values
        -Wbool-conversion               # Implicit boolean conversion
        -Wcast-align                    # Pointer cast increases required alignment
        -Wcast-qual                     # Cast that discards a type qualifier
        -Wconversion                    # Implicit value-changing conversions
        -Wconstant-conversion           # Overflow in implicit constant conversion
        -Wdouble-promotion              # float implicitly promoted to double
        -Wenum-conversion               # Implicit conversion between enum types
        -Wfloat-conversion              # Implicit float-integer conversion
        -Wfloat-equal                   # Equality comparison of floating-point values
        -Wimplicit                      # Any implicit declaration
        -Wimplicit-function-declaration # Function called before declared
        -Wimplicit-int                  # Declaration without a type specifier
        -Wint-conversion                # Incompatible integer/pointer conversion
        -Wliteral-conversion            # Implicit literal value change
        -Wnon-literal-null-conversion   # Non-literal null conversion
        -Wpointer-sign                  # Signed/unsigned pointer mismatch
        -Wshorten-64-to-32              # 64-bit value narrowed to 32-bit
        -Wsign-compare                  # Signed/unsigned comparison
        -Wsign-conversion               # Implicit signed/unsigned conversion
        -Wstring-conversion             # String literal to bool conversion

        # -- Memory / pointer safety -------------------------------------------
        -Warray-bounds                  # Out-of-bounds array access
        -Wnonnull                       # NULL passed to nonnull parameter
        -Wpointer-arith                 # Arithmetic on void* or function pointers
        -Wstring-plus-int               # String literal + integer (likely bug)
        -Wvla                           # Variable-length arrays

        # -- Format strings ----------------------------------------------------
        -Wformat=2                      # Strict format-string checking
        -Wformat-nonliteral             # Non-literal format string argument
        -Wformat-pedantic               # Extra pedantic format-string checks
        -Wformat-security               # Dangerous format-string patterns

        # -- Control flow / initialisation -------------------------------------
        -Wconditional-uninitialized     # Conditionally uninitialised variable
        -Wimplicit-fallthrough          # Unannotated fall-through in switch
        -Wmissing-field-initializers    # Struct member missing from initializer
        -Wmissing-noreturn              # Missing noreturn attribute
        -Wreturn-type                   # Missing or wrong return type
        -Wsometimes-uninitialized       # Variable sometimes uninitialised
        -Wswitch                        # Switch with missing enum cases
        -Wswitch-default                # Switch without a default case
        -Wswitch-enum                   # Enum switch with unhandled enumerators
        -Wuninitialized                 # Uninitialised variable
        -Wunreachable-code              # Code that can never be executed
        -Wunreachable-code-break        # Unreachable break statement
        -Wunreachable-code-return       # Unreachable return statement

        # -- Overflow / arithmetic ---------------------------------------------
        -Wshift-count-negative          # Negative shift count
        -Wshift-count-overflow          # Shift count >= bit-width of the type
        -Wshift-overflow                # Shift produces an overflowed result
        -Wshift-sign-overflow           # Shift into sign bit
        -Wtautological-compare          # Always-true/false comparison
        -Wtautological-constant-out-of-range-compare # Out-of-range constant compare
        -Wtautological-overlap-compare  # Overlapping tautological comparisons

        # -- Declarations / prototypes / linkage -------------------------------
        -Wdeclaration-after-statement   # Mixed declarations and code
        -Wmissing-braces                # Missing braces in aggregate initializer
        -Wmissing-declarations          # Function defined without prior declaration
        -Wmissing-prototypes            # Global function lacks prior prototype
        -Wmissing-variable-declarations # Global variable lacks prior declaration
        -Wnested-externs                # extern declaration inside a function
        -Wold-style-definition          # Old-style (K&R) function definition
        -Wpacked                        # packed attribute may change alignment
        -Wpadded                        # Padding inserted into struct/union
        -Wshadow                        # Local hides outer declaration
        -Wstrict-prototypes             # Function declared without a prototype

        # -- Preprocessing / macros --------------------------------------------
        -Wexpansion-to-defined          # defined used outside #if / #elif
        -Wundef                         # Undefined macro used in #if
        -Wunused-macros                 # Macros defined but never used

        # -- Unused entities ---------------------------------------------------
        -Wunused                        # All -Wunused-* sub-warnings
        -Wunused-parameter              # Function parameter never used
        -Wunused-function               # Static function never used
        -Wunused-label                  # Label defined but never referenced
        -Wunused-value                  # Expression result is not used
        -Wunused-variable               # Variable declared but never used
        -Wused-but-marked-unused        # Entity marked unused but actually used

        # -- Miscellaneous ------------------------------------------------------
        -Waggregate-return              # Function returns a struct or union
        -Wassign-enum                   # Assignment to enum with out-of-range value
        -Wcomma                         # Suspicious comma operator usage
        -Wcompound-token-split          # Compound token split across macros
        -Wdate-time                     # __DATE__/__TIME__ (reproducibility hazard)
        -Wdisabled-macro-expansion      # Macro expansion disabled
        -Wduplicate-enum                # Duplicate enumerator values
        -Wempty-body                    # Empty body in if/while/do statement
        -Wextra-semi                    # Extra semicolons
        -Wgcc-compat                    # GCC compatibility issues
        -Wheader-guard                  # Header guard does not match filename
        -Wincompatible-pointer-types    # Incompatible pointer-type assignment
        -Wloop-analysis                 # Loop body never executed / infinite loop
        -Wmultichar                     # Multi-character character constants
        -Wnewline-eof                   # Missing newline at end of file
        -Wover-aligned                  # Over-aligned type in allocation
        -Wparentheses                   # Parentheses recommended for clarity
        -Wsentinel                      # Missing sentinel in variadic call
        -Wstatic-in-inline              # Static variable in inline function
        -Wvector-conversion             # Incompatible vector type conversion
        -Wwrite-strings                 # String literals given type const char[]
    )
elseif(MSVC)
    target_compile_options(si32 PRIVATE /W4 /WX /permissive- /analyze)
endif()

# ---------------------------------------------------------------------------
# Optional: install rules
# ---------------------------------------------------------------------------
include(GNUInstallDirs)

install(TARGETS si32
    EXPORT si32Targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY si32/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/si32
)

install(FILES si32.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT si32Targets
    FILE si32Targets.cmake
    NAMESPACE si32::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/si32
)

# ---------------------------------------------------------------------------
# CMake package config
# ---------------------------------------------------------------------------
include(CMakePackageConfigHelpers)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/si32Config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/si32Config.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/si32
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/si32ConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/si32Config.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/si32ConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/si32
)

# ---------------------------------------------------------------------------
# Tests (optional, off by default to keep consumer builds fast)
# ---------------------------------------------------------------------------
option(SI32_BUILD_TESTS "Build si32 unit tests" OFF)

if(SI32_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ---------------------------------------------------------------------------
# Coverage option (enables tests + coverage build type + report generation)
# ---------------------------------------------------------------------------
option(SI32_BUILD_COVERAGE "Build with coverage instrumentation and generate reports" OFF)

if(SI32_BUILD_COVERAGE)
    # Force tests on and coverage build type
    set(SI32_BUILD_TESTS ON CACHE BOOL "Build si32 unit tests" FORCE)
    if(NOT SI32_BUILD_TESTS)
        enable_testing()
        add_subdirectory(tests)
    endif()

    # Custom 'coverage' target: run tests + generate gcovr report + enforce thresholds
    find_program(GCOVR_EXECUTABLE gcovr)
    if(GCOVR_EXECUTABLE)
        file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/coverage)
        add_custom_target(coverage
            COMMAND ${CMAKE_CTEST_COMMAND} --test-dir ${CMAKE_BINARY_DIR}
                    --timeout 30 --output-on-failure
            COMMAND ${GCOVR_EXECUTABLE}
                    --root ${CMAKE_SOURCE_DIR}
                    --filter "src/"
                    --branches
                    --print-summary
                    --html-details ${CMAKE_BINARY_DIR}/coverage/index.html
                    --xml ${CMAKE_BINARY_DIR}/coverage/coverage.xml
                    --fail-under-line 100.0
                    --fail-under-branch 100.0
                    --fail-under-function 100.0
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running tests and generating coverage report (target: 100%)"
        )
    else()
        message(WARNING "gcovr not found -- 'coverage' target unavailable. Install: pip install gcovr")
    endif()
endif()

# ---------------------------------------------------------------------------
# Documentation (optional)
# ---------------------------------------------------------------------------
option(SI32_BUILD_DOCS "Enable documentation target" ON)

if(SI32_BUILD_DOCS)
    find_package(Doxygen QUIET)
    find_program(SI32_DOT_EXECUTABLE dot)

    if(DOXYGEN_FOUND AND SI32_DOT_EXECUTABLE)
        add_custom_target(docs
            COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_SOURCE_DIR}/artifacts/doxygen
            COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Generating API documentation with Doxygen"
            VERBATIM
        )
    else()
        message(STATUS "Doxygen and/or Graphviz 'dot' not found -- 'docs' target unavailable.")
    endif()
endif()

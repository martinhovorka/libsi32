// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32.h
 * @brief Safe 32-bit signed integer arithmetic and utility library.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * @mainpage libsi32 -- Safe Integer Library
 *
 * libsi32 provides deterministic, overflow-safe 32-bit signed integer
 * operations for safety-critical embedded systems.  The library targets the
 * highest integrity levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4,
 * ECSS Category A, and NASA Class A.
 *
 * All functions are reentrant, thread-safe, free of dynamic allocation, and
 * free of global state.  The library compiles under strict C99 with no
 * external dependencies.
 *
 * This is the umbrella header -- include this file to get the full library.
 * Individual headers can also be included separately for finer control.
 *
 * @par Documentation Map
 * - @ref docs_index_page "Documentation Hub" -- central navigation page for
 *   API browsing, traceability, verification, and assurance artifacts.
 * - @ref srs_page "SRS-LIBSI32-001" -- canonical requirement definitions with
 *   anchored requirement IDs.
 * - @ref api_page "API-LIBSI32-001" -- complete function reference and module
 *   organization.
 * - @ref ttm_page "TTM-LIBSI32-001" -- bidirectional requirement-to-test
 *   mapping.
 * - @ref sve_page "SVE-LIBSI32-001" -- cross-cutting verification evidence
 *   and artifact mapping.
 * - @ref ism_page "ISM-LIBSI32-001" -- integration and deployment guidance.
 * - @ref faa_page "FAA-LIBSI32-001" -- function-attribute audit workflow.
 * - @ref ccm_page "CCM-LIBSI32-001" -- CERT C and CWE compliance mapping.
 * - @ref mvr_page "MVR-LIBSI32-001" -- MISRA C:2012 deviation summary.
 * - <a href="modules.html">Module Groups</a> -- domain-oriented API browsing.
 * - <a href="files.html">Files</a> -- header/source browsing with include
 *   relationships.
 * - <a href="globals.html">Globals</a> -- C symbol-oriented browsing.
 * - <a href="pages.html">Formal Pages</a> -- generated index of project
 *   assurance documents.
 * - <a href="test.html">Test List</a> -- extracted test cases documented
 *   with explicit test-case annotations.
 *
 * @par Environmental Assumptions
 * - Architecture: 32-bit minimum word size, two's complement signed integers.
 * - Endianness: Library is endian-neutral except where explicitly documented
 *   (si32_endian.h, si32_byte_encoding.h, si32_serialization.h).
 * - Compiler: ISO C99 conformant. No GNU or vendor extensions required.
 * - Concurrency: All functions are reentrant and thread-safe. No shared
 *   mutable state exists. Functions may be called from ISR context.
 * - Stack: All functions execute with bounded stack depth. No recursion.
 *   Maximum stack frame depth is O(1) unless individually annotated.
 * - Memory: No dynamic allocation (malloc/free). No global mutable state.
 * - Floating-point: Not used. Pure integer arithmetic only.
 *
 * @par Error Propagation Model
 * All fallible functions return @c si32_error_t.  The caller SHALL check
 * the return value before using output parameters.
 * - On @c SI32_SUCCESS: output parameters contain valid, well-defined results.
 * - On any error return: output parameters are NOT modified. Their value
 *   remains whatever it was prior to the call (unchanged-on-error guarantee).
 * - Ignoring an error return value is a programming error and may lead to
 *   the use of stale or indeterminate output data.
 * - Functions marked @c SI32_ATTR_CONST or @c SI32_ATTR_PURE that return
 *   values directly (not via pointer) cannot fail and have no error path.
 *
 * @par Safety Qualification
 * This library is designed and implemented to satisfy the following standards:
 * - DO-178C DAL A (aerospace)
 * - ISO 26262 ASIL D (automotive)
 * - EN 50128 SIL 4 (railway)
 * - ECSS-E-ST-40C Category A (space)
 * - NASA-STD-8739.8 Class A (NASA)
 *
 * @see si32/si32_types.h  Core type definitions and error codes.
 * @see si32/si32_constants.h  Fundamental constant accessors.
 *
 * Part of libsi32 -- see si32.h.
 */

#ifndef LIBSI32_H
#define LIBSI32_H

#include "si32/si32_types.h"

#include "si32/si32_access.h"
#include "si32/si32_algorithm.h"
#include "si32/si32_angle.h"
#include "si32/si32_arithmetic_checked.h"
#include "si32/si32_arithmetic_saturating.h"
#include "si32/si32_arithmetic_wrapping.h"
#include "si32/si32_array.h"
#include "si32/si32_bist.h"
#include "si32/si32_bit_operations.h"
#include "si32/si32_bitmap.h"
#include "si32/si32_bitwise.h"
#include "si32/si32_buffer.h"
#include "si32/si32_byte_encoding.h"
#include "si32/si32_calibrate.h"
#include "si32/si32_comparison.h"
#include "si32/si32_comqueue.h"
#include "si32/si32_constant_time.h"
#include "si32/si32_constants.h"
#include "si32/si32_control.h"
#include "si32/si32_convert.h"
#include "si32/si32_cryptography.h"
#include "si32/si32_decimal.h"
#include "si32/si32_diag.h"
#include "si32/si32_dimunits.h"
#include "si32/si32_division.h"
#include "si32/si32_e2e.h"
#include "si32/si32_embedded.h"
#include "si32/si32_endian.h"
#include "si32/si32_error_coding.h"
#include "si32/si32_eventlog.h"
#include "si32/si32_fault.h"
#include "si32/si32_fixed.h"
#include "si32/si32_fsm.h"
#include "si32/si32_geometry.h"
#include "si32/si32_graphics.h"
#include "si32/si32_health.h"
#include "si32/si32_integrity.h"
#include "si32/si32_interval.h"
#include "si32/si32_kalman.h"
#include "si32/si32_lin.h"
#include "si32/si32_linalg.h"
#include "si32/si32_math.h"
#include "si32/si32_misra.h"
#include "si32/si32_ml.h"
#include "si32/si32_multiprecision.h"
#include "si32/si32_nav.h"
#include "si32/si32_network.h"
#include "si32/si32_number_theory.h"
#include "si32/si32_numerics.h"
#include "si32/si32_physics.h"
#include "si32/si32_power.h"
#include "si32/si32_primitives.h"
#include "si32/si32_protected.h"
#include "si32/si32_protocol.h"
#include "si32/si32_pwm.h"
#include "si32/si32_queue.h"
#include "si32/si32_random.h"
#include "si32/si32_range.h"
#include "si32/si32_rational.h"
#include "si32/si32_redundancy.h"
#include "si32/si32_safestate.h"
#include "si32/si32_schedule.h"
#include "si32/si32_secd.h"
#include "si32/si32_serialization.h"
#include "si32/si32_signal.h"
#include "si32/si32_slew.h"
#include "si32/si32_space.h"
#include "si32/si32_stack.h"
#include "si32/si32_stats.h"
#include "si32/si32_supervision.h"
#include "si32/si32_time.h"
#include "si32/si32_tmr.h"
#include "si32/si32_units.h"
#include "si32/si32_vision.h"
#include "si32/si32_watchdog.h"

#endif /* LIBSI32_H */

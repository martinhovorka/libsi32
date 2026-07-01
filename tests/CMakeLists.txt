# ---------------------------------------------------------------------------
# libsi32 -- Unit Test Build Configuration
# ---------------------------------------------------------------------------
# Compliance: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4
# All tests SHALL complete within bounded time (timeout enforced).
# ---------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.16)

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

# Per-test-executable timeout in seconds (CTest level)
set(SI32_TEST_TIMEOUT 10 CACHE STRING "Timeout per test executable (seconds)")

# Per-test-function timeout in seconds (fork-based harness level)
set(SI32_TEST_FUNC_TIMEOUT 5 CACHE STRING "Timeout per test function (seconds)")

# ---------------------------------------------------------------------------
# Macro: add a test module
# Creates one executable per module, links against si32, registers with CTest.
# ---------------------------------------------------------------------------
macro(si32_add_test_module MODULE_NAME)
    set(_target test_si32_${MODULE_NAME})
    add_executable(${_target} test_si32_${MODULE_NAME}.c)
    target_link_libraries(${_target} PRIVATE si32)
    target_include_directories(${_target} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/si32
    )
    # Pass timeout configuration and POSIX feature test macro to test harness
    target_compile_definitions(${_target} PRIVATE
        SI32_TEST_TIMEOUT_SECONDS=${SI32_TEST_FUNC_TIMEOUT}
        _DEFAULT_SOURCE
    )
    if(CMAKE_C_COMPILER_ID MATCHES "Clang")
        target_compile_options(${_target} PRIVATE
            -Wno-pointer-sign
        )
    endif()
    # Register with CTest
    add_test(NAME si32_${MODULE_NAME} COMMAND ${_target})
    set_tests_properties(si32_${MODULE_NAME} PROPERTIES
        TIMEOUT ${SI32_TEST_TIMEOUT}
        LABELS "si32"
    )
endmacro()

# ---------------------------------------------------------------------------
# Test Modules (add as tests are implemented)
# ---------------------------------------------------------------------------

si32_add_test_module(constants)
si32_add_test_module(arithmetic_checked)
si32_add_test_module(arithmetic_saturating)
si32_add_test_module(arithmetic_wrapping)
si32_add_test_module(division)
si32_add_test_module(math)
si32_add_test_module(comparison)
si32_add_test_module(bitwise)
si32_add_test_module(bit_operations)
si32_add_test_module(range)
si32_add_test_module(convert)
si32_add_test_module(interval)
si32_add_test_module(array)
si32_add_test_module(fixed)
si32_add_test_module(buffer)
si32_add_test_module(stack)
si32_add_test_module(queue)
si32_add_test_module(signal)
si32_add_test_module(stats)
si32_add_test_module(time)
si32_add_test_module(control)
si32_add_test_module(access)
si32_add_test_module(algorithm)
si32_add_test_module(angle)
si32_add_test_module(bist)
si32_add_test_module(bitmap)
si32_add_test_module(byte_encoding)
si32_add_test_module(calibrate)
si32_add_test_module(comqueue)
si32_add_test_module(constant_time)
si32_add_test_module(cryptography)
si32_add_test_module(decimal)
si32_add_test_module(diag)
si32_add_test_module(dimunits)
si32_add_test_module(e2e)
si32_add_test_module(embedded)
si32_add_test_module(endian)
si32_add_test_module(error_coding)
si32_add_test_module(eventlog)
si32_add_test_module(fault)
si32_add_test_module(fsm)
si32_add_test_module(geometry)
si32_add_test_module(graphics)
si32_add_test_module(health)
si32_add_test_module(integrity)
si32_add_test_module(kalman)
si32_add_test_module(lin)
si32_add_test_module(linalg)
si32_add_test_module(misra)
si32_add_test_module(ml)
si32_add_test_module(multiprecision)
si32_add_test_module(nav)
si32_add_test_module(network)
si32_add_test_module(number_theory)
si32_add_test_module(numerics)
si32_add_test_module(physics)
si32_add_test_module(power)
si32_add_test_module(primitives)
si32_add_test_module(protected)
si32_add_test_module(protocol)
si32_add_test_module(pwm)
si32_add_test_module(random)
si32_add_test_module(rational)
si32_add_test_module(redundancy)
si32_add_test_module(safestate)
si32_add_test_module(schedule)
si32_add_test_module(secd)
si32_add_test_module(serialization)
si32_add_test_module(slew)
si32_add_test_module(space)
si32_add_test_module(supervision)
si32_add_test_module(tmr)
si32_add_test_module(units)
si32_add_test_module(vision)
si32_add_test_module(watchdog)

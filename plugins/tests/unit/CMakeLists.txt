# This code is part of Qiskit.
#
# (C) Copyright IBM 2025
#
# This code is licensed under the Apache License, Version 2.0. You may
# obtain a copy of this license in the LICENSE.txt file in the root directory
# of this source tree or at http://www.apache.org/licenses/LICENSE-2.0.
#
# Any modifications or derivative works of this code must retain this
# copyright notice, and modified files need to carry a notice indicating
# that they have been altered from the originals.

cmake_minimum_required(VERSION 3.10)
set(CMAKE_C_STANDARD 11)
project("spank_qrmi_unit_tests" LANGUAGES C)

# Unity test framework
set(UNITY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/unity)
add_library(unity STATIC ${UNITY_DIR}/unity.c)
target_include_directories(unity PUBLIC ${UNITY_DIR})

# Source files from spank_qrmi
set(SPANK_QRMI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../spank_qrmi)

# Test executables
enable_testing()

# Test for buf.c
add_executable(test_buf
    test_buf.c
    ${SPANK_QRMI_DIR}/buf.c
)
target_include_directories(test_buf PRIVATE ${SPANK_QRMI_DIR})
target_link_libraries(test_buf unity)
target_compile_options(test_buf PRIVATE -Wall -Wextra -Werror -O2 -pedantic)
add_test(NAME test_buf COMMAND test_buf)

# Test for strbuf.c
add_executable(test_strbuf
    test_strbuf.c
    ${SPANK_QRMI_DIR}/strbuf.c
)
target_include_directories(test_strbuf PRIVATE ${SPANK_QRMI_DIR})
target_link_libraries(test_strbuf unity)
target_compile_options(test_strbuf PRIVATE -Wall -Wextra -Werror -O2 -pedantic)
add_test(NAME test_strbuf COMMAND test_strbuf)

# Test for utility functions
add_executable(test_utils
    test_utils.c
)
target_include_directories(test_utils PRIVATE ${SPANK_QRMI_DIR})
target_link_libraries(test_utils unity)
target_compile_options(test_utils PRIVATE -Wall -Wextra -Werror -O2 -pedantic)
add_test(NAME test_utils COMMAND test_utils)

# Run all tests
add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS test_buf test_strbuf test_utils
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
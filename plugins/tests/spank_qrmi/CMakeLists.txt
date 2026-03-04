# This code is part of Qiskit.
#
# (C) Copyright IBM 2025
#
# This program and the accompanying materials are made available under the
# terms of the GNU General Public License version 3, as published by the
# Free Software Foundation.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/gpl-3.0.txt>

cmake_minimum_required(VERSION 3.10)
set(CMAKE_C_STANDARD 11)
SET(CMAKE_OSX_DEPLOYMENT_TARGET 15.2)

project("spank_qrmi_tests" LANGUAGES C)

# Find CUnit
find_library(CUNIT_LIBRARY NAMES cunit libcunit cunitlib)
find_path(CUNIT_INCLUDE_DIR NAMES CUnit/CUnit.h)

if(NOT CUNIT_LIBRARY OR NOT CUNIT_INCLUDE_DIR)
    message(FATAL_ERROR "CUnit library not found. Please install CUnit development package.")
endif()

# Source files from spank_qrmi
set(SPANK_QRMI_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../spank_qrmi)
set(SPANK_QRMI_SOURCES
    ${SPANK_QRMI_SRC_DIR}/buf.c
    ${SPANK_QRMI_SRC_DIR}/strbuf.c
)

# Test source files
set(TEST_SOURCES
    src/test_buf.c
    src/test_strbuf.c
    src/test_utils.c
    src/test_main.c
)

# Create test executable
add_executable(spank_qrmi_test ${TEST_SOURCES} ${SPANK_QRMI_SOURCES})

# Include directories
target_include_directories(spank_qrmi_test PRIVATE
    ${CUNIT_INCLUDE_DIR}
    ${SPANK_QRMI_SRC_DIR}
)

# Link libraries
target_link_libraries(spank_qrmi_test PRIVATE ${CUNIT_LIBRARY})

# Compiler options
target_compile_options(spank_qrmi_test PRIVATE
    -Wall -Wextra -Werror -O2 -pedantic -Wconversion -Wwrite-strings
)

# Enable testing
enable_testing()

# Add individual test cases for better granularity with CTest
# Buffer tests
add_test(NAME buf_init_valid COMMAND spank_qrmi_test)
set_tests_properties(buf_init_valid PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_init_valid.*passed")

add_test(NAME buf_init_small COMMAND spank_qrmi_test)
set_tests_properties(buf_init_small PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_init_small.*passed")

add_test(NAME buf_envvarname_simple COMMAND spank_qrmi_test)
set_tests_properties(buf_envvarname_simple PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_envvarname_simple.*passed")

add_test(NAME buf_envvarname_long COMMAND spank_qrmi_test)
set_tests_properties(buf_envvarname_long PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_envvarname_long.*passed")

add_test(NAME buf_envvarname_empty_resource COMMAND spank_qrmi_test)
set_tests_properties(buf_envvarname_empty_resource PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_envvarname_empty_resource.*passed")

add_test(NAME buf_envvarname_empty_envvar COMMAND spank_qrmi_test)
set_tests_properties(buf_envvarname_empty_envvar PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_envvarname_empty_envvar.*passed")

add_test(NAME buf_envvarname_expansion COMMAND spank_qrmi_test)
set_tests_properties(buf_envvarname_expansion PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_envvarname_expansion.*passed")

add_test(NAME buf_envvarname_multiple_calls COMMAND spank_qrmi_test)
set_tests_properties(buf_envvarname_multiple_calls PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_envvarname_multiple_calls.*passed")

add_test(NAME buf_free COMMAND spank_qrmi_test)
set_tests_properties(buf_free PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_qrmi_buf_free.*passed")

# String buffer tests
add_test(NAME strbuf_init COMMAND spank_qrmi_test)
set_tests_properties(strbuf_init PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_init.*passed")

add_test(NAME strbuf_append_single COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_single PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_single.*passed")

add_test(NAME strbuf_append_multiple COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_multiple PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_multiple.*passed")

add_test(NAME strbuf_append_empty COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_empty PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_empty.*passed")

add_test(NAME strbuf_append_empty_then_nonempty COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_empty_then_nonempty PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_empty_then_nonempty.*passed")

add_test(NAME strbuf_append_long_strings COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_long_strings PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_long_strings.*passed")

add_test(NAME strbuf_append_many_strings COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_many_strings PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_many_strings.*passed")

add_test(NAME strbuf_append_special_chars COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_special_chars PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_special_chars.*passed")

add_test(NAME strbuf_append_resource_types COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_resource_types PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_resource_types.*passed")

add_test(NAME strbuf_append_mixed_lengths COMMAND spank_qrmi_test)
set_tests_properties(strbuf_append_mixed_lengths PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_append_mixed_lengths.*passed")

add_test(NAME strbuf_free COMMAND spank_qrmi_test)
set_tests_properties(strbuf_free PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_free.*passed")

add_test(NAME strbuf_realistic_qpu_list COMMAND spank_qrmi_test)
set_tests_properties(strbuf_realistic_qpu_list PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_realistic_qpu_list.*passed")

add_test(NAME strbuf_buffer_integrity COMMAND spank_qrmi_test)
set_tests_properties(strbuf_buffer_integrity PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_strbuf_buffer_integrity.*passed")

# Utility function tests
add_test(NAME utils_starts_with_match COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_match PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_match.*passed")

add_test(NAME utils_starts_with_no_match COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_no_match PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_no_match.*passed")

add_test(NAME utils_starts_with_empty_prefix COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_empty_prefix PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_empty_prefix.*passed")

add_test(NAME utils_starts_with_empty_string COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_empty_string PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_empty_string.*passed")

add_test(NAME utils_starts_with_exact_match COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_exact_match PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_exact_match.*passed")

add_test(NAME utils_starts_with_prefix_longer COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_prefix_longer PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_prefix_longer.*passed")

add_test(NAME utils_starts_with_case_sensitive COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_case_sensitive PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_case_sensitive.*passed")

add_test(NAME utils_starts_with_special_chars COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_special_chars PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_special_chars.*passed")

add_test(NAME utils_starts_with_whitespace COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_whitespace PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_whitespace.*passed")

add_test(NAME utils_starts_with_numeric COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_numeric PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_numeric.*passed")

add_test(NAME utils_starts_with_single_char COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_single_char PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_single_char.*passed")

add_test(NAME utils_starts_with_env_patterns COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_env_patterns PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_env_patterns.*passed")

add_test(NAME utils_starts_with_plugin_args COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_plugin_args PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_plugin_args.*passed")

add_test(NAME utils_starts_with_resource_patterns COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_resource_patterns PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_resource_patterns.*passed")

add_test(NAME utils_starts_with_boundary COMMAND spank_qrmi_test)
set_tests_properties(utils_starts_with_boundary PROPERTIES 
    PASS_REGULAR_EXPRESSION "test_starts_with_boundary.*passed")

# Add test labels for grouping - allows running specific test groups
set_tests_properties(
    buf_init_valid
    buf_init_small
    buf_envvarname_simple
    buf_envvarname_long
    buf_envvarname_empty_resource
    buf_envvarname_empty_envvar
    buf_envvarname_expansion
    buf_envvarname_multiple_calls
    buf_free
    PROPERTIES LABELS "buffer"
)

set_tests_properties(
    strbuf_init
    strbuf_append_single
    strbuf_append_multiple
    strbuf_append_empty
    strbuf_append_empty_then_nonempty
    strbuf_append_long_strings
    strbuf_append_many_strings
    strbuf_append_special_chars
    strbuf_append_resource_types
    strbuf_append_mixed_lengths
    strbuf_free
    strbuf_realistic_qpu_list
    strbuf_buffer_integrity
    PROPERTIES LABELS "strbuf"
)

set_tests_properties(
    utils_starts_with_match
    utils_starts_with_no_match
    utils_starts_with_empty_prefix
    utils_starts_with_empty_string
    utils_starts_with_exact_match
    utils_starts_with_prefix_longer
    utils_starts_with_case_sensitive
    utils_starts_with_special_chars
    utils_starts_with_whitespace
    utils_starts_with_numeric
    utils_starts_with_single_char
    utils_starts_with_env_patterns
    utils_starts_with_plugin_args
    utils_starts_with_resource_patterns
    utils_starts_with_boundary
    PROPERTIES LABELS "utils"
)

# Install target
install(TARGETS spank_qrmi_test DESTINATION bin)
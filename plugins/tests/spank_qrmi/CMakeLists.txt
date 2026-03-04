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
add_test(NAME spank_qrmi_unit_tests COMMAND spank_qrmi_test)

# Install target
install(TARGETS spank_qrmi_test DESTINATION bin)
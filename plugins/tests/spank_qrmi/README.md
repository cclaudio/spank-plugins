# SPANK QRMI Plugin - CUnit Test Suite

This directory contains comprehensive unit tests for the SPANK QRMI plugin using the CUnit testing framework.

## Overview

The test suite validates the functionality of the SPANK QRMI plugin components, including:

- **Buffer Management (`buf.c`)**: Tests for dynamic buffer allocation, environment variable name generation, and memory management
- **String Buffer (`strbuf.c`)**: Tests for comma-separated string list building with dynamic capacity expansion
- **Utility Functions**: Tests for helper functions like string prefix matching

## Prerequisites

### Required Packages

- **CUnit**: C unit testing framework
- **CMake**: Build system (version 3.10 or higher)
- **GCC/Clang**: C compiler with C11 support

### Installing CUnit

#### Ubuntu/Debian
```bash
sudo apt-get install libcunit1 libcunit1-dev
```

#### RHEL/CentOS/Fedora
```bash
sudo dnf install CUnit CUnit-devel
# or
sudo yum install CUnit CUnit-devel
```

#### macOS
```bash
brew install cunit
```

## Building the Tests

### Standard Build

```bash
cd plugins/tests/spank_qrmi
mkdir build
cd build
cmake ..
make
```

### Debug Build

```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

### Release Build

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

## Running the Tests

### Run All Tests

```bash
./spank_qrmi_test
```

### Run with Verbose Output

```bash
./spank_qrmi_test --verbose
# or
./spank_qrmi_test -v
```

### Run in Silent Mode

```bash
./spank_qrmi_test --silent
# or
./spank_qrmi_test -s
```

### Using CTest

```bash
ctest
# or with verbose output
ctest -V
```

## Test Structure

```
plugins/tests/spank_qrmi/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
└── src/
    ├── test_main.c         # Main test runner
    ├── test_buf.c          # Tests for buf.c functions
    ├── test_strbuf.c       # Tests for strbuf.c functions
    └── test_utils.c        # Tests for utility functions
```

## Test Coverage

### Buffer Tests (`test_buf.c`)

- `test_qrmi_buf_init_valid`: Validates buffer initialization with standard size
- `test_qrmi_buf_init_small`: Tests buffer initialization with minimal size
- `test_qrmi_buf_envvarname_simple`: Tests environment variable name generation
- `test_qrmi_buf_envvarname_long`: Tests with long resource and variable names
- `test_qrmi_buf_envvarname_empty_resource`: Tests with empty resource name
- `test_qrmi_buf_envvarname_empty_envvar`: Tests with empty environment variable name
- `test_qrmi_buf_envvarname_expansion`: Tests dynamic capacity expansion
- `test_qrmi_buf_envvarname_multiple_calls`: Tests multiple sequential calls
- `test_qrmi_buf_free`: Validates proper memory cleanup

### String Buffer Tests (`test_strbuf.c`)

- `test_strbuf_init`: Validates string buffer initialization
- `test_strbuf_append_single`: Tests appending a single string
- `test_strbuf_append_multiple`: Tests building comma-separated lists
- `test_strbuf_append_empty`: Tests appending empty strings
- `test_strbuf_append_empty_then_nonempty`: Tests mixed empty/non-empty appends
- `test_strbuf_append_long_strings`: Tests with long string values
- `test_strbuf_append_many_strings`: Tests capacity expansion with many strings
- `test_strbuf_append_special_chars`: Tests strings with special characters
- `test_strbuf_append_resource_types`: Tests with QPU resource type names
- `test_strbuf_append_mixed_lengths`: Tests alternating short and long strings
- `test_strbuf_free`: Validates proper memory cleanup
- `test_strbuf_realistic_qpu_list`: Tests with realistic QPU resource names
- `test_strbuf_buffer_integrity`: Tests buffer integrity across operations

### Utility Function Tests (`test_utils.c`)

- `test_starts_with_match`: Tests string prefix matching
- `test_starts_with_no_match`: Tests non-matching prefixes
- `test_starts_with_empty_prefix`: Tests with empty prefix
- `test_starts_with_empty_string`: Tests with empty string
- `test_starts_with_exact_match`: Tests exact string matches
- `test_starts_with_prefix_longer`: Tests prefix longer than string
- `test_starts_with_case_sensitive`: Tests case sensitivity
- `test_starts_with_special_chars`: Tests with special characters
- `test_starts_with_whitespace`: Tests with whitespace characters
- `test_starts_with_numeric`: Tests with numeric strings
- `test_starts_with_single_char`: Tests single character matching
- `test_starts_with_env_patterns`: Tests environment variable patterns
- `test_starts_with_plugin_args`: Tests plugin argument patterns
- `test_starts_with_resource_patterns`: Tests resource name patterns
- `test_starts_with_boundary`: Tests boundary conditions

## Expected Output

When all tests pass, you should see output similar to:

```
========================================
  SPANK QRMI Plugin - CUnit Test Suite
========================================


     CUnit - A unit testing framework for C - Version 2.1-3
     http://cunit.sourceforge.net/


Suite: Buffer Tests (buf.c)
  Test: test_qrmi_buf_init_valid ...passed
  Test: test_qrmi_buf_init_small ...passed
  ...

Suite: String Buffer Tests (strbuf.c)
  Test: test_strbuf_init ...passed
  Test: test_strbuf_append_single ...passed
  ...

Suite: Utility Function Tests
  Test: test_starts_with_match ...passed
  Test: test_starts_with_no_match ...passed
  ...

========================================
  Test Summary
========================================
  Suites run:    3
  Tests run:     37
  Assertions:    XXX
  Successes:     XXX
  Failures:      0
========================================
```

## Continuous Integration

These tests can be integrated into CI/CD pipelines:

```bash
# Build and test
mkdir build && cd build
cmake ..
make
ctest --output-on-failure
```

## Troubleshooting

### CUnit Not Found

If CMake cannot find CUnit:

```bash
# Set CUnit path manually
cmake -DCUNIT_INCLUDE_DIR=/path/to/cunit/include \
      -DCUNIT_LIBRARY=/path/to/cunit/lib/libcunit.so ..
```

### Compilation Errors

Ensure you have:
- C11 compatible compiler
- CUnit development headers installed
- Correct include paths in CMakeLists.txt

### Test Failures

If tests fail:
1. Run with verbose output: `./spank_qrmi_test -v`
2. Check the specific test that failed
3. Review the assertion that failed
4. Verify the source code matches expected behavior

## Adding New Tests

To add new tests:

1. Create a new test file in `src/` (e.g., `test_newfeature.c`)
2. Implement test functions following the CUnit pattern
3. Create a `CU_TestInfo` array with your tests
4. Add init/cleanup functions if needed
5. Update `test_main.c` to register your new suite
6. Update `CMakeLists.txt` to include your new test file
7. Update this README with test descriptions

## Contributing

When contributing tests:
- Follow the existing naming conventions
- Add descriptive test names
- Include edge cases and boundary conditions
- Test both success and failure scenarios
- Update documentation

## License

This code is part of Qiskit.

(C) Copyright IBM 2025

Licensed under the GNU General Public License version 3.
See LICENSE file for details.
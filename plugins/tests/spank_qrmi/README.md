# SPANK QRMI Plugin - CUnit Test Suite

This directory contains comprehensive unit tests for the SPANK QRMI plugin using the CUnit testing framework with CTest integration.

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
```

#### macOS
```bash
brew install cunit
```

## Building the Tests

```bash
cd plugins/tests/spank_qrmi
mkdir build && cd build
cmake ..
make
```

## Running Tests with CTest

### Run All Tests
```bash
ctest
```

### Run with Verbose Output
```bash
ctest -V
```

### Run Specific Test by Name
```bash
ctest -R buf_init_valid
ctest -R strbuf_append
```

### Run Tests by Label (Group)
```bash
# Run only buffer tests
ctest -L buffer

# Run only string buffer tests
ctest -L strbuf

# Run only utility tests
ctest -L utils
```

### List All Available Tests
```bash
ctest -N
```

### Run Tests in Parallel
```bash
ctest -j4
```

## Running Tests Directly

You can also run the test executable directly:

```bash
./spank_qrmi_test              # Normal mode
./spank_qrmi_test --verbose    # Verbose output
./spank_qrmi_test --silent     # Silent mode
```

## Test Structure

```
plugins/tests/spank_qrmi/
├── CMakeLists.txt          # Build configuration with CTest integration
├── README.md               # This file
└── src/
    ├── test_main.c         # Main test runner
    ├── test_buf.c          # Tests for buf.c functions (9 tests)
    ├── test_strbuf.c       # Tests for strbuf.c functions (13 tests)
    └── test_utils.c        # Tests for utility functions (15 tests)
```

## CTest Integration

This test suite uses CTest for test management. Each individual test function is registered as a separate CTest test case, providing:

- **Granular test execution**: Run specific tests by name
- **Test grouping**: Tests are labeled by category (buffer, strbuf, utils)
- **Parallel execution**: Run multiple tests simultaneously
- **CI/CD integration**: Easy integration with continuous integration systems
- **Test filtering**: Run subsets of tests based on patterns or labels

### Test Labels

- `buffer`: All buffer management tests (9 tests)
- `strbuf`: All string buffer tests (13 tests)
- `utils`: All utility function tests (15 tests)

## Test Coverage

### Total: 37 Unit Tests

#### Buffer Tests (9 tests)
- Buffer initialization with various sizes
- Environment variable name generation
- Capacity expansion
- Memory management

#### String Buffer Tests (13 tests)
- String buffer initialization
- Single and multiple string appends
- Comma-separated list building
- Capacity expansion with many strings
- Buffer integrity

#### Utility Function Tests (15 tests)
- String prefix matching
- Edge cases and boundary conditions
- Environment variable patterns
- Plugin argument patterns

## Expected CTest Output

```
Test project /path/to/build
      Start  1: buf_init_valid
 1/37 Test  #1: buf_init_valid ...................   Passed    0.01 sec
      Start  2: buf_init_small
 2/37 Test  #2: buf_init_small ...................   Passed    0.01 sec
...
     Start 37: utils_starts_with_boundary
37/37 Test #37: utils_starts_with_boundary .......   Passed    0.01 sec

100% tests passed, 0 tests failed out of 37

Total Test time (real) =   0.15 sec
```

## Continuous Integration

Example CI/CD integration:

```bash
# Build and test
mkdir build && cd build
cmake ..
make
ctest --output-on-failure

# Or with specific options
ctest -V -j4 --output-on-failure
```

## Troubleshooting

### CUnit Not Found

If CMake cannot find CUnit:

```bash
cmake -DCUNIT_INCLUDE_DIR=/path/to/cunit/include \
      -DCUNIT_LIBRARY=/path/to/cunit/lib/libcunit.so ..
```

### Running Specific Test Groups

```bash
# Run only buffer tests
ctest -L buffer -V

# Run only failed tests
ctest --rerun-failed

# Run tests matching pattern
ctest -R "buf_.*" -V
```

## Contributing

When contributing tests:
- Follow the existing naming conventions
- Add descriptive test names
- Include edge cases and boundary conditions
- Test both success and failure scenarios
- Update CMakeLists.txt to register new tests with CTest
- Update documentation

## License

This code is part of Qiskit.

(C) Copyright IBM 2025

Licensed under the GNU General Public License version 3.

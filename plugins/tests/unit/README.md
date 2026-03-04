# Unit Tests for spank_qrmi Plugin

This directory contains comprehensive unit tests for the spank_qrmi SLURM plugin using the Unity test framework.

## Overview

The test suite covers:
- **buf.c/buf.h**: Buffer management utilities for environment variable name construction
- **strbuf.c/strbuf.h**: String buffer utilities for building comma-separated lists
- **Utility functions**: Helper functions like `_starts_with()` from spank_qrmi.c

## Test Framework

We use [Unity](https://github.com/ThrowTheSwitch/Unity) - a lightweight C unit testing framework that is:
- Simple and easy to use
- No external dependencies
- Compatible with C11 standard
- Integrates seamlessly with CMake

## Building and Running Tests

### Prerequisites

- CMake 3.10 or higher
- GCC or compatible C compiler
- Make

### Build Tests

```bash
cd plugins/tests/unit
mkdir build
cd build
cmake ..
make
```

### Run All Tests

```bash
# From build directory
make run_tests

# Or using ctest directly
ctest --output-on-failure
```

### Run Individual Tests

```bash
# From build directory
./test_buf
./test_strbuf
./test_utils
```

## Test Files

### test_buf.c
Tests for buffer management functions:
- `qrmi_buf_init()` - Buffer initialization
- `qrmi_buf_envvarname_for_res_create()` - Environment variable name construction
- `qrmi_buf_free()` - Buffer cleanup
- Capacity expansion and memory management
- Edge cases (empty strings, long strings, special characters)

**Test Coverage**: 13 test cases

### test_strbuf.c
Tests for string buffer functions:
- `strbuf_init()` - String buffer initialization
- `strbuf_append_str()` - Appending strings with comma separators
- `strbuf_free()` - String buffer cleanup
- Capacity expansion for large lists
- Building comma-separated resource lists

**Test Coverage**: 18 test cases

### test_utils.c
Tests for utility functions:
- `_starts_with()` - String prefix matching
- Plugin argument parsing patterns
- Environment variable patterns
- QRMI configuration patterns

**Test Coverage**: 26 test cases

## Test Output

Unity provides clear test output:

```
test_buf.c:25:test_qrmi_buf_init_success:PASS
test_buf.c:35:test_qrmi_buf_init_small_size:PASS
...
-----------------------
13 Tests 0 Failures 0 Ignored 
OK
```

## Adding New Tests

To add new tests:

1. Create a new test file (e.g., `test_newfeature.c`)
2. Include Unity header: `#include "unity.h"`
3. Implement `setUp()` and `tearDown()` functions
4. Write test functions with `test_` prefix
5. Add test executable to `CMakeLists.txt`
6. Register tests in `main()` using `RUN_TEST()`

Example:
```c
void test_my_new_feature(void) {
    // Arrange
    int expected = 42;
    
    // Act
    int result = my_function();
    
    // Assert
    TEST_ASSERT_EQUAL_INT(expected, result);
}
```

## Unity Assertions

Common assertions used in tests:

- `TEST_ASSERT_EQUAL_INT(expected, actual)`
- `TEST_ASSERT_EQUAL_STRING(expected, actual)`
- `TEST_ASSERT_EQUAL_size_t(expected, actual)`
- `TEST_ASSERT_TRUE(condition)`
- `TEST_ASSERT_FALSE(condition)`
- `TEST_ASSERT_NULL(pointer)`
- `TEST_ASSERT_NOT_NULL(pointer)`
- `TEST_ASSERT_GREATER_OR_EQUAL(threshold, actual)`

See [Unity documentation](https://github.com/ThrowTheSwitch/Unity/blob/master/docs/UnityAssertionsReference.md) for complete list.

## Continuous Integration

These tests can be integrated into CI/CD pipelines:

```bash
# Build and test in one command
mkdir build && cd build && cmake .. && make && ctest --output-on-failure
```

Exit code will be non-zero if any test fails.

## Test Coverage

Current test coverage focuses on:
- ✅ Buffer management (buf.c)
- ✅ String buffer operations (strbuf.c)
- ✅ Utility functions (_starts_with)
- ⚠️ SPANK plugin lifecycle (requires SLURM environment)
- ⚠️ QRMI integration (requires QRMI library)

Note: Full integration tests for SPANK plugin lifecycle and QRMI interactions require a SLURM environment and are covered separately in the integration test suite.

## Troubleshooting

### Build Errors

If you encounter build errors:

1. Ensure CMake version is 3.10+: `cmake --version`
2. Check compiler: `gcc --version`
3. Verify Unity files are present in `unity/` directory
4. Clean build: `rm -rf build && mkdir build`

### Test Failures

If tests fail:

1. Run with verbose output: `ctest --output-on-failure --verbose`
2. Run individual test: `./test_buf` to see detailed output
3. Check for memory leaks: `valgrind ./test_buf`

## Memory Leak Detection

Run tests with Valgrind to detect memory leaks:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./test_buf
valgrind --leak-check=full --show-leak-kinds=all ./test_strbuf
valgrind --leak-check=full --show-leak-kinds=all ./test_utils
```

All tests should show "no leaks are possible" for proper memory management.

## Contributing

When contributing new code to spank_qrmi:

1. Write unit tests for new functions
2. Ensure all tests pass: `make run_tests`
3. Maintain test coverage above 80%
4. Document test cases in comments
5. Follow existing test patterns and naming conventions

## License

This code is part of Qiskit.

(C) Copyright IBM 2025

Licensed under the Apache License, Version 2.0.
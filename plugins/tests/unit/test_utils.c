/*
 * This code is part of Qiskit.
 *
 * (C) Copyright IBM 2025
 *
 * This code is licensed under the Apache License, Version 2.0. You may
 * obtain a copy of this license in the LICENSE.txt file in the root directory
 * of this source tree or at http://www.apache.org/licenses/LICENSE-2.0.
 *
 * Any modifications or derivative works of this code must retain this
 * copyright notice, and modified files need to carry a notice indicating
 * that they have been altered from the originals.
 */

#include "unity.h"
#include <string.h>
#include <stdbool.h>

/* 
 * Utility function from spank_qrmi.c that we want to test
 * We'll include it here for testing purposes
 */
static bool _starts_with(const char *str, const char *prefix)
{
    return strncmp(prefix, str, strlen(prefix)) == 0;
}

void setUp(void) {
    /* This is run before EACH test */
}

void tearDown(void) {
    /* This is run after EACH test */
}

/* Test: String starts with prefix - exact match */
void test_starts_with_exact_match(void) {
    TEST_ASSERT_TRUE(_starts_with("hello", "hello"));
}

/* Test: String starts with prefix - prefix shorter */
void test_starts_with_prefix_shorter(void) {
    TEST_ASSERT_TRUE(_starts_with("hello world", "hello"));
}

/* Test: String starts with prefix - single character */
void test_starts_with_single_char(void) {
    TEST_ASSERT_TRUE(_starts_with("hello", "h"));
}

/* Test: String does not start with prefix */
void test_starts_with_no_match(void) {
    TEST_ASSERT_FALSE(_starts_with("hello", "world"));
}

/* Test: String starts with prefix - empty prefix */
void test_starts_with_empty_prefix(void) {
    TEST_ASSERT_TRUE(_starts_with("hello", ""));
}

/* Test: String starts with prefix - empty string */
void test_starts_with_empty_string(void) {
    TEST_ASSERT_TRUE(_starts_with("", ""));
}

/* Test: String starts with prefix - empty string with non-empty prefix */
void test_starts_with_empty_string_nonempty_prefix(void) {
    TEST_ASSERT_FALSE(_starts_with("", "hello"));
}

/* Test: String starts with prefix - case sensitive */
void test_starts_with_case_sensitive(void) {
    TEST_ASSERT_FALSE(_starts_with("Hello", "hello"));
    TEST_ASSERT_TRUE(_starts_with("Hello", "Hello"));
}

/* Test: String starts with prefix - special characters */
void test_starts_with_special_chars(void) {
    TEST_ASSERT_TRUE(_starts_with("--env:VAR=value", "--env:"));
    TEST_ASSERT_TRUE(_starts_with("--qpu=backend1", "--qpu"));
}

/* Test: String starts with prefix - environment variable pattern */
void test_starts_with_env_pattern(void) {
    TEST_ASSERT_TRUE(_starts_with("--env:QRMI_TOKEN=abc123", "--env:"));
    TEST_ASSERT_FALSE(_starts_with("QRMI_TOKEN=abc123", "--env:"));
}

/* Test: String starts with prefix - QRMI patterns */
void test_starts_with_qrmi_patterns(void) {
    TEST_ASSERT_TRUE(_starts_with("qpu1_QRMI_TOKEN", "qpu1_QRMI_"));
    TEST_ASSERT_TRUE(_starts_with("backend_QRMI_URL", "backend_QRMI_"));
    TEST_ASSERT_FALSE(_starts_with("QRMI_TOKEN", "qpu1_"));
}

/* Test: String starts with prefix - long strings */
void test_starts_with_long_strings(void) {
    const char *long_str = "very_long_quantum_processing_unit_identifier_with_many_characters";
    TEST_ASSERT_TRUE(_starts_with(long_str, "very_long_quantum"));
    TEST_ASSERT_FALSE(_starts_with(long_str, "quantum_processing"));
}

/* Test: String starts with prefix - prefix longer than string */
void test_starts_with_prefix_longer(void) {
    TEST_ASSERT_FALSE(_starts_with("hi", "hello"));
}

/* Test: String starts with prefix - whitespace */
void test_starts_with_whitespace(void) {
    TEST_ASSERT_TRUE(_starts_with(" hello", " "));
    TEST_ASSERT_FALSE(_starts_with("hello", " "));
    TEST_ASSERT_TRUE(_starts_with("\thello", "\t"));
}

/* Test: String starts with prefix - numbers */
void test_starts_with_numbers(void) {
    TEST_ASSERT_TRUE(_starts_with("123456", "123"));
    TEST_ASSERT_FALSE(_starts_with("123456", "456"));
}

/* Test: String starts with prefix - mixed alphanumeric */
void test_starts_with_mixed_alphanumeric(void) {
    TEST_ASSERT_TRUE(_starts_with("qpu1_backend", "qpu1"));
    TEST_ASSERT_TRUE(_starts_with("backend2_url", "backend2"));
}

/* Test: String starts with prefix - underscores and hyphens */
void test_starts_with_underscores_hyphens(void) {
    TEST_ASSERT_TRUE(_starts_with("qpu_1", "qpu_"));
    TEST_ASSERT_TRUE(_starts_with("qpu-1", "qpu-"));
    TEST_ASSERT_FALSE(_starts_with("qpu_1", "qpu-"));
}

/* Test: String starts with prefix - path-like strings */
void test_starts_with_paths(void) {
    TEST_ASSERT_TRUE(_starts_with("/path/to/file", "/path"));
    TEST_ASSERT_TRUE(_starts_with("./relative/path", "./"));
    TEST_ASSERT_FALSE(_starts_with("/path/to/file", "/file"));
}

/* Test: String starts with prefix - URL patterns */
void test_starts_with_urls(void) {
    TEST_ASSERT_TRUE(_starts_with("https://api.example.com", "https://"));
    TEST_ASSERT_TRUE(_starts_with("http://localhost:8080", "http://"));
    TEST_ASSERT_FALSE(_starts_with("ftp://server.com", "https://"));
}

/* Test: String starts with prefix - plugin argument patterns */
void test_starts_with_plugin_args(void) {
    TEST_ASSERT_TRUE(_starts_with("--env:RUST_LOG=debug", "--env:"));
    TEST_ASSERT_TRUE(_starts_with("--qpu=ibm_quantum,pasqal", "--qpu="));
    TEST_ASSERT_FALSE(_starts_with("qpu=backend", "--qpu="));
}

/* Test: String starts with prefix - resource type patterns */
void test_starts_with_resource_types(void) {
    TEST_ASSERT_TRUE(_starts_with("Sampler", "Sampler"));
    TEST_ASSERT_TRUE(_starts_with("Estimator", "Estimator"));
    TEST_ASSERT_TRUE(_starts_with("PulserBackend", "Pulser"));
    TEST_ASSERT_FALSE(_starts_with("Backend", "Sampler"));
}

/* Test: String starts with prefix - environment variable names */
void test_starts_with_env_var_names(void) {
    TEST_ASSERT_TRUE(_starts_with("SLURM_JOB_QPU_RESOURCES", "SLURM_JOB_"));
    TEST_ASSERT_TRUE(_starts_with("SLURM_JOB_QPU_TYPES", "SLURM_JOB_"));
    TEST_ASSERT_TRUE(_starts_with("QRMI_PLUGIN_ERROR", "QRMI_"));
    TEST_ASSERT_FALSE(_starts_with("JOB_ID", "SLURM_"));
}

/* Test: String starts with prefix - repeated characters */
void test_starts_with_repeated_chars(void) {
    TEST_ASSERT_TRUE(_starts_with("aaabbbccc", "aaa"));
    TEST_ASSERT_TRUE(_starts_with("aaabbbccc", "aaabbb"));
    TEST_ASSERT_FALSE(_starts_with("aaabbbccc", "bbb"));
}

/* Test: String starts with prefix - unicode-like patterns (ASCII only) */
void test_starts_with_special_ascii(void) {
    TEST_ASSERT_TRUE(_starts_with("test@example.com", "test@"));
    TEST_ASSERT_TRUE(_starts_with("user#123", "user#"));
    TEST_ASSERT_TRUE(_starts_with("value$var", "value$"));
}

/* Test: String starts with prefix - null terminator handling */
void test_starts_with_null_terminator(void) {
    char str1[] = "hello\0world";
    char str2[] = "hello";
    TEST_ASSERT_TRUE(_starts_with(str1, str2));
}

/* Test: String starts with prefix - realistic QRMI config patterns */
void test_starts_with_qrmi_config_patterns(void) {
    /* Test patterns from actual plugin usage */
    TEST_ASSERT_TRUE(_starts_with("ibm_quantum_QRMI_API_TOKEN", "ibm_quantum_QRMI_"));
    TEST_ASSERT_TRUE(_starts_with("pasqal_qpu_QRMI_JOB_ACQUISITION_TOKEN", "pasqal_qpu_QRMI_"));
    TEST_ASSERT_TRUE(_starts_with("simulator_QRMI_JOB_TIMEOUT_SECONDS", "simulator_QRMI_"));
}

int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_starts_with_exact_match);
    RUN_TEST(test_starts_with_prefix_shorter);
    RUN_TEST(test_starts_with_single_char);
    RUN_TEST(test_starts_with_no_match);
    RUN_TEST(test_starts_with_empty_prefix);
    RUN_TEST(test_starts_with_empty_string);
    RUN_TEST(test_starts_with_empty_string_nonempty_prefix);
    RUN_TEST(test_starts_with_case_sensitive);
    RUN_TEST(test_starts_with_special_chars);
    RUN_TEST(test_starts_with_env_pattern);
    RUN_TEST(test_starts_with_qrmi_patterns);
    RUN_TEST(test_starts_with_long_strings);
    RUN_TEST(test_starts_with_prefix_longer);
    RUN_TEST(test_starts_with_whitespace);
    RUN_TEST(test_starts_with_numbers);
    RUN_TEST(test_starts_with_mixed_alphanumeric);
    RUN_TEST(test_starts_with_underscores_hyphens);
    RUN_TEST(test_starts_with_paths);
    RUN_TEST(test_starts_with_urls);
    RUN_TEST(test_starts_with_plugin_args);
    RUN_TEST(test_starts_with_resource_types);
    RUN_TEST(test_starts_with_env_var_names);
    RUN_TEST(test_starts_with_repeated_chars);
    RUN_TEST(test_starts_with_special_ascii);
    RUN_TEST(test_starts_with_null_terminator);
    RUN_TEST(test_starts_with_qrmi_config_patterns);
    
    return UNITY_END();
}

// Made with Bob

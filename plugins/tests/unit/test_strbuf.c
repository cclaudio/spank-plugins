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
#include "strbuf.h"
#include <string.h>

void setUp(void) {
    /* This is run before EACH test */
}

void tearDown(void) {
    /* This is run after EACH test */
}

/* Test: Initialize string buffer */
void test_strbuf_init_success(void) {
    string_buffer_t sb;
    int result = strbuf_init(&sb);
    
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_NOT_NULL(sb.buffer);
    TEST_ASSERT_EQUAL_size_t(4096, sb.capacity);
    TEST_ASSERT_EQUAL_size_t(0, sb.length);
    TEST_ASSERT_EQUAL_CHAR('\0', sb.buffer[0]);
    
    strbuf_free(&sb);
}

/* Test: Append single string to empty buffer */
void test_strbuf_append_str_single(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu1");
    
    TEST_ASSERT_EQUAL_STRING("qpu1", sb.buffer);
    TEST_ASSERT_EQUAL_size_t(4, sb.length);
    
    strbuf_free(&sb);
}

/* Test: Append multiple strings with comma separator */
void test_strbuf_append_str_multiple(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu1");
    strbuf_append_str(&sb, "qpu2");
    strbuf_append_str(&sb, "qpu3");
    
    TEST_ASSERT_EQUAL_STRING("qpu1,qpu2,qpu3", sb.buffer);
    TEST_ASSERT_EQUAL_size_t(14, sb.length);
    
    strbuf_free(&sb);
}

/* Test: Append empty string */
void test_strbuf_append_str_empty(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "");
    
    TEST_ASSERT_EQUAL_STRING("", sb.buffer);
    TEST_ASSERT_EQUAL_size_t(0, sb.length);
    
    strbuf_free(&sb);
}

/* Test: Append empty string after non-empty */
void test_strbuf_append_str_empty_after_nonempty(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu1");
    strbuf_append_str(&sb, "");
    
    TEST_ASSERT_EQUAL_STRING("qpu1,", sb.buffer);
    TEST_ASSERT_EQUAL_size_t(5, sb.length);
    
    strbuf_free(&sb);
}

/* Test: Append long strings */
void test_strbuf_append_str_long_strings(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "very_long_quantum_processing_unit_identifier_1");
    strbuf_append_str(&sb, "very_long_quantum_processing_unit_identifier_2");
    strbuf_append_str(&sb, "very_long_quantum_processing_unit_identifier_3");
    
    TEST_ASSERT_EQUAL_STRING(
        "very_long_quantum_processing_unit_identifier_1,"
        "very_long_quantum_processing_unit_identifier_2,"
        "very_long_quantum_processing_unit_identifier_3",
        sb.buffer
    );
    
    strbuf_free(&sb);
}

/* Test: Append many strings to trigger capacity expansion */
void test_strbuf_append_str_capacity_expansion(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    /* Append enough strings to exceed initial capacity */
    for (int i = 0; i < 500; i++) {
        strbuf_append_str(&sb, "quantum_backend");
    }
    
    /* Verify buffer expanded and contains correct number of items */
    size_t expected_length = 500 * strlen("quantum_backend") + 499; /* 499 commas */
    TEST_ASSERT_EQUAL_size_t(expected_length, sb.length);
    TEST_ASSERT_GREATER_OR_EQUAL(expected_length + 1, sb.capacity);
    
    /* Verify first and last items */
    TEST_ASSERT_TRUE(strncmp(sb.buffer, "quantum_backend,", 16) == 0);
    TEST_ASSERT_TRUE(strstr(sb.buffer, ",quantum_backend") != NULL);
    
    strbuf_free(&sb);
}

/* Test: Append strings with special characters */
void test_strbuf_append_str_special_chars(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu-1");
    strbuf_append_str(&sb, "qpu_2");
    strbuf_append_str(&sb, "qpu.3");
    strbuf_append_str(&sb, "qpu:4");
    
    TEST_ASSERT_EQUAL_STRING("qpu-1,qpu_2,qpu.3,qpu:4", sb.buffer);
    
    strbuf_free(&sb);
}

/* Test: Append resource types (common use case) */
void test_strbuf_append_str_resource_types(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "Sampler");
    strbuf_append_str(&sb, "Estimator");
    strbuf_append_str(&sb, "PulserBackend");
    
    TEST_ASSERT_EQUAL_STRING("Sampler,Estimator,PulserBackend", sb.buffer);
    TEST_ASSERT_EQUAL_size_t(31, sb.length);
    
    strbuf_free(&sb);
}

/* Test: Free string buffer properly */
void test_strbuf_free(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu1");
    strbuf_append_str(&sb, "qpu2");
    
    strbuf_free(&sb);
    
    TEST_ASSERT_NULL(sb.buffer);
    TEST_ASSERT_EQUAL_size_t(0, sb.capacity);
    TEST_ASSERT_EQUAL_size_t(0, sb.length);
}

/* Test: Multiple init and free cycles */
void test_strbuf_multiple_init_free_cycles(void) {
    string_buffer_t sb;
    
    for (int i = 0; i < 5; i++) {
        int result = strbuf_init(&sb);
        TEST_ASSERT_EQUAL_INT(0, result);
        TEST_ASSERT_NOT_NULL(sb.buffer);
        
        strbuf_append_str(&sb, "test");
        TEST_ASSERT_EQUAL_STRING("test", sb.buffer);
        
        strbuf_free(&sb);
        TEST_ASSERT_NULL(sb.buffer);
    }
}

/* Test: Append single character strings */
void test_strbuf_append_str_single_chars(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "a");
    strbuf_append_str(&sb, "b");
    strbuf_append_str(&sb, "c");
    
    TEST_ASSERT_EQUAL_STRING("a,b,c", sb.buffer);
    TEST_ASSERT_EQUAL_size_t(5, sb.length);
    
    strbuf_free(&sb);
}

/* Test: Verify null termination after each append */
void test_strbuf_append_str_null_termination(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "first");
    TEST_ASSERT_EQUAL_CHAR('\0', sb.buffer[sb.length]);
    
    strbuf_append_str(&sb, "second");
    TEST_ASSERT_EQUAL_CHAR('\0', sb.buffer[sb.length]);
    
    strbuf_append_str(&sb, "third");
    TEST_ASSERT_EQUAL_CHAR('\0', sb.buffer[sb.length]);
    
    strbuf_free(&sb);
}

/* Test: Build comma-separated list of QPU resources (realistic scenario) */
void test_strbuf_qpu_resources_list(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    /* Simulate building SLURM_JOB_QPU_RESOURCES environment variable */
    strbuf_append_str(&sb, "ibm_quantum_backend");
    strbuf_append_str(&sb, "pasqal_qpu_1");
    strbuf_append_str(&sb, "simulator_local");
    
    TEST_ASSERT_EQUAL_STRING("ibm_quantum_backend,pasqal_qpu_1,simulator_local", sb.buffer);
    
    strbuf_free(&sb);
}

/* Test: Build comma-separated list of QPU types (realistic scenario) */
void test_strbuf_qpu_types_list(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    /* Simulate building SLURM_JOB_QPU_TYPES environment variable */
    strbuf_append_str(&sb, "Sampler");
    strbuf_append_str(&sb, "Estimator");
    strbuf_append_str(&sb, "PulserBackend");
    strbuf_append_str(&sb, "Sampler");
    
    TEST_ASSERT_EQUAL_STRING("Sampler,Estimator,PulserBackend,Sampler", sb.buffer);
    
    strbuf_free(&sb);
}

/* Test: Append very long string that exceeds initial capacity */
void test_strbuf_append_str_very_long_single_string(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    /* Create a string longer than initial capacity */
    char long_string[5000];
    memset(long_string, 'x', 4999);
    long_string[4999] = '\0';
    
    strbuf_append_str(&sb, long_string);
    
    TEST_ASSERT_EQUAL_size_t(4999, sb.length);
    TEST_ASSERT_GREATER_OR_EQUAL(5000, sb.capacity);
    TEST_ASSERT_EQUAL_STRING(long_string, sb.buffer);
    
    strbuf_free(&sb);
}

/* Test: Stress test with many small appends */
void test_strbuf_stress_many_small_appends(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    for (int i = 0; i < 1000; i++) {
        strbuf_append_str(&sb, "x");
    }
    
    /* Should have 1000 'x' characters and 999 commas */
    TEST_ASSERT_EQUAL_size_t(1999, sb.length);
    
    strbuf_free(&sb);
}

/* Test: Empty buffer remains empty after free */
void test_strbuf_empty_buffer_free(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    /* Don't append anything */
    TEST_ASSERT_EQUAL_size_t(0, sb.length);
    TEST_ASSERT_EQUAL_STRING("", sb.buffer);
    
    strbuf_free(&sb);
    TEST_ASSERT_NULL(sb.buffer);
}

int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_strbuf_init_success);
    RUN_TEST(test_strbuf_append_str_single);
    RUN_TEST(test_strbuf_append_str_multiple);
    RUN_TEST(test_strbuf_append_str_empty);
    RUN_TEST(test_strbuf_append_str_empty_after_nonempty);
    RUN_TEST(test_strbuf_append_str_long_strings);
    RUN_TEST(test_strbuf_append_str_capacity_expansion);
    RUN_TEST(test_strbuf_append_str_special_chars);
    RUN_TEST(test_strbuf_append_str_resource_types);
    RUN_TEST(test_strbuf_free);
    RUN_TEST(test_strbuf_multiple_init_free_cycles);
    RUN_TEST(test_strbuf_append_str_single_chars);
    RUN_TEST(test_strbuf_append_str_null_termination);
    RUN_TEST(test_strbuf_qpu_resources_list);
    RUN_TEST(test_strbuf_qpu_types_list);
    RUN_TEST(test_strbuf_append_str_very_long_single_string);
    RUN_TEST(test_strbuf_stress_many_small_appends);
    RUN_TEST(test_strbuf_empty_buffer_free);
    
    return UNITY_END();
}

// Made with Bob

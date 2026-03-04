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
#include "buf.h"
#include <string.h>

void setUp(void) {
    /* This is run before EACH test */
}

void tearDown(void) {
    /* This is run after EACH test */
}

/* Test: Initialize buffer with valid size */
void test_qrmi_buf_init_success(void) {
    buffer buf;
    int result = qrmi_buf_init(&buf, 1024);
    
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_NOT_NULL(buf.buffer);
    TEST_ASSERT_EQUAL_size_t(1024, buf.capacity);
    TEST_ASSERT_EQUAL_CHAR('\0', buf.buffer[0]);
    
    qrmi_buf_free(&buf);
}

/* Test: Initialize buffer with small size */
void test_qrmi_buf_init_small_size(void) {
    buffer buf;
    int result = qrmi_buf_init(&buf, 10);
    
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_NOT_NULL(buf.buffer);
    TEST_ASSERT_EQUAL_size_t(10, buf.capacity);
    
    qrmi_buf_free(&buf);
}

/* Test: Initialize buffer with large size */
void test_qrmi_buf_init_large_size(void) {
    buffer buf;
    int result = qrmi_buf_init(&buf, 65536);
    
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_NOT_NULL(buf.buffer);
    TEST_ASSERT_EQUAL_size_t(65536, buf.capacity);
    
    qrmi_buf_free(&buf);
}

/* Test: Create environment variable name for resource */
void test_qrmi_buf_envvarname_for_res_create_basic(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char* result = qrmi_buf_envvarname_for_res_create(&buf, "qpu1", "QRMI_TOKEN");
    
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_STRING("qpu1_QRMI_TOKEN", result);
    TEST_ASSERT_EQUAL_STRING("qpu1_QRMI_TOKEN", buf.buffer);
    
    qrmi_buf_free(&buf);
}

/* Test: Create environment variable name with long resource ID */
void test_qrmi_buf_envvarname_for_res_create_long_resource_id(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char* result = qrmi_buf_envvarname_for_res_create(
        &buf, 
        "very_long_quantum_processing_unit_identifier_123", 
        "QRMI_ACQUISITION_TOKEN"
    );
    
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_STRING(
        "very_long_quantum_processing_unit_identifier_123_QRMI_ACQUISITION_TOKEN", 
        result
    );
    
    qrmi_buf_free(&buf);
}

/* Test: Create environment variable name with special characters */
void test_qrmi_buf_envvarname_for_res_create_special_chars(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char* result = qrmi_buf_envvarname_for_res_create(&buf, "qpu-1", "QRMI_URL");
    
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_STRING("qpu-1_QRMI_URL", result);
    
    qrmi_buf_free(&buf);
}

/* Test: Create environment variable name multiple times (reuse buffer) */
void test_qrmi_buf_envvarname_for_res_create_reuse(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char* result1 = qrmi_buf_envvarname_for_res_create(&buf, "qpu1", "QRMI_TOKEN");
    TEST_ASSERT_EQUAL_STRING("qpu1_QRMI_TOKEN", result1);
    
    char* result2 = qrmi_buf_envvarname_for_res_create(&buf, "qpu2", "QRMI_URL");
    TEST_ASSERT_EQUAL_STRING("qpu2_QRMI_URL", result2);
    
    char* result3 = qrmi_buf_envvarname_for_res_create(&buf, "backend", "QRMI_API_KEY");
    TEST_ASSERT_EQUAL_STRING("backend_QRMI_API_KEY", result3);
    
    qrmi_buf_free(&buf);
}

/* Test: Create environment variable name with empty strings */
void test_qrmi_buf_envvarname_for_res_create_empty_resource(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char* result = qrmi_buf_envvarname_for_res_create(&buf, "", "QRMI_TOKEN");
    
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_STRING("_QRMI_TOKEN", result);
    
    qrmi_buf_free(&buf);
}

/* Test: Create environment variable name with empty envvar name */
void test_qrmi_buf_envvarname_for_res_create_empty_envvar(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char* result = qrmi_buf_envvarname_for_res_create(&buf, "qpu1", "");
    
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_STRING("qpu1_", result);
    
    qrmi_buf_free(&buf);
}

/* Test: Buffer capacity expansion when needed */
void test_qrmi_buf_envvarname_for_res_create_capacity_expansion(void) {
    buffer buf;
    qrmi_buf_init(&buf, 10); /* Small initial capacity */
    
    /* This should trigger capacity expansion */
    char* result = qrmi_buf_envvarname_for_res_create(
        &buf, 
        "very_long_resource_name", 
        "VERY_LONG_ENVIRONMENT_VARIABLE_NAME"
    );
    
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_STRING(
        "very_long_resource_name_VERY_LONG_ENVIRONMENT_VARIABLE_NAME", 
        result
    );
    TEST_ASSERT_GREATER_OR_EQUAL(strlen(result) + 1, buf.capacity);
    
    qrmi_buf_free(&buf);
}

/* Test: Free buffer properly */
void test_qrmi_buf_free(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    qrmi_buf_envvarname_for_res_create(&buf, "qpu1", "QRMI_TOKEN");
    
    qrmi_buf_free(&buf);
    
    TEST_ASSERT_NULL(buf.buffer);
    TEST_ASSERT_EQUAL_size_t(0, buf.capacity);
}

/* Test: Multiple init and free cycles */
void test_qrmi_buf_multiple_init_free_cycles(void) {
    buffer buf;
    
    for (int i = 0; i < 5; i++) {
        int result = qrmi_buf_init(&buf, 512);
        TEST_ASSERT_EQUAL_INT(0, result);
        TEST_ASSERT_NOT_NULL(buf.buffer);
        
        qrmi_buf_envvarname_for_res_create(&buf, "qpu", "TOKEN");
        
        qrmi_buf_free(&buf);
        TEST_ASSERT_NULL(buf.buffer);
    }
}

/* Test: Common QRMI environment variable patterns */
void test_qrmi_buf_common_patterns(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    /* Test common QRMI patterns */
    char* patterns[][3] = {
        {"ibm_quantum", "QRMI_API_TOKEN", "ibm_quantum_QRMI_API_TOKEN"},
        {"pasqal_qpu", "QRMI_JOB_ACQUISITION_TOKEN", "pasqal_qpu_QRMI_JOB_ACQUISITION_TOKEN"},
        {"simulator", "QRMI_JOB_TIMEOUT_SECONDS", "simulator_QRMI_JOB_TIMEOUT_SECONDS"},
        {"backend1", "QRMI_URL", "backend1_QRMI_URL"},
    };
    
    for (int i = 0; i < 4; i++) {
        char* result = qrmi_buf_envvarname_for_res_create(&buf, patterns[i][0], patterns[i][1]);
        TEST_ASSERT_EQUAL_STRING(patterns[i][2], result);
    }
    
    qrmi_buf_free(&buf);
}

int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_qrmi_buf_init_success);
    RUN_TEST(test_qrmi_buf_init_small_size);
    RUN_TEST(test_qrmi_buf_init_large_size);
    RUN_TEST(test_qrmi_buf_envvarname_for_res_create_basic);
    RUN_TEST(test_qrmi_buf_envvarname_for_res_create_long_resource_id);
    RUN_TEST(test_qrmi_buf_envvarname_for_res_create_special_chars);
    RUN_TEST(test_qrmi_buf_envvarname_for_res_create_reuse);
    RUN_TEST(test_qrmi_buf_envvarname_for_res_create_empty_resource);
    RUN_TEST(test_qrmi_buf_envvarname_for_res_create_empty_envvar);
    RUN_TEST(test_qrmi_buf_envvarname_for_res_create_capacity_expansion);
    RUN_TEST(test_qrmi_buf_free);
    RUN_TEST(test_qrmi_buf_multiple_init_free_cycles);
    RUN_TEST(test_qrmi_buf_common_patterns);
    
    return UNITY_END();
}

// Made with Bob

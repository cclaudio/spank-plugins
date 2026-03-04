/*
 * This code is part of Qiskit.
 *
 * (C) Copyright IBM 2025
 *
 * This program and the accompanying materials are made available under the
 * terms of the GNU General Public License version 3, as published by the
 * Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/gpl-3.0.txt>
 */

#include <CUnit/CUnit.h>
#include <string.h>
#include "buf.h"

/* Test suite initialization */
int init_buf_suite(void) {
    return 0;
}

/* Test suite cleanup */
int clean_buf_suite(void) {
    return 0;
}

/* Test qrmi_buf_init with valid size */
void test_qrmi_buf_init_valid(void) {
    buffer buf;
    int result = qrmi_buf_init(&buf, 1024);
    
    CU_ASSERT_EQUAL(result, 0);
    CU_ASSERT_PTR_NOT_NULL(buf.buffer);
    CU_ASSERT_EQUAL(buf.capacity, 1024);
    CU_ASSERT_EQUAL(buf.buffer[0], '\0');
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_init with small size */
void test_qrmi_buf_init_small(void) {
    buffer buf;
    int result = qrmi_buf_init(&buf, 10);
    
    CU_ASSERT_EQUAL(result, 0);
    CU_ASSERT_PTR_NOT_NULL(buf.buffer);
    CU_ASSERT_EQUAL(buf.capacity, 10);
    CU_ASSERT_EQUAL(buf.buffer[0], '\0');
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_envvarname_for_res_create with simple names */
void test_qrmi_buf_envvarname_simple(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char *result = qrmi_buf_envvarname_for_res_create(&buf, "qpu1", "QRMI_TOKEN");
    
    CU_ASSERT_PTR_NOT_NULL(result);
    CU_ASSERT_STRING_EQUAL(result, "qpu1_QRMI_TOKEN");
    CU_ASSERT_STRING_EQUAL(buf.buffer, "qpu1_QRMI_TOKEN");
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_envvarname_for_res_create with long names */
void test_qrmi_buf_envvarname_long(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char *result = qrmi_buf_envvarname_for_res_create(
        &buf, 
        "very_long_quantum_processor_unit_name", 
        "QRMI_JOB_ACQUISITION_TOKEN"
    );
    
    CU_ASSERT_PTR_NOT_NULL(result);
    CU_ASSERT_STRING_EQUAL(result, "very_long_quantum_processor_unit_name_QRMI_JOB_ACQUISITION_TOKEN");
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_envvarname_for_res_create with empty resource name */
void test_qrmi_buf_envvarname_empty_resource(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char *result = qrmi_buf_envvarname_for_res_create(&buf, "", "QRMI_TOKEN");
    
    CU_ASSERT_PTR_NOT_NULL(result);
    CU_ASSERT_STRING_EQUAL(result, "_QRMI_TOKEN");
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_envvarname_for_res_create with empty envvar name */
void test_qrmi_buf_envvarname_empty_envvar(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char *result = qrmi_buf_envvarname_for_res_create(&buf, "qpu1", "");
    
    CU_ASSERT_PTR_NOT_NULL(result);
    CU_ASSERT_STRING_EQUAL(result, "qpu1_");
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_envvarname_for_res_create with capacity expansion */
void test_qrmi_buf_envvarname_expansion(void) {
    buffer buf;
    qrmi_buf_init(&buf, 10); // Small initial capacity
    
    char *result = qrmi_buf_envvarname_for_res_create(
        &buf, 
        "long_resource_name", 
        "QRMI_VERY_LONG_ENVIRONMENT_VARIABLE_NAME"
    );
    
    CU_ASSERT_PTR_NOT_NULL(result);
    CU_ASSERT_STRING_EQUAL(result, "long_resource_name_QRMI_VERY_LONG_ENVIRONMENT_VARIABLE_NAME");
    CU_ASSERT(buf.capacity >= strlen(result) + 1);
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_envvarname_for_res_create multiple calls */
void test_qrmi_buf_envvarname_multiple_calls(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    char *result1 = qrmi_buf_envvarname_for_res_create(&buf, "qpu1", "QRMI_TOKEN");
    CU_ASSERT_STRING_EQUAL(result1, "qpu1_QRMI_TOKEN");
    
    char *result2 = qrmi_buf_envvarname_for_res_create(&buf, "qpu2", "QRMI_TIMEOUT");
    CU_ASSERT_STRING_EQUAL(result2, "qpu2_QRMI_TIMEOUT");
    
    char *result3 = qrmi_buf_envvarname_for_res_create(&buf, "backend", "QRMI_URL");
    CU_ASSERT_STRING_EQUAL(result3, "backend_QRMI_URL");
    
    qrmi_buf_free(&buf);
}

/* Test qrmi_buf_free */
void test_qrmi_buf_free(void) {
    buffer buf;
    qrmi_buf_init(&buf, 1024);
    
    CU_ASSERT_PTR_NOT_NULL(buf.buffer);
    CU_ASSERT(buf.capacity > 0);
    
    qrmi_buf_free(&buf);
    
    CU_ASSERT_PTR_NULL(buf.buffer);
    CU_ASSERT_EQUAL(buf.capacity, 0);
}

/* Register all buf tests */
CU_TestInfo buf_tests[] = {
    {"test_qrmi_buf_init_valid", test_qrmi_buf_init_valid},
    {"test_qrmi_buf_init_small", test_qrmi_buf_init_small},
    {"test_qrmi_buf_envvarname_simple", test_qrmi_buf_envvarname_simple},
    {"test_qrmi_buf_envvarname_long", test_qrmi_buf_envvarname_long},
    {"test_qrmi_buf_envvarname_empty_resource", test_qrmi_buf_envvarname_empty_resource},
    {"test_qrmi_buf_envvarname_empty_envvar", test_qrmi_buf_envvarname_empty_envvar},
    {"test_qrmi_buf_envvarname_expansion", test_qrmi_buf_envvarname_expansion},
    {"test_qrmi_buf_envvarname_multiple_calls", test_qrmi_buf_envvarname_multiple_calls},
    {"test_qrmi_buf_free", test_qrmi_buf_free},
    CU_TEST_INFO_NULL,
};

// Made with Bob

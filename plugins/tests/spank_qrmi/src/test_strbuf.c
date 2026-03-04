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
#include "strbuf.h"

/* Test suite initialization */
int init_strbuf_suite(void) {
    return 0;
}

/* Test suite cleanup */
int clean_strbuf_suite(void) {
    return 0;
}

/* Test strbuf_init */
void test_strbuf_init(void) {
    string_buffer_t sb;
    int result = strbuf_init(&sb);
    
    CU_ASSERT_EQUAL(result, 0);
    CU_ASSERT_PTR_NOT_NULL(sb.buffer);
    CU_ASSERT(sb.capacity > 0);
    CU_ASSERT_EQUAL(sb.length, 0);
    CU_ASSERT_EQUAL(sb.buffer[0], '\0');
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with single string */
void test_strbuf_append_single(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu1");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, "qpu1");
    CU_ASSERT_EQUAL(sb.length, 4);
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with multiple strings */
void test_strbuf_append_multiple(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu1");
    strbuf_append_str(&sb, "qpu2");
    strbuf_append_str(&sb, "qpu3");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, "qpu1,qpu2,qpu3");
    CU_ASSERT_EQUAL(sb.length, 14);
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with empty string */
void test_strbuf_append_empty(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, "");
    CU_ASSERT_EQUAL(sb.length, 0);
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with empty then non-empty */
void test_strbuf_append_empty_then_nonempty(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "");
    strbuf_append_str(&sb, "qpu1");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, ",qpu1");
    CU_ASSERT_EQUAL(sb.length, 5);
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with long strings */
void test_strbuf_append_long_strings(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "very_long_quantum_processor_unit_name_1");
    strbuf_append_str(&sb, "very_long_quantum_processor_unit_name_2");
    strbuf_append_str(&sb, "very_long_quantum_processor_unit_name_3");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, 
        "very_long_quantum_processor_unit_name_1,"
        "very_long_quantum_processor_unit_name_2,"
        "very_long_quantum_processor_unit_name_3");
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with many strings to test capacity expansion */
void test_strbuf_append_many_strings(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    for (int i = 0; i < 100; i++) {
        strbuf_append_str(&sb, "qpu");
    }
    
    /* Should have 100 "qpu" strings separated by 99 commas */
    CU_ASSERT_EQUAL(sb.length, 100 * 3 + 99);
    CU_ASSERT(sb.capacity >= sb.length + 1);
    
    /* Check first few entries */
    CU_ASSERT(strncmp(sb.buffer, "qpu,qpu,qpu,qpu", 15) == 0);
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with special characters */
void test_strbuf_append_special_chars(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "qpu-1");
    strbuf_append_str(&sb, "qpu_2");
    strbuf_append_str(&sb, "qpu.3");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, "qpu-1,qpu_2,qpu.3");
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str with resource types */
void test_strbuf_append_resource_types(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "Sampler");
    strbuf_append_str(&sb, "Estimator");
    strbuf_append_str(&sb, "PulserBackend");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, "Sampler,Estimator,PulserBackend");
    
    strbuf_free(&sb);
}

/* Test strbuf_append_str alternating short and long strings */
void test_strbuf_append_mixed_lengths(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "a");
    strbuf_append_str(&sb, "very_long_string_here");
    strbuf_append_str(&sb, "b");
    strbuf_append_str(&sb, "another_very_long_string");
    strbuf_append_str(&sb, "c");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, "a,very_long_string_here,b,another_very_long_string,c");
    
    strbuf_free(&sb);
}

/* Test strbuf_free */
void test_strbuf_free(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "test");
    
    CU_ASSERT_PTR_NOT_NULL(sb.buffer);
    CU_ASSERT(sb.capacity > 0);
    CU_ASSERT(sb.length > 0);
    
    strbuf_free(&sb);
    
    CU_ASSERT_PTR_NULL(sb.buffer);
    CU_ASSERT_EQUAL(sb.capacity, 0);
    CU_ASSERT_EQUAL(sb.length, 0);
}

/* Test strbuf with realistic QPU resource list */
void test_strbuf_realistic_qpu_list(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "ibm_kyoto");
    strbuf_append_str(&sb, "ibm_osaka");
    strbuf_append_str(&sb, "ibm_sherbrooke");
    
    CU_ASSERT_STRING_EQUAL(sb.buffer, "ibm_kyoto,ibm_osaka,ibm_sherbrooke");
    CU_ASSERT_EQUAL(sb.length, strlen("ibm_kyoto,ibm_osaka,ibm_sherbrooke"));
    
    strbuf_free(&sb);
}

/* Test strbuf buffer integrity after multiple operations */
void test_strbuf_buffer_integrity(void) {
    string_buffer_t sb;
    strbuf_init(&sb);
    
    strbuf_append_str(&sb, "first");
    size_t len1 = sb.length;
    char *ptr1 = sb.buffer;
    
    strbuf_append_str(&sb, "second");
    size_t len2 = sb.length;
    
    strbuf_append_str(&sb, "third");
    size_t len3 = sb.length;
    
    /* Length should increase monotonically */
    CU_ASSERT(len2 > len1);
    CU_ASSERT(len3 > len2);
    
    /* Final string should be correct */
    CU_ASSERT_STRING_EQUAL(sb.buffer, "first,second,third");
    
    /* Buffer pointer may change due to realloc, but content should be preserved */
    CU_ASSERT(sb.capacity >= len3 + 1);
    
    strbuf_free(&sb);
}

/* Register all strbuf tests */
CU_TestInfo strbuf_tests[] = {
    {"test_strbuf_init", test_strbuf_init},
    {"test_strbuf_append_single", test_strbuf_append_single},
    {"test_strbuf_append_multiple", test_strbuf_append_multiple},
    {"test_strbuf_append_empty", test_strbuf_append_empty},
    {"test_strbuf_append_empty_then_nonempty", test_strbuf_append_empty_then_nonempty},
    {"test_strbuf_append_long_strings", test_strbuf_append_long_strings},
    {"test_strbuf_append_many_strings", test_strbuf_append_many_strings},
    {"test_strbuf_append_special_chars", test_strbuf_append_special_chars},
    {"test_strbuf_append_resource_types", test_strbuf_append_resource_types},
    {"test_strbuf_append_mixed_lengths", test_strbuf_append_mixed_lengths},
    {"test_strbuf_free", test_strbuf_free},
    {"test_strbuf_realistic_qpu_list", test_strbuf_realistic_qpu_list},
    {"test_strbuf_buffer_integrity", test_strbuf_buffer_integrity},
    CU_TEST_INFO_NULL,
};

// Made with Bob

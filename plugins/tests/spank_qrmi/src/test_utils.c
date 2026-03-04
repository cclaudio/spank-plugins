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
#include <stdbool.h>
#include <string.h>

static bool _starts_with(const char *str, const char *prefix) {
    return strncmp(prefix, str, strlen(prefix)) == 0;
}

int init_utils_suite(void) { return 0; }
int clean_utils_suite(void) { return 0; }

void test_starts_with_match(void) {
    CU_ASSERT_TRUE(_starts_with("--env:VAR=value", "--env:"));
    CU_ASSERT_TRUE(_starts_with("QRMI_TOKEN", "QRMI_"));
    CU_ASSERT_TRUE(_starts_with("hello world", "hello"));
}

void test_starts_with_no_match(void) {
    CU_ASSERT_FALSE(_starts_with("--env:VAR=value", "--var:"));
    CU_ASSERT_FALSE(_starts_with("QRMI_TOKEN", "TOKEN_"));
    CU_ASSERT_FALSE(_starts_with("hello world", "world"));
}

void test_starts_with_empty_prefix(void) {
    CU_ASSERT_TRUE(_starts_with("any string", ""));
    CU_ASSERT_TRUE(_starts_with("", ""));
}

void test_starts_with_empty_string(void) {
    CU_ASSERT_FALSE(_starts_with("", "prefix"));
}

void test_starts_with_exact_match(void) {
    CU_ASSERT_TRUE(_starts_with("test", "test"));
    CU_ASSERT_TRUE(_starts_with("QRMI", "QRMI"));
}

void test_starts_with_prefix_longer(void) {
    CU_ASSERT_FALSE(_starts_with("short", "very_long_prefix"));
}

void test_starts_with_case_sensitive(void) {
    CU_ASSERT_FALSE(_starts_with("Hello", "hello"));
    CU_ASSERT_FALSE(_starts_with("QRMI", "qrmi"));
    CU_ASSERT_TRUE(_starts_with("Hello", "Hello"));
}

void test_starts_with_special_chars(void) {
    CU_ASSERT_TRUE(_starts_with("--env:VAR=value", "--env:"));
    CU_ASSERT_TRUE(_starts_with("qpu_name_QRMI_TOKEN", "qpu_name_"));
    CU_ASSERT_TRUE(_starts_with("/path/to/file", "/path/"));
}

void test_starts_with_whitespace(void) {
    CU_ASSERT_TRUE(_starts_with(" leading space", " "));
    CU_ASSERT_FALSE(_starts_with("no leading space", " "));
    CU_ASSERT_TRUE(_starts_with("\ttab prefix", "\t"));
}

void test_starts_with_numeric(void) {
    CU_ASSERT_TRUE(_starts_with("12345", "123"));
    CU_ASSERT_FALSE(_starts_with("12345", "234"));
    CU_ASSERT_TRUE(_starts_with("2026-03-04", "2026"));
}

void test_starts_with_single_char(void) {
    CU_ASSERT_TRUE(_starts_with("abc", "a"));
    CU_ASSERT_FALSE(_starts_with("abc", "b"));
    CU_ASSERT_TRUE(_starts_with("x", "x"));
}

void test_starts_with_env_patterns(void) {
    CU_ASSERT_TRUE(_starts_with("ibm_kyoto_QRMI_TOKEN=xyz", "ibm_kyoto_QRMI_"));
    CU_ASSERT_TRUE(_starts_with("SLURM_JOB_QPU_RESOURCES=qpu1,qpu2", "SLURM_JOB_"));
    CU_ASSERT_TRUE(_starts_with("QRMI_JOB_TIMEOUT_SECONDS=3600", "QRMI_JOB_"));
}

void test_starts_with_plugin_args(void) {
    CU_ASSERT_TRUE(_starts_with("--env:QRMI_URL=https://example.com", "--env:"));
    CU_ASSERT_TRUE(_starts_with("--env:API_KEY=secret", "--env:"));
    CU_ASSERT_FALSE(_starts_with("--other:value", "--env:"));
}

void test_starts_with_resource_patterns(void) {
    CU_ASSERT_TRUE(_starts_with("ibm_kyoto", "ibm_"));
    CU_ASSERT_TRUE(_starts_with("ibm_osaka", "ibm_"));
    CU_ASSERT_FALSE(_starts_with("local_simulator", "ibm_"));
}

void test_starts_with_boundary(void) {
    const char *str = "test_string";
    CU_ASSERT_TRUE(_starts_with(str, str));
    CU_ASSERT_TRUE(_starts_with(str, "test_strin"));
    CU_ASSERT_FALSE(_starts_with("test", "test_"));
}

CU_TestInfo utils_tests[] = {
    {"test_starts_with_match", test_starts_with_match},
    {"test_starts_with_no_match", test_starts_with_no_match},
    {"test_starts_with_empty_prefix", test_starts_with_empty_prefix},
    {"test_starts_with_empty_string", test_starts_with_empty_string},
    {"test_starts_with_exact_match", test_starts_with_exact_match},
    {"test_starts_with_prefix_longer", test_starts_with_prefix_longer},
    {"test_starts_with_case_sensitive", test_starts_with_case_sensitive},
    {"test_starts_with_special_chars", test_starts_with_special_chars},
    {"test_starts_with_whitespace", test_starts_with_whitespace},
    {"test_starts_with_numeric", test_starts_with_numeric},
    {"test_starts_with_single_char", test_starts_with_single_char},
    {"test_starts_with_env_patterns", test_starts_with_env_patterns},
    {"test_starts_with_plugin_args", test_starts_with_plugin_args},
    {"test_starts_with_resource_patterns", test_starts_with_resource_patterns},
    {"test_starts_with_boundary", test_starts_with_boundary},
    CU_TEST_INFO_NULL,
};

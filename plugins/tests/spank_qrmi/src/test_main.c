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
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>

/* External test suite declarations */
extern CU_TestInfo buf_tests[];
extern CU_TestInfo strbuf_tests[];
extern CU_TestInfo utils_tests[];

extern int init_buf_suite(void);
extern int clean_buf_suite(void);
extern int init_strbuf_suite(void);
extern int clean_strbuf_suite(void);
extern int init_utils_suite(void);
extern int clean_utils_suite(void);

/* Test suite definitions */
static CU_SuiteInfo suites[] = {
    {"Buffer Tests (buf.c)", init_buf_suite, clean_buf_suite, NULL, NULL, buf_tests},
    {"String Buffer Tests (strbuf.c)", init_strbuf_suite, clean_strbuf_suite, NULL, NULL, strbuf_tests},
    {"Utility Function Tests", init_utils_suite, clean_utils_suite, NULL, NULL, utils_tests},
    CU_SUITE_INFO_NULL,
};

/**
 * Main test runner
 */
int main(int argc, char *argv[]) {
    CU_ErrorCode error;
    int run_mode = 0; /* 0 = normal, 1 = verbose, 2 = silent */

    /* Parse command line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            run_mode = 1;
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--silent") == 0) {
            run_mode = 2;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Usage: %s [OPTIONS]\n", argv[0]);
            printf("Options:\n");
            printf("  -v, --verbose    Verbose output\n");
            printf("  -s, --silent     Silent mode (minimal output)\n");
            printf("  -h, --help       Show this help message\n");
            return 0;
        }
    }

    /* Initialize CUnit test registry */
    if (CUE_SUCCESS != CU_initialize_registry()) {
        fprintf(stderr, "Failed to initialize CUnit registry: %s\n",
                CU_get_error_msg());
        return CU_get_error();
    }

    /* Register test suites */
    error = CU_register_suites(suites);
    if (CUE_SUCCESS != error) {
        fprintf(stderr, "Failed to register test suites: %s\n",
                CU_get_error_msg());
        CU_cleanup_registry();
        return CU_get_error();
    }

    /* Set output mode based on command line arguments */
    if (run_mode == 1) {
        CU_basic_set_mode(CU_BRM_VERBOSE);
    } else if (run_mode == 2) {
        CU_basic_set_mode(CU_BRM_SILENT);
    } else {
        CU_basic_set_mode(CU_BRM_NORMAL);
    }

    /* Run all tests */
    printf("\n");
    printf("========================================\n");
    printf("  SPANK QRMI Plugin - CUnit Test Suite\n");
    printf("========================================\n");
    printf("\n");

    CU_basic_run_tests();

    /* Print summary */
    printf("\n");
    printf("========================================\n");
    printf("  Test Summary\n");
    printf("========================================\n");
    printf("  Suites run:    %u\n", CU_get_number_of_suites_run());
    printf("  Tests run:     %u\n", CU_get_number_of_tests_run());
    printf("  Assertions:    %u\n", CU_get_number_of_asserts());
    printf("  Successes:     %u\n", CU_get_number_of_successes());
    printf("  Failures:      %u\n", CU_get_number_of_failures());
    printf("========================================\n");
    printf("\n");

    /* Get number of failures for return code */
    unsigned int num_failures = CU_get_number_of_failures();

    /* Cleanup */
    CU_cleanup_registry();

    /* Return non-zero if there were failures */
    return (num_failures == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

// Made with Bob

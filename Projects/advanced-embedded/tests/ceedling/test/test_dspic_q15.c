/**
 * @file    test_dspic_q15.c
 * @brief   Host unit tests: test dspic q15.
 * @project Advanced Embedded Home Lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "unity.h"
#include "dspic_q15.h"
#include <limits.h>
void setUp(void) {}
void tearDown(void) {}
void test_cancels_opposite_products(void) {
    const int16_t a[] = {16384, -16384};
    const int16_t b[] = {16384, 16384};
    TEST_ASSERT_EQUAL_INT16(0, dspic_q15_mac_sat(a, b, 2U));
}
void test_saturates_positive_result(void) {
    const int16_t a[] = {INT16_MAX, INT16_MAX};
    const int16_t b[] = {INT16_MAX, INT16_MAX};
    TEST_ASSERT_EQUAL_INT16(INT16_MAX, dspic_q15_mac_sat(a, b, 2U));
}
void test_saturates_negative_result(void) {
    const int16_t a[] = {INT16_MIN, INT16_MIN};
    const int16_t b[] = {INT16_MAX, INT16_MAX};
    TEST_ASSERT_EQUAL_INT16(INT16_MIN, dspic_q15_mac_sat(a, b, 2U));
}
void test_rejects_empty_or_null_buffers_safely(void) {
    const int16_t a[] = {1};
    TEST_ASSERT_EQUAL_INT16(0, dspic_q15_mac_sat(0, a, 1U));
    TEST_ASSERT_EQUAL_INT16(0, dspic_q15_mac_sat(a, a, 0U));
}

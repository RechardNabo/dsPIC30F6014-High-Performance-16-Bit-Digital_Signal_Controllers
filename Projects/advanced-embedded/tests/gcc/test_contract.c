/**
 * @file    test_contract.c
 * @brief   Host unit tests: test contract.
 * @project Advanced Embedded Home Lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include <assert.h>
#include <stdint.h>
#include <limits.h>
#include "dspic_q15.h"
int main(void) {
    const int16_t a[] = {16384, -16384};
    const int16_t b[] = {16384, 16384};
    const int16_t hi[] = {INT16_MAX, INT16_MAX};
    const int16_t one[] = {INT16_MAX, INT16_MAX};
    const int16_t low[] = {INT16_MIN, INT16_MIN};
    assert(dspic_q15_mac_sat(a, b, 2U) == 0);
    assert(dspic_q15_mac_sat(hi, one, 2U) == INT16_MAX);
    assert(dspic_q15_mac_sat(low, one, 2U) == INT16_MIN);
    assert(dspic_q15_mac_sat(0, one, 1U) == 0);
    assert(dspic_q15_mac_sat(a, b, 0U) == 0);
    return 0;
}

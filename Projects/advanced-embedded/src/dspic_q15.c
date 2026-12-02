/**
 * @file    dspic_q15.c
 * @brief   Portable target contract: dspic q15.
 * @project Advanced Embedded Home Lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "dspic_q15.h"
#include <limits.h>
int16_t dspic_q15_mac_sat(const int16_t *samples, const int16_t *coefficients, size_t count) {
    size_t index;
    int64_t accumulator = 0;
    int64_t rounded;
    if ((samples == 0) || (coefficients == 0) || (count == 0U)) {
        return 0;
    }
    for (index = 0U; index < count; index++) {
        accumulator += (int64_t)samples[index] * (int64_t)coefficients[index];
    }
    rounded = accumulator / INT64_C(32768);
    if ((accumulator % INT64_C(32768)) >= INT64_C(16384)) {
        rounded++;
    } else if ((accumulator % INT64_C(32768)) <= -INT64_C(16384)) {
        rounded--;
    }
    if (rounded > INT16_MAX) {
        return INT16_MAX;
    }
    if (rounded < INT16_MIN) {
        return INT16_MIN;
    }
    return (int16_t)rounded;
}

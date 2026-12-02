/**
 * @file    dspic_q15.h
 * @brief   Portable target contract: dspic q15.
 * @project Advanced Embedded Home Lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#ifndef DSPIC_Q15_H
#define DSPIC_Q15_H
#include <stddef.h>
#include <stdint.h>
/**
 * @brief Dspic q15 mac sat.
 * @param samples Input or state parameter.
 * @param coefficients Input or state parameter.
 * @param count Input or state parameter.
 * @return Status or validated result.
 * @note Pure logic; no peripheral access or blocking calls.
 */
int16_t dspic_q15_mac_sat(const int16_t *samples, const int16_t *coefficients, size_t count);
#endif

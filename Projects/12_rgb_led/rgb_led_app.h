/* rgb_led_app.h — continuous rainbow rotation (dsPIC: Output Compare PWM).
 * RGB shares TMR2 inside pwm_out — same frequency, independent duty. */
#ifndef RGB_LED_APP_H
#define RGB_LED_APP_H

#include <stdint.h>
#include <stdbool.h>
#include "../../drivers/devices/pwm_out/pwm_out.h"
#include "../lib/colorwheel.h"

typedef struct {
    rgb_led_t device;
    uint16_t hue;
} rgb_led_app_t;

void rgb_led_app_init(rgb_led_app_t *app, uint8_t r_oc, uint8_t g_oc, uint8_t b_oc,
                      uint32_t fcy_hz, uint32_t freq);
void rgb_led_app_step(rgb_led_app_t *app);
uint16_t rgb_led_app_hue(const rgb_led_app_t *app);

#endif

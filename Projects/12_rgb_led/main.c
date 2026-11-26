/* main.c — Continuous rainbow rotation (dsPIC: OC1/2/3 share TMR2).
 * Standalone flashable firmware; logic pinned by test_rgb_led_app.c. */
#include <stdint.h>
#include "rgb_led_app.h"
#include "../../drivers/devices/kit/kit.h"

#define FCY_HZ  29491200UL

int main(void)
{
    rgb_led_app_t app;
    rgb_led_app_init(&app, 1U, 2U, 3U, FCY_HZ, 1000U);
    for (;;) {
        rgb_led_app_step(&app);
        /* 10ms tick: full rainbow cycle in 7.7s */
    }
    return 0;
}

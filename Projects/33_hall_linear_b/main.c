/* main.c — kit module #33 Linear Hall #33 — standalone firmware, dsPIC30F6014.
 * Super-loop over the device layer. Wiring/verification: README.md.
 * Build: XC16. Host-verified logic: drivers/tests/unit/ (106 tests). */
#include <stdint.h>
#include <stdbool.h>
#include "../../../drivers/devices/kit/kit.h"
#include "../../../drivers/devices/pal/devpal.h"

#define LOOP_PAUSE  100000UL   /* crude pacing count — replace with timer compare */

int main(void)
{
    analog_in_t sensor;
    analog_in_config_t cfg = kit_analog_config(KIT_HALL_LINEAR_B, 0U);
    int32_t eng = 0;
    analog_in_init(&sensor, &cfg);
    for (;;) {
        analog_in_read_scaled(&sensor, &eng);   /* report over UART2 console */
    }
}

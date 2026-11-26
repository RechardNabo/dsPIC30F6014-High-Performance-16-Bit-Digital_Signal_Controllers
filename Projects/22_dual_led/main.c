/* main.c — kit module #22 Dual LED — standalone firmware, dsPIC30F6014.
 * Super-loop over the device layer. Wiring/verification: README.md.
 * Build: XC16. Host-verified logic: drivers/tests/unit/ (106 tests). */
#include <stdint.h>
#include <stdbool.h>
#include "../../../drivers/devices/kit/kit.h"
#include "../../../drivers/devices/pal/devpal.h"

#define LOOP_PAUSE  100000UL   /* crude pacing count — replace with timer compare */

int main(void)
{
    dig_out_t red, green;
    dig_out_config_t rc = { DEVPAL_PIN(DSP_PORTD, 4), DIG_OUT_ACTIVE_HIGH };
    dig_out_config_t gc = { DEVPAL_PIN(DSP_PORTD, 5), DIG_OUT_ACTIVE_HIGH };
    dig_out_init(&red, &rc);
    dig_out_init(&green, &gc);
    bool phase = false;
    uint32_t n = 0U;
    for (;;) {
        phase = !phase;
        dig_out_set(&red, phase);
        dig_out_set(&green, !phase);
        for (n = 0U; n < LOOP_PAUSE; n++) { }
    }
}

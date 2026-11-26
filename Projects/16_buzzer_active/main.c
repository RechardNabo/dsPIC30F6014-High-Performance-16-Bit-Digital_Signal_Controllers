/* main.c — kit module #16 Active Buzzer — standalone firmware, dsPIC30F6014.
 * Super-loop over the device layer. Wiring/verification: README.md.
 * Build: XC16. Host-verified logic: drivers/tests/unit/ (106 tests). */
#include <stdint.h>
#include <stdbool.h>
#include "../../../drivers/devices/kit/kit.h"
#include "../../../drivers/devices/pal/devpal.h"

#define LOOP_PAUSE  100000UL   /* crude pacing count — replace with timer compare */

int main(void)
{
    dig_out_t dev;
    dig_out_config_t cfg = kit_dig_out_config(KIT_BUZZER_ACTIVE, kit_default_pin(KIT_BUZZER_ACTIVE));
    dig_out_init(&dev, &cfg);
    uint32_t n = 0U;
    for (;;) {
        dig_out_toggle(&dev);
        for (n = 0U; n < LOOP_PAUSE; n++) { }   /* crude blink pacing */
    }
}

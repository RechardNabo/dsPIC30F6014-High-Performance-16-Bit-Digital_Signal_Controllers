/* main.c — kit module #15 KY-040 Encoder — standalone firmware, dsPIC30F6014.
 * Super-loop over the device layer. Wiring/verification: README.md.
 * Build: XC16. Host-verified logic: drivers/tests/unit/ (106 tests). */
#include <stdint.h>
#include <stdbool.h>
#include "../../../drivers/devices/kit/kit.h"
#include "../../../drivers/devices/pal/devpal.h"

#define LOOP_PAUSE  100000UL   /* crude pacing count — replace with timer compare */

int main(void)
{
    quad_enc_t enc;
    quad_enc_config_t ecfg = { DEVPAL_PIN(DSP_PORTB, 8), DEVPAL_PIN(DSP_PORTB, 9), 1 };
    quad_enc_init(&enc, &ecfg);
    int32_t last = 0;
    for (;;) {
        quad_enc_sample(&enc);
        if (quad_enc_detents(&enc) != last) {
            last = quad_enc_detents(&enc);   /* report over UART2 console */
        }
    }
}

/* main.c — kit module #18 Passive Buzzer — standalone firmware, dsPIC30F6014.
 * Super-loop over the device layer. Wiring/verification: README.md.
 * Build: XC16. Host-verified logic: drivers/tests/unit/ (106 tests). */
#include <stdint.h>
#include <stdbool.h>
#include "../../../drivers/devices/kit/kit.h"
#include "../../../drivers/devices/pal/devpal.h"

#define LOOP_PAUSE  100000UL   /* crude pacing count — replace with timer compare */

int main(void)
{
    buzzer_t buzz;
    buzzer_init(&buzz, 3U, DSP_OC_TIMER3, 29491200UL);   /* OC4 on TMR3 — retuning never disturbs RGB TMR2 */
    static const uint32_t scale[8] = { 262U, 294U, 330U, 349U, 392U, 440U, 494U, 523U };
    uint8_t note = 0U;
    uint32_t n = 0U;
    for (;;) {
        buzzer_tone(&buzz, scale[note]);
        note = (uint8_t)((note + 1U) % 8U);
        for (n = 0U; n < LOOP_PAUSE * 2U; n++) { }
    }
}

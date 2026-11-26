/* main.c — Two-octave scale player (dsPIC: OC4 + TMR3).
 * Standalone flashable firmware; logic pinned by test_buzzer_passive_app.c. */
#include <stdint.h>
#include "buzzer_passive_app.h"
#include "../../drivers/devices/kit/kit.h"

#define FCY_HZ  29491200UL

int main(void)
{
    buzzer_passive_app_t app;
    buzzer_passive_app_init(&app, 4U, FCY_HZ);
    for (;;) {
        buzzer_passive_app_step(&app);
        /* one note per 300ms tick on target */
    }
    return 0;
}

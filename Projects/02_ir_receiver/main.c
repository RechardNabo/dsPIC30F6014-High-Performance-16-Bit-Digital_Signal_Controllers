/* main.c — kit module #2 IR Receiver — standalone firmware, dsPIC30F6014.
 * Super-loop over the device layer. Wiring/verification: README.md.
 * Build: XC16. Host-verified logic: drivers/tests/unit/ (106 tests). */
#include <stdint.h>
#include <stdbool.h>
#include "../../../drivers/devices/kit/kit.h"
#include "../../../drivers/devices/pal/devpal.h"

#define LOOP_PAUSE  100000UL   /* crude pacing count — replace with timer compare */

int main(void)
{

    for (;;) {
        /* PLACEHOLDER: this module needs the 1-wire/capture time engine —
         * honestly UNSUPPORTED on dsPIC this pass; see kit.c */
    }
}

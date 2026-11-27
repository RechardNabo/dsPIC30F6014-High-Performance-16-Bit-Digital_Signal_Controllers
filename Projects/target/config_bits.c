/* config_bits.c — baseline configuration words for dsPIC30F6014 target builds.
 * Internal FRC (no crystal dependency), watchdog off. */
#include <xc.h>

_FOSC(CSW_FSCM_OFF & FRC);
_FWDT(WDT_OFF);
_FBORPOR(PBOR_OFF & BORV27 & PWRT_16 & MCLR_EN);
_FGS(CODE_PROT_OFF);

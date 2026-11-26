# dsPIC30F6014 Driver Library — dsPICDEM 1.1

Modular register-level drivers with the three-layer test pyramid, following
the proven PIC32MX795 template. Board facts extracted from the dsPICDEM 1.1
schematics (drawing 114402 sheets 1-5).

## Coverage

| Peripheral | Channels | Tests | Key contract |
|---|---|---|---|
| GPIO | 7 ports | 7 | masked writes — RD0/RD1 CAN-LED conflict protection |
| UART | 2 | 10 | exact 115200 divisor 15 at Fcy 29.4912 MHz, flow control UEN bits |
| SPI | 1 | 8 | two-stage prescaler encoding (NO divisor register on this silicon), closest-clock never exceeds request |
| ADC | 16 inputs | 8 | ADPCFG all-default-analog trap defeated, Tad 154ns floor, 12-bit masking |
| Timers | 5 | 7 | TWO-BIT TCKPS field — 1/8/64/256 only (the 8-value table is a PIC32-ism) |
| Input Capture | 8 | 7 | ICM encoding, FIFO semantics |
| Output Compare | 8 | 7 | OCxR+OCxRS startup write, double-buffered duty |
| CAN | 1 | 10 | tolerance-based bit timing, frame packing, loopback round-trip |
| I2C | 1 | 6 | family-manual divisor (NOT the PIC32 formula), ACKDT at bit 5 not 6 |
| DCI | 1 | 7 | I2S frame-sync semantics, WS/COFSG minus-one encoding |

**77 host tests, all green in the gcc mirror and Ceedling.**

## Cross-family traps this port exposed (why porting matters)

1. **TCKPS is 2 bits here, not 3** — the PIC32 timer prescaler table would
   have programmed nonsense bits that compile fine.
2. **SPI has no BRG register** — two-stage prescaler with 32 legal clocks;
   the driver picks closest-legal-and-never-over, and the PPRE bit encoding
   bug (inverted mapping) was caught by the bit-exact test.
3. **CAN bit rates are inexact on this crystal** — 250k best-fits to 245.76k
   (1.7%). The driver documents the 2% ceiling rather than pretending; a
   design needing exact rates needs a different crystal.
4. **I2C divisor formula differs** (FCY/F − FCY/1.111MHz − 1) and ACKDT is
   bit 5, not 6 — both compile-clean either way, caught only by bit-exact tests.
5. **IC/OC count is 8, not 5** — channel tables rebuilt from the datasheet.

## HIL rigs (physical board)

The dsPICDEM 1.1 is communications-heavy: 2× RS-232 (Port B with flow
control), RS-485, CAN with MCP2551, Si3000 voice codec on DCI, SPI DAC +
digital pot, temp sensor + potentiometer, 4 buttons, 4 LEDs, graphics LCD
via PIC18 coprocessor. HIL scripts in `tests/hil/` map each driver to its
onboard rig. LED0/LED1 share RD0/RD1 with CAN — encoded in the BSP.

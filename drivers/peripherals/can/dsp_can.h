/* dsp_can.h — CAN1 driver for dsPIC30F6014.
 * The repo's flagship peripheral (extended 29-bit IDs, 50-node plan).
 * Bit timing: Tq = (BRP+1)·2/Fcy; bit time = 1+PropSeg+PS1+PS2 Tq.
 * init() computes timing from a requested bitrate and validates the total
 * fits the hardware segment limits — wrong bit timing is silent until the
 * bus is under load, so the math is test-pinned.
 * Loopback mode gives real verification with no second node required.
 *
 * CRYSTAL REALITY: the 7.3728 MHz board crystal cannot produce exact
 * standard CAN bit rates at Fcy 29.4912 MHz ? best fit for 250k is
 * 245.76k (1.7% low). That is within tolerance for short buses but it is
 * NOT exact; timing validation uses a documented 2% ceiling. A design
 * needing bit-exact CAN rates needs an 8/16 MHz crystal ? a hardware
 * lesson this driver makes visible instead of hiding. */
#ifndef DSP_CAN_H
#define DSP_CAN_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DSP_CAN_STATUS_OK = 0,
    DSP_CAN_STATUS_INVALID_PARAM,
    DSP_CAN_STATUS_TIMING_IMPOSSIBLE,
    DSP_CAN_STATUS_NO_TX_BUFFER,
    DSP_CAN_STATUS_NO_MESSAGE
} dsp_can_status_t;

/* Operating modes — bits map to C1CTRL REQOP encoding. */
typedef enum {
    DSP_CAN_MODE_NORMAL = 0,
    DSP_CAN_MODE_LOOPBACK,   /* self-receive — HIL without a second node */
    DSP_CAN_MODE_LISTEN_ONLY,
    DSP_CAN_MODE_DISABLED
} dsp_can_mode_t;

typedef struct {
    uint32_t fcy_hz;
    uint32_t bitrate;      /* 125000 / 250000 / 500000 / 1000000 typical */
    dsp_can_mode_t mode;
} dsp_can_config_t;

typedef struct {
    uint32_t id;           /* 11-bit standard or 29-bit extended */
    bool     extended;
    uint8_t  dlc;          /* 0-8 */
    uint8_t  data[8];
} dsp_can_frame_t;

/* Bit timing limits per family manual: PropSeg+PS1 max 16 Tq total window,
 * PS2 2-8 Tq, SJW 1-4, BRP 1-64. SyncSeg fixed at 1. */
#define DSP_CAN_SJW_TQ  1U

dsp_can_status_t dsp_can_init(const dsp_can_config_t *config);

/* TX from buffer 0. NO_TX_BUFFER when all three hardware TX buffers full. */
dsp_can_status_t dsp_can_send(const dsp_can_frame_t *frame);

/* Non-blocking receive pop. NO_MESSAGE when the FIFO is empty. */
dsp_can_status_t dsp_can_receive(dsp_can_frame_t *frame_out);

/* Bit-timing computation exposed for tests. Returns false when the
 * requested bitrate cannot be met within hardware limits. */
bool dsp_can_compute_timing(uint32_t fcy_hz, uint32_t bitrate,
                            uint8_t *brp, uint8_t *prop_seg,
                            uint8_t *ps1, uint8_t *ps2);

#endif

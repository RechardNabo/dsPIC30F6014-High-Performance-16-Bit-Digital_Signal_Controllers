/* dsp_ic.h — input capture driver for dsPIC30F6014 (IC1-IC8). */
#ifndef DSP_IC_H
#define DSP_IC_H

#include <stdint.h>
#include <stdbool.h>

typedef enum { DSP_IC1 = 0, DSP_IC2, DSP_IC3, DSP_IC4, DSP_IC5, DSP_IC6, DSP_IC7, DSP_IC8, DSP_IC_COUNT } dsp_ic_channel_t;
typedef enum { DSP_IC_STATUS_OK = 0, DSP_IC_STATUS_INVALID_CHANNEL, DSP_IC_STATUS_INVALID_PARAM } dsp_ic_status_t;
typedef enum { DSP_IC_EDGE_RISING = 0, DSP_IC_EDGE_FALLING, DSP_IC_EDGE_EVERY, DSP_IC_EDGE_RISING_DIV4, DSP_IC_EDGE_RISING_DIV16 } dsp_ic_edge_t;
typedef enum { DSP_IC_TIMER3 = 0, DSP_IC_TIMER2 } dsp_ic_timer_t;

typedef struct { dsp_ic_edge_t edge; dsp_ic_timer_t timer; } dsp_ic_config_t;

dsp_ic_status_t dsp_ic_init(dsp_ic_channel_t ch, const dsp_ic_config_t *config);
bool dsp_ic_read(dsp_ic_channel_t ch, uint16_t *capture_out);
bool dsp_ic_has_data(dsp_ic_channel_t ch);
bool dsp_ic_overflowed(dsp_ic_channel_t ch);

#endif

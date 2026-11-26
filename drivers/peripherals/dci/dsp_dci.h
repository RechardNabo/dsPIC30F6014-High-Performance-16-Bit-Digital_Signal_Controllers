/* dsp_dci.h — DCI (codec interface) driver for dsPIC30F6014.
 * Wired to the Si3000 voice codec: I2S-style framing, 16-bit samples.
 * Frame length and data-word sizing are the codec-interop traps —
 * Si3000 wants specific COFSG/WS values, validated at init. */
#ifndef DSP_DCI_H
#define DSP_DCI_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DSP_DCI_STATUS_OK = 0,
    DSP_DCI_STATUS_INVALID_PARAM,
    DSP_DCI_STATUS_NOT_PRESENT
} dsp_dci_status_t;

typedef enum {
    DSP_DCI_FORMAT_I2S = 0,      /* frame sync one clock early, offset data */
    DSP_DCI_FORMAT_AC16,         /* AC'97 16-bit */
    DSP_DCI_FORMAT_JUSTIFIED     /* left/right justified multi-slot */
} dsp_dci_format_t;

typedef struct {
    dsp_dci_format_t format;
    uint8_t  data_words;    /* words per frame — Si3000 stereo = 2 */
    uint8_t  word_length;   /* bits per word, 4-16 */
    uint8_t  frame_clocks;  /* bit clocks per frame (COFSG) */
} dsp_dci_config_t;

dsp_dci_status_t dsp_dci_init(const dsp_dci_config_t *config);
dsp_dci_status_t dsp_dci_write_sample(uint16_t sample);
bool dsp_dci_read_sample(uint16_t *sample_out);

#endif

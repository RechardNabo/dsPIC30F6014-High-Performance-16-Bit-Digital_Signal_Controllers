/* climate_station.h — integration app 1 (dsPIC adaptation): dual-LM35
 * cross-validated climate monitor + RGB LED band indicator.
 * Devices: LM35 #21 + LM35 #32 (the kit ships two) + RGB LED #12.
 * The ADVANCED part — cross-validation: two independent sensor channels
 * must agree within 3C or the app reports SENSOR_FAULT rather than
 * trusting either. (RP2040 original cross-checks LM35 vs DS18B20; the
 * 1-wire stack is deferred on dsPIC — two LM35s on independent ADC
 * channels preserve the architecture: independent paths, agreement test.)
 * Non-blocking FSM — one step per call. */
#ifndef CLIMATE_STATION_H
#define CLIMATE_STATION_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    CLIMATE_STATE_INIT = 0,
    CLIMATE_STATE_READ_LM35_A,
    CLIMATE_STATE_READ_LM35_B,
    CLIMATE_STATE_EVALUATE,
    CLIMATE_STATE_SENSOR_FAULT
} climate_state_t;

typedef enum {
    CLIMATE_BAND_COLD = 0,
    CLIMATE_BAND_COMFORT,
    CLIMATE_BAND_HOT,
    CLIMATE_BAND_FAULT
} climate_band_t;

typedef struct {
    climate_state_t state;
    int32_t lm35a_centic;
    int32_t lm35b_centic;
    climate_band_t band;
    uint32_t fault_count;
} climate_station_t;

void climate_station_init(climate_station_t *app);
void climate_station_step(climate_station_t *app);
climate_band_t climate_classify(int32_t centic);
bool climate_sensors_agree(int32_t a_centic, int32_t b_centic);

#endif

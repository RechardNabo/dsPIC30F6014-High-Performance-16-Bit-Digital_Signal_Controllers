/* test_app_climate.c — host tests, dsPIC device layer. */
#include "unity.h"
#include "xc.h"

#include "climate_station.h"

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

static void prime_adc(uint16_t raw)
{
    ADCON1 |= 1U;
    ADCBUF0 = raw;
}

void test_classify_bands(void)
{
    TEST_ASSERT_EQUAL(CLIMATE_BAND_COLD, climate_classify(1500));
    TEST_ASSERT_EQUAL(CLIMATE_BAND_COMFORT, climate_classify(2200));
    TEST_ASSERT_EQUAL(CLIMATE_BAND_HOT, climate_classify(3000));
}

void test_agree_within_tolerance(void)
{
    TEST_ASSERT_TRUE(climate_sensors_agree(2200, 2400));
    TEST_ASSERT_FALSE(climate_sensors_agree(2200, 2600));
}

void test_agreeing_sensors_yield_comfort_band(void)
{
    climate_station_t app;
    int i;
    climate_station_init(&app);
    /* both LM35s at same raw: 273 counts ~= 22.0C comfort */
    prime_adc(273U);
    for (i = 0; i < 4; i++) {   /* INIT->A->B->EVALUATE */
        prime_adc(273U);        /* re-arm per read — mock is instant */
        climate_station_step(&app);
    }
    TEST_ASSERT_EQUAL(CLIMATE_BAND_COMFORT, app.band);
    TEST_ASSERT_EQUAL_UINT32(0U, app.fault_count);
}

#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_app_climate.c");
    RUN_TEST(test_classify_bands);
    RUN_TEST(test_agree_within_tolerance);
    RUN_TEST(test_agreeing_sensors_yield_comfort_band);
    return UnityEnd();
}
#endif

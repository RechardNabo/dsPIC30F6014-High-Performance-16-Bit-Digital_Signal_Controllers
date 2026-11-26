/* test_dev_kit.c — host tests, dsPIC device layer. */
#include "unity.h"
#include "xc.h"

#include "kit.h"

void setUp(void)    { mock_sfr_reset(); }
void tearDown(void) {}

void test_every_module_id_has_info(void)
{
    int id;
    for (id = 1; id <= 35; id++) {
        TEST_ASSERT_NOT_NULL(kit_info((kit_module_id_t)id));
    }
}

void test_relay_marked_5v_and_active_low(void)
{
    const dig_out_config_t c = kit_dig_out_config(KIT_RELAY, 0x38U);
    TEST_ASSERT_TRUE(kit_info(KIT_RELAY)->module_needs_5v);
    TEST_ASSERT_EQUAL(DIG_OUT_ACTIVE_LOW, c.active);
}

void test_onewire_modules_unsupported_this_pass(void)
{
    /* honest status: DHT11/DS18B20 need the pin-schedule time engine */
    TEST_ASSERT_EQUAL(KIT_CLASS_UNSUPPORTED, kit_info(KIT_DHT11)->cls);
    TEST_ASSERT_EQUAL(KIT_CLASS_UNSUPPORTED, kit_info(KIT_DS18B20)->cls);
    TEST_ASSERT_EQUAL(KIT_CLASS_UNSUPPORTED, kit_info(KIT_IR_RECEIVER)->cls);
}

void test_vibration_gets_short_debounce(void)
{
    const dig_in_config_t c = kit_dig_in_config(KIT_VIBRATION, 0x30U);
    TEST_ASSERT_EQUAL_UINT8(2U, c.debounce_samples);
    TEST_ASSERT_EQUAL(DIG_IN_ACTIVE_LOW, c.active);
}

#ifdef UNIT_TEST_HOST_STANDALONE
int main(void)
{
    UnityBegin("test_dev_kit.c");
    RUN_TEST(test_every_module_id_has_info);
    RUN_TEST(test_relay_marked_5v_and_active_low);
    RUN_TEST(test_onewire_modules_unsupported_this_pass);
    RUN_TEST(test_vibration_gets_short_debounce);
    return UnityEnd();
}
#endif

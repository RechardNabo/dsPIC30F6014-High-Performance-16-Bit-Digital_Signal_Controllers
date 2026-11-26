/* test_ir_proximity_app.c — 3 tests pinning the event-counting contract (dsPIC).
 * Pin injection is port/mask: devpal encodes (port << 4) | pin. */
#include "unity.h"
#include "xc.h"
#include "ir_proximity_app.h"
#include "../../drivers/devices/kit/kit.h"

static ir_proximity_app_t app;
static dig_in_config_t cfg;
static uint8_t pin;

void setUp(void)
{
    mock_sfr_reset();
    pin = kit_default_pin(KIT_IR_PROXIMITY);
    cfg = kit_dig_in_config(KIT_IR_PROXIMITY, pin);
    ir_proximity_app_init(&app, pin);
}
void tearDown(void) {}

static volatile uint16_t *port_reg(unsigned port)
{
    switch (port) {
        case 0: return &PORTA;
        case 1: return &PORTB;
        case 2: return &PORTC;
        case 3: return &PORTD;
        case 4: return &PORTE;
        case 5: return &PORTF;
        default: return &PORTG;
    }
}

static volatile uint16_t *tris_reg(unsigned port)
{
    switch (port) {
        case 0: return &TRISA;
        case 1: return &TRISB;
        case 2: return &TRISC;
        case 3: return &TRISD;
        case 4: return &TRISE;
        case 5: return &TRISF;
        default: return &TRISG;
    }
}

static void drive_active(bool on)
{
    volatile uint16_t *reg = port_reg((unsigned)(pin >> 4));
    const uint16_t mask = (uint16_t)(1U << (pin & 0x0FU));
    const bool high = (cfg.active == DIG_IN_ACTIVE_HIGH) ? on : !on;
    if (high) *reg |= mask; else *reg &= (uint16_t)~mask;
}

static void settle(int ticks)
{
    int i;
    for (i = 0; i < ticks; i++) (void)ir_proximity_app_step(&app);
}

static void test_init_is_clean(void)
{
    const uint16_t mask = (uint16_t)(1U << (pin & 0x0FU));
    TEST_ASSERT_EQUAL_UINT32(0U, ir_proximity_app_events(&app));
    TEST_ASSERT_EQUAL_HEX16(mask, *tris_reg((unsigned)(pin >> 4)) & mask);   /* TRIS set = input */
}

static void test_one_activation_counts_once_even_when_held(void)
{
    drive_active(true);
    settle(12);
    TEST_ASSERT_EQUAL_UINT32(1U, ir_proximity_app_events(&app));
    settle(20);
    TEST_ASSERT_EQUAL_UINT32(1U, ir_proximity_app_events(&app));
}

static void test_release_and_reactivation_counts_again(void)
{
    drive_active(true);
    settle(12);
    drive_active(false);
    settle(12);
    drive_active(true);
    settle(12);
    TEST_ASSERT_EQUAL_UINT32(2U, ir_proximity_app_events(&app));
}

#ifndef UNIT_TEST_NO_MAIN
int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_init_is_clean);
    RUN_TEST(test_one_activation_counts_once_even_when_held);
    RUN_TEST(test_release_and_reactivation_counts_again);
    return UNITY_END();
}
#endif

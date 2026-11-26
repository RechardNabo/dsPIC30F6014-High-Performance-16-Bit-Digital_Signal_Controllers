# Generic GCC mirror — dsPIC30F6014 driver library.
CC       = gcc
BUILD   := build
DRIVERS := ..
UNIT    := unit
VENDOR  := vendor/unity

CFLAGS  := -std=c99 -Wall -Wextra -Werror -g -DUNIT_TEST_HOST -DUNIT_TEST_HOST_STANDALONE
INCLUDES := -I$(UNIT)/support \
            -I$(DRIVERS)/peripherals/gpio \
            -I$(DRIVERS)/peripherals/uart \
            -I$(DRIVERS)/peripherals/spi \
            -I$(DRIVERS)/peripherals/adc \
            -I$(DRIVERS)/peripherals/timer \
            -I$(DRIVERS)/peripherals/input_capture \
            -I$(DRIVERS)/peripherals/output_compare \
            -I$(DRIVERS)/peripherals/can \
            -I$(DRIVERS)/peripherals/i2c \
            -I$(DRIVERS)/peripherals/dci \
            -I$(DRIVERS)/bsp \
            -I$(DRIVERS)/devices/pal \
            -I$(DRIVERS)/devices/dig_in \
            -I$(DRIVERS)/devices/dig_out \
            -I$(DRIVERS)/devices/analog_in \
            -I$(DRIVERS)/devices/pwm_out \
            -I$(DRIVERS)/devices/quad_enc \
            -I$(DRIVERS)/devices/kit \
            -I$(DRIVERS)/apps/climate_station \
            -I$(DRIVERS)/apps/security_alarm \
            -I$(VENDOR)

MODULES := dsp_gpio dsp_uart dsp_spi dsp_adc dsp_tim dsp_ic dsp_oc dsp_can dsp_i2c dsp_dci \
           dev_dig_in dev_dig_out dev_analog_in dev_pwm_out dev_quad_enc dev_kit app_climate app_alarm

DRIVER_SRCS_dsp_gpio := $(DRIVERS)/peripherals/gpio/dsp_gpio.c
DRIVER_SRCS_dsp_uart := $(DRIVERS)/peripherals/uart/dsp_uart.c
DRIVER_SRCS_dsp_spi  := $(DRIVERS)/peripherals/spi/dsp_spi.c
DRIVER_SRCS_dsp_adc  := $(DRIVERS)/peripherals/adc/dsp_adc.c
DRIVER_SRCS_dsp_tim  := $(DRIVERS)/peripherals/timer/dsp_tim.c
DRIVER_SRCS_dsp_ic   := $(DRIVERS)/peripherals/input_capture/dsp_ic.c
DRIVER_SRCS_dsp_oc   := $(DRIVERS)/peripherals/output_compare/dsp_oc.c
DRIVER_SRCS_dsp_can  := $(DRIVERS)/peripherals/can/dsp_can.c
DRIVER_SRCS_dsp_i2c  := $(DRIVERS)/peripherals/i2c/dsp_i2c.c
DRIVER_SRCS_dsp_dci  := $(DRIVERS)/peripherals/dci/dsp_dci.c
DEVPAL           := $(DRIVERS)/devices/pal/devpal.c
DRIVER_SRCS_dev_dig_in    := $(DRIVERS)/devices/dig_in/dig_in.c $(DEVPAL) $(DRIVERS)/peripherals/gpio/dsp_gpio.c
DRIVER_SRCS_dev_dig_out   := $(DRIVERS)/devices/dig_out/dig_out.c $(DEVPAL) $(DRIVERS)/peripherals/gpio/dsp_gpio.c
DRIVER_SRCS_dev_analog_in := $(DRIVERS)/devices/analog_in/analog_in.c $(DRIVERS)/devices/kit/kit.c $(DRIVERS)/peripherals/adc/dsp_adc.c
DRIVER_SRCS_dev_pwm_out   := $(DRIVERS)/devices/pwm_out/pwm_out.c $(DRIVERS)/peripherals/output_compare/dsp_oc.c $(DRIVERS)/peripherals/timer/dsp_tim.c
DRIVER_SRCS_dev_quad_enc  := $(DRIVERS)/devices/quad_enc/quad_enc.c $(DEVPAL) $(DRIVERS)/peripherals/gpio/dsp_gpio.c
DRIVER_SRCS_dev_kit       := $(DRIVERS)/devices/kit/kit.c $(DEVPAL) $(DRIVERS)/peripherals/gpio/dsp_gpio.c
DRIVER_SRCS_app_climate   := $(DRIVERS)/apps/climate_station/climate_station.c $(DRIVERS)/devices/analog_in/analog_in.c $(DRIVERS)/devices/pwm_out/pwm_out.c $(DRIVERS)/devices/kit/kit.c $(DRIVERS)/peripherals/adc/dsp_adc.c $(DRIVERS)/peripherals/output_compare/dsp_oc.c $(DRIVERS)/peripherals/timer/dsp_tim.c
DRIVER_SRCS_app_alarm     := $(DRIVERS)/apps/security_alarm/security_alarm.c

BINARIES := $(addprefix $(BUILD)/run_,$(addsuffix .exe,$(MODULES)))

all: $(BINARIES)
	@fail=0; \
	for bin in $(BINARIES); do \
		echo "--- $$bin"; \
		$$bin || fail=1; \
	done; \
	if [ $$fail -ne 0 ]; then echo "FAILURES PRESENT"; exit 1; fi; \
	echo "ALL MODULES PASS"

define module_rule
$(BUILD)/run_$(1).exe: $(UNIT)/test_$(1).c $(UNIT)/support/mock_sfr.c $(DRIVER_SRCS_$(1)) $(VENDOR)/unity.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) $$^ -o $$@
endef
$(foreach m,$(MODULES),$(eval $(call module_rule,$(m))))

clean:
	rm -rf $(BUILD)

.PHONY: all clean

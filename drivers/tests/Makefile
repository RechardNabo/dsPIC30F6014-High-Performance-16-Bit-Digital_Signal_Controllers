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
            -I$(VENDOR)

MODULES := gpio uart spi adc tim ic oc can i2c dci

DRIVER_SRCS_gpio := $(DRIVERS)/peripherals/gpio/dsp_gpio.c
DRIVER_SRCS_uart := $(DRIVERS)/peripherals/uart/dsp_uart.c
DRIVER_SRCS_spi  := $(DRIVERS)/peripherals/spi/dsp_spi.c
DRIVER_SRCS_adc  := $(DRIVERS)/peripherals/adc/dsp_adc.c
DRIVER_SRCS_tim  := $(DRIVERS)/peripherals/timer/dsp_tim.c
DRIVER_SRCS_ic   := $(DRIVERS)/peripherals/input_capture/dsp_ic.c
DRIVER_SRCS_oc   := $(DRIVERS)/peripherals/output_compare/dsp_oc.c
DRIVER_SRCS_can  := $(DRIVERS)/peripherals/can/dsp_can.c
DRIVER_SRCS_i2c  := $(DRIVERS)/peripherals/i2c/dsp_i2c.c
DRIVER_SRCS_dci  := $(DRIVERS)/peripherals/dci/dsp_dci.c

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
$(BUILD)/run_$(1).exe: $(UNIT)/test_dsp_$(1).c $(UNIT)/support/mock_sfr.c $(DRIVER_SRCS_$(1)) $(VENDOR)/unity.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) $$^ -o $$@
endef
$(foreach m,$(MODULES),$(eval $(call module_rule,$(m))))

clean:
	rm -rf $(BUILD)

.PHONY: all clean

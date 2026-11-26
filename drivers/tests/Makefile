# Generic GCC mirror — dsPIC30F6014 driver library. Same pattern as the
# PIC32 template: modules carry guarded main(), adding one means two lines.
CC       = gcc
BUILD   := build
DRIVERS := ..
UNIT    := unit
VENDOR  := vendor/unity

CFLAGS  := -std=c99 -Wall -Wextra -Werror -g -DUNIT_TEST_HOST -DUNIT_TEST_HOST_STANDALONE
INCLUDES := -I$(UNIT)/support \
            -I$(DRIVERS)/peripherals/gpio \
            -I$(DRIVERS)/peripherals/uart \
            -I$(DRIVERS)/bsp \
            -I$(VENDOR)

MODULES := gpio uart

DRIVER_SRCS_gpio := $(DRIVERS)/peripherals/gpio/dsp_gpio.c
DRIVER_SRCS_uart := $(DRIVERS)/peripherals/uart/dsp_uart.c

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

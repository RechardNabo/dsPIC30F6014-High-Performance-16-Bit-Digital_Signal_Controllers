# target.mk — shared dsPIC30F6014 target build for every module project.
# Requires Microchip XC16 (free) — install from microchip.com/mplab/compilers
# Produces build-target/$(PROJECT).hex — flashable with MPLAB IPE.
XC16    := C:/Program Files/Microchip/xc16/v2.10/bin
CC      := "$(XC16)/xc16-gcc.exe"
BIN2HEX := "$(XC16)/xc16-bin2hex.exe"
PROC    := 30F6014
CFLAGS  := -mcpu=$(PROC) -O1 -Wall -fno-common -g \
           -I. -I$(DEPTH)../drivers -I$(DEPTH)/lib
# DEPTH — relative path from the project dir back up to projects/
DEPTH   ?= ../
DRV     := $(DEPTH)../drivers
LIB     := $(DEPTH)/lib
TDIR    := build-target

DEVSRC := $(DRV)/devices/dig_in/dig_in.c $(DRV)/devices/analog_in/analog_in.c \
          $(DRV)/devices/dig_out/dig_out.c $(DRV)/devices/pwm_out/pwm_out.c \
          $(DRV)/devices/quad_enc/quad_enc.c $(DRV)/devices/kit/kit.c \
          $(DRV)/devices/pal/devpal.c \
          $(DRV)/peripherals/gpio/dsp_gpio.c $(DRV)/peripherals/adc/dsp_adc.c \
          $(DRV)/peripherals/output_compare/dsp_oc.c $(DRV)/peripherals/timer/dsp_tim.c
LIBSRC := $(LIB)/blink.c $(LIB)/edge_count.c $(LIB)/hysteresis.c \
          $(LIB)/colorwheel.c $(LIB)/sequencer.c $(LIB)/peak_detect.c

all: $(TDIR)/$(PROJECT).hex

$(TDIR):
	mkdir -p $(TDIR)

$(TDIR)/$(PROJECT).elf: main.c $(APP).c $(DEPTH)/target/config_bits.c $(DEVSRC) $(LIBSRC) | $(TDIR)
	$(CC) $(CFLAGS) -o $@ main.c $(APP).c $(DEPTH)/target/config_bits.c $(DEVSRC) $(LIBSRC) \
	      -Wl,-Map=$(TDIR)/$(PROJECT).map

$(TDIR)/$(PROJECT).hex: $(TDIR)/$(PROJECT).elf
	$(BIN2HEX) $< -o $@

clean:
	rm -rf $(TDIR)

.PHONY: all clean

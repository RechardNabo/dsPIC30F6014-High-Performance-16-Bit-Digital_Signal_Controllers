# dsPIC30F6014 Advanced Embedded / Avionics Track

Central shared workspace: [SoC-Linux-Systems/projects/avionics-platform](../../../SoC-Linux-Systems/projects/avionics-platform)

**Target role:** 16-bit assembly/C interop target, RS-422 bus peer, and register-mapped peripheral peer for Linux-driver work.

This directory is the target-specific entry point for the advanced-embedded /
avionics-platform labs. It is intentionally separate from the generic sensor
sensor/integration project set elsewhere in this repo.

## Boundary

Keep portable protocol, PAL and requirements-based logic in the central
`SoC-Linux-Systems/projects/avionics-platform` workspace. Put only target
startup, peripheral binding, pin/clock configuration, timing measurement and
hardware-specific evidence here. Do not copy the portable core into this repo
unless a deliberate shared-library import mechanism is introduced.

## Initial target work

- [ ] Write parity, CRC and bit-reversal routines in assembly with C reference implementations.
- [ ] Implement the second endpoint for PIC32/Pi RS-422 test links.
- [ ] Expose a small controlled register map over I2C or SPI for a Linux driver exercise.
- [ ] Measure routine timing and document clock configuration and instruction-cycle assumptions.

## Evidence expected

XC16 build output, C-vs-assembly equivalence tests, timing tables, and bus-peer test logs.

## Done when

- the target binding builds without hiding warnings;
- the central host tests still pass;
- target behaviour is captured in a repeatable test or measurement log;
- limitations and electrical assumptions are written down.

## Test suites

This project includes its own Ceedling/Unity, standalone GCC, and Python
hardware-mock tests for Q15 fixed-point multiply-accumulate saturation. Run all three from this directory:

```sh
make test
```

Use `make test-ceedling`, `make test-gcc`, or `make test-python` to run one
layer. The hardware mock does not replace on-board HIL checks. See
[`tests/README.md`](tests/README.md) for scope and boundaries.

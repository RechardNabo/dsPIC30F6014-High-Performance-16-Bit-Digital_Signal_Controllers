#!/usr/bin/env python3
"""
hil_uart.py — physical verification of the dsp_gpio driver on real hardware.

The host suite proves bit-exact register behavior against mock memory.
This harness proves the *physics*: real baud tolerance, real noise, real
wiring — the half of the contract a host cannot see.

Target setup
------------
The PIC32 Ethernet/USB Starter Kit runs the loopback test firmware
(dsp_gpio HIL build: UART2 echo at 115200 8N1, error counters exposed
through a simple text protocol). The board presents a USB-UART bridge;
this script drives it through pyserial.

Text protocol implemented by the loopback firmware:
    PING            -> PONG
    ECHO <hex...>   -> same hex bytes echoed verbatim
    ERR?            -> "ERR oerr=<n> ferr=<n> perr=<n>"
    RATE?           -> "RATE <actual_baud>" measured on-target

Usage
-----
    python hil_uart.py [--port COM7] [--baud 115200] [--quick]

Exit status is nonzero if any check fails; the script skips cleanly
(exit 0, SKIP notice) when no board is present so CI stays green
without hardware — physical runs are a developer-workstation step.
"""

import argparse
import sys
import time

try:
    import serial
    import serial.tools.list_ports
except ImportError:
    print("SKIP: pyserial not installed (pip install pyserial)")
    sys.exit(0)


def find_board_port():
    """Auto-detect the starter kit's USB-UART bridge by VID/PID or name."""
    candidates = []
    for port in serial.tools.list_ports.comports():
        desc = (port.description or "").lower()
        if "usb serial" in desc or "uart" in desc or "cp210" in desc or "ftdi" in desc:
            candidates.append(port.device)
    return candidates[0] if candidates else None


class HilResult:
    def __init__(self):
        self.checks = []

    def check(self, name, ok, detail=""):
        self.checks.append((name, ok, detail))
        status = "PASS" if ok else "FAIL"
        print(f"  [{status}] {name}" + (f" — {detail}" if detail else ""))

    @property
    def failed(self):
        return [c for c in self.checks if not c[1]]


def transact(ser, line, timeout=2.0):
    ser.reset_input_buffer()
    ser.write(line.encode("ascii") + b"\n")
    deadline = time.time() + timeout
    buf = b""
    while time.time() < deadline:
        chunk = ser.read(ser.in_waiting or 1)
        buf += chunk
        if b"\n" in buf:
            return buf.decode("ascii", errors="replace").strip()
    return buf.decode("ascii", errors="replace").strip()


def run_hil(port, baud, quick):
    print(f"HIL dsp_gpio — {port} @ {baud}")
    result = HilResult()

    try:
        ser = serial.Serial(port, baudrate=baud, timeout=0.2)
    except serial.SerialException as exc:
        print(f"FAIL: cannot open {port}: {exc}")
        return 1

    with ser:
        time.sleep(0.3)  # board reboot/settle after port open

        reply = transact(ser, "PING")
        result.check("board alive (PING/PONG)", reply == "PONG", f"got {reply!r}")
        if reply != "PONG":
            print("aborting — no loopback firmware answering")
            return 1

        # Echo integrity: single bytes across the value range.
        probes = [0x00, 0x55, 0xAA, 0xFF] if quick else list(range(0, 256, 17))
        echo_ok = True
        for value in probes:
            tx = f"{value:02X}"
            reply = transact(ser, f"ECHO {tx}")
            if reply.upper() != tx:
                echo_ok = False
                print(f"    echo mismatch: sent {tx}, got {reply!r}")
                break
        result.check(f"echo integrity ({len(probes)} probe bytes)", echo_ok)

        # Burst test: 64-byte block, checks FIFO discipline end-to-end.
        burst = "".join(f"{(i * 7 + 3) % 256:02X}" for i in range(64))
        reply = transact(ser, f"ECHO {burst}", timeout=4.0)
        result.check("64-byte burst echo", reply.upper() == burst,
                     f"{len(reply)//2} bytes returned")

        # Error counters must be zero after clean traffic.
        reply = transact(ser, "ERR?")
        clean = reply.startswith("ERR") and "oerr=0" in reply and "ferr=0" in reply
        result.check("no overruns/framing errors after clean run", clean,
                     f"got {reply!r}")

        # Physical baud accuracy: the target measures its own clock.
        reply = transact(ser, "RATE?")
        measured = None
        if reply.startswith("RATE"):
            try:
                measured = int(reply.split()[1])
            except (IndexError, ValueError):
                pass
        if measured is not None:
            err_pct = abs(measured - baud) * 100.0 / baud
            result.check(f"on-target baud within 2% ({measured} Hz, {err_pct:.2f}%)",
                         err_pct <= 2.0)
        else:
            result.check("on-target baud reported", False, f"got {reply!r}")

    total = len(result.checks)
    failures = len(result.failed)
    print(f"\n{total} checks, {failures} failures")
    return 1 if failures else 0


def main():
    parser = argparse.ArgumentParser(description="dsp_gpio HIL verification")
    parser.add_argument("--port", help="serial port (auto-detected when omitted)")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--quick", action="store_true", help="reduced probe set")
    args = parser.parse_args()

    port = args.port or find_board_port()
    if port is None:
        print("SKIP: no starter-kit serial bridge detected — board not connected")
        return 0

    return run_hil(port, args.baud, args.quick)


if __name__ == "__main__":
    sys.exit(main())

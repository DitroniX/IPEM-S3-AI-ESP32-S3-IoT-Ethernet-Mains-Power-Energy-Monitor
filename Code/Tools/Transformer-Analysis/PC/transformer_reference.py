# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Reference sources: a fixed measured voltage or read-only OWON XDM1041 SCPI.

No function/range/reset/trigger/calibration commands are sent to the DMM.
Freshness measures host query completion, not independently timed conversions.
"""
from dataclasses import dataclass
import math
import re
import time

NUMBER = re.compile(r"[+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:[Ee][+-]?\d+)?\Z")

def parse_voltage(text):
    """Accept one finite SI-volt value. Reject overload strings and SCPI lists."""
    text = text.strip()
    if not NUMBER.fullmatch(text):
        raise ValueError(f"Invalid DMM value: {text!r}")
    value = float(text)
    if not math.isfinite(value) or value < 0 or value > 600:
        raise ValueError("DMM overload, negative or unsupported voltage")
    return value

@dataclass(frozen=True)
class Reading:
    voltage: float
    acquired: float
    source: str

    def mains_value(self, now=None, max_age=1.5):
        now = time.monotonic() if now is None else now
        if not math.isfinite(self.voltage) or not 10 <= self.voltage <= 600:
            raise ValueError("Reference must be a measured mains voltage from 10 to 600 V")
        if self.source != "fixed" and not 0 <= now-self.acquired <= max_age:
            raise ValueError("Live reference is stale")
        return self.voltage

class FixedReference:
    """One user-entered DVM reading; deliberately not a nominal-voltage tracker."""
    def __init__(self, voltage):
        self.reading = Reading(float(voltage), time.monotonic(), "fixed")
        self.reading.mains_value()

    def read(self):
        return self.reading

class OwonReference:
    """Own COM62 (or an explicit port) until close; identify before measurement."""
    def __init__(self, port, serial_factory=None):
        if serial_factory is None:
            import serial
            serial_factory = serial.Serial
        self.port = serial_factory()
        self.port.port, self.port.baudrate = port, 115200
        self.port.timeout, self.port.write_timeout = .1, 1
        self.port.dtr = self.port.rts = False
        self.port.xonxoff = self.port.rtscts = self.port.dsrdtr = False
        self.identity = None
        try:
            self.port.open()
            identity = self.query("*IDN?")
            fields = identity.split(",")
            if len(fields) < 4 or fields[0].strip().upper() != "OWON" or fields[1].strip().upper() != "XDM1041":
                raise ValueError("Expected OWON XDM1041; no measurement settings changed")
            # Keep firmware/model provenance; avoid copying a device serial number into reports.
            self.identity = {"manufacturer": fields[0], "model": fields[1], "firmware": fields[3]}
        except BaseException:
            self.port.close()
            raise

    def query(self, command):
        # Reject anything except the three reviewed read-only queries.
        if command not in ("*IDN?", "FUNC?", "MEAS1?"):
            raise ValueError("Unsupported query")
        self.port.write((command+"\n").encode("ascii"))
        self.port.flush()
        data = bytearray()
        deadline = time.monotonic()+1
        while time.monotonic() < deadline and len(data) <= 256:
            byte = self.port.read(1)
            if byte == b"\n":
                return bytes(data).decode("ascii", errors="strict").strip()
            data.extend(byte)
        raise TimeoutError(f"No complete OWON reply to {command}")

    def read(self):
        # Check mode on BOTH sides: a front-panel function change during a read
        # must not pass a DC/current/resistance value to mains calibration.
        before = self.query("FUNC?").strip('"').strip().upper()
        value = parse_voltage(self.query("MEAS1?"))
        acquired = time.monotonic()
        after = self.query("FUNC?").strip('"').strip().upper()
        if before != "VOLT AC" or after != "VOLT AC":
            raise ValueError("OWON must remain in AC voltage mode")
        # The tested V4.4.0 meter does not answer CALC:FUNC?; do not guess an
        # off state or change settings. CLI requires a front-panel RUN/math-off
        # confirmation before using this source for calibration.
        return Reading(value, acquired, "OWON XDM1041")

    def close(self):
        self.port.close()

# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Run the dedicated firmware with a fixed or live OWON voltage reference.

Use --probe-owon to inspect the meter without opening the board port.
See ../README.md for physical checks and terminal differences.
"""
import argparse
import datetime
import json
import hashlib
import math
from pathlib import Path
import queue
import re
import threading
import time

from _version import VERSION
from transformer_reference import FixedReference, OwonReference

class BoardSession:
    """One reader owns the board port. A locked writer sends commands/updates."""
    def __init__(self, port, out):
        """Open the chosen board port and start the sole bounded log/response reader."""
        import serial
        self.port = serial.Serial()
        self.port.port, self.port.baudrate = port, 115200
        self.port.timeout, self.port.write_timeout = .1, 1
        self.port.dtr = self.port.rts = False
        self.port.xonxoff = self.port.rtscts = self.port.dsrdtr = False
        self.log = (out/"serial.log").open("w", encoding="utf-8")
        self.lines = queue.Queue(maxsize=8192)
        self.lock = threading.Lock()
        self.stop = threading.Event()
        self.error = None
        self.thread = None
        try:
            self.port.open()
            self.thread = threading.Thread(target=self._read, daemon=True)
            self.thread.start()
        except BaseException:
            self.port.close()
            self.log.close()
            raise

    def _read(self):
        """Decode bounded UTF-8 lines and queue responses without a competing serial reader."""
        data = bytearray()
        try:
            while not self.stop.is_set():
                chunk = self.port.read(4096)
                data.extend(chunk)
                if len(data) > 65536:
                    raise ValueError("Board line exceeds bounded receive buffer")
                while b"\n" in data:
                    raw, _, data = data.partition(b"\n")
                    line = raw.decode("utf-8", errors="strict").rstrip("\r")
                    with self.lock:
                        self.log.write(line+"\n")
                        self.log.flush()
                    self.lines.put_nowait(line)
        except BaseException as exc:
            self.error = exc

    def send(self, command):
        """Write one ASCII protocol command under the same lock used for log output."""
        with self.lock:
            self.port.write((command+"\n").encode("ascii"))
            self.port.flush()

    def command(self, command, reference_feed=None, timeout=15):
        # Drain already completed responses before starting the next request.
        """Wait for this command completion; abort on timeout or a failed live reference."""
        while not self.lines.empty():
            self.lines.get_nowait()
        self.send(command)
        name = command.split()[0]
        marker = "TC_DONE,"+name+","
        end = time.monotonic()+timeout
        while time.monotonic() < end:
            if self.error:
                raise RuntimeError("Board serial reader failed") from self.error
            if reference_feed and reference_feed.error:
                self.send("abort")
                raise RuntimeError("Live DMM reference stopped; requested calibration abort") from reference_feed.error
            try:
                line = self.lines.get(timeout=.1)
            except queue.Empty:
                continue
            if line.startswith("TC_") and not line.startswith("TC_REF,"):
                print(line, flush=True)
            if line.startswith(marker):
                if line != marker+"PASS":
                    raise RuntimeError(f"Board rejected/failed {command}; see serial.log")
                return
        self.send("abort")
        raise TimeoutError(f"No completion marker for {command}; requested abort")

    def close(self):
        """Stop the reader, close the port and flush the private run log."""
        self.stop.set()
        if self.thread:
            self.thread.join(timeout=2)
        self.port.close()
        self.log.close()

class ReferenceFeed:
    """Poll the OWON while the board averages; never repeat an old sample."""
    def __init__(self, source, board, out):
        """Keep reference sampling and its timestamped evidence independent of board commands."""
        self.source, self.board = source, board
        self.stop = threading.Event()
        self.error = None
        self.ready = threading.Event()
        self.records = []
        self.out = out
        self.thread = threading.Thread(target=self._run, daemon=True)

    def _run(self):
        """Acquire fresh meter responses and feed volts while the firmware averages."""
        try:
            while not self.stop.is_set():
                reading = self.source.read()
                value = reading.mains_value()
                self.records.append({"time_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
                                     "voltage_V": value, "acquired_monotonic": reading.acquired})
                self.board.send(f"reference_live {value:.9g}")
                self.ready.set()
                self.stop.wait(.4)
        except BaseException as exc:
            self.error = exc
            self.ready.set()

    def start(self):
        """Require an initial valid update before allowing the averaging workflow to proceed."""
        self.thread.start()
        if not self.ready.wait(5) or self.error:
            raise RuntimeError("No valid live mains reference") from self.error

    def close(self):
        """Stop reference acquisition and write only the readings actually obtained."""
        self.stop.set()
        if self.thread.ident:
            self.thread.join(timeout=5)
        (self.out/"reference.json").write_text(json.dumps(self.records, indent=2), encoding="utf-8")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", action="version", version=VERSION)
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument("--reference", type=float, help="Actual measured mains RMS voltage, fixed for this run")
    source.add_argument("--owon-port", help="Live OWON XDM1041 port, e.g. COM62")
    parser.add_argument("--probe-owon", action="store_true", help="Read DMM only; no board access")
    parser.add_argument("--port", default="COM11", help="Board serial port; check your own port")
    parser.add_argument("--name", default="transformer", help="Unique transformer/run identifier")
    parser.add_argument("--adc-max-mv", type=float, help="Independently checked worst-case ADC differential mVrms at maximum mains")
    parser.add_argument("--max-mains", type=float, help="Highest mains RMS voltage considered in this comparison")
    parser.add_argument("--frequency", type=int, choices=[50,60], default=50)
    parser.add_argument("--channels",choices=["V1","shared3"],default="shared3",help="V1 for AC1-only with sharing links removed; shared3 for linked V1/V2/V3")
    parser.add_argument("--voltage-pga",type=int,choices=[1,2,4],default=1,help="Explicit voltage PGA; start at 1x and validate physical range before higher gain")
    parser.add_argument("--secondary-v",type=float,help="Measured secondary RMS voltage for provenance")
    parser.add_argument("--secondary-test-ceiling-v",type=float,help="Proposed secondary test ceiling, not a validated board rating")
    parser.add_argument("--hardware-checked", action="store_true", help="Confirm JP9 removed, PM0/PM1 High and physical input/peak/pin limits checked")
    parser.add_argument("--dmm-normal-reading-confirmed", action="store_true", help="OWON front panel: RUN enabled, REL/math/dB/statistics off; state cannot be queried on tested firmware")
    parser.add_argument("--calibrate", action="store_true", help="Perform bounded UgainA adjustment after waveform/headroom checks")
    parser.add_argument("--out", type=Path, default=Path("transformer_capture"))
    args = parser.parse_args()
    if args.probe_owon and not args.owon_port:
        parser.error("--probe-owon requires --owon-port")
    if args.owon_port and args.owon_port.casefold() == args.port.casefold() and not args.probe_owon:
        parser.error("DMM and board must use different ports")
    if not args.probe_owon:
        if args.owon_port and not args.dmm_normal_reading_confirmed:
            parser.error("Confirm OWON front-panel RUN and normal unmodified voltage with --dmm-normal-reading-confirmed")
        if not re.fullmatch(r"[A-Za-z0-9 _-]{1,48}", args.name) or not args.name.strip():
            parser.error("Use 1..48 letters/digits/spaces/underscore/hyphen for --name")
        if not args.hardware_checked or args.adc_max_mv is None or args.max_mains is None:
            parser.error("Require --hardware-checked, --adc-max-mv and --max-mains; see guide")
        if not math.isfinite(args.adc_max_mv) or not 0 < args.adc_max_mv <= 576/args.voltage_pga:
            parser.error("Declared ADC RMS exceeds the 20% reserve for the selected PGA (576/PGA mV)")
        if not math.isfinite(args.max_mains) or not 10 <= args.max_mains <= 600:
            parser.error("--max-mains must be 10..600 V")
        if args.owon_port and args.port.casefold() == args.owon_port.casefold():
            parser.error("Board and DMM ports must differ")
    # Preserve previous evidence rather than silently overwriting a comparison.
    args.out.mkdir(parents=True, exist_ok=False)
    source = None
    board = None
    feed = None
    success = False
    summary = {"tool_version":VERSION, "name":args.name, "calibration_requested":args.calibrate,
               "hardware_test_status":"run in progress", "arguments":{k:str(v) if isinstance(v,Path) else v for k,v in vars(args).items()}}
    summary["capture_pc_source_sha256"]={name:hashlib.sha256(Path(__file__).with_name(name).read_bytes()).hexdigest()
      for name in ["transformer_compare.py","transformer_reference.py","transformer_record.py"]}
    try:
        source = OwonReference(args.owon_port) if args.owon_port else FixedReference(args.reference)
        if args.owon_port:
            summary["dmm"] = source.identity
        if args.probe_owon:
            readings=[]
            for _ in range(5):
                reading=source.read()
                readings.append({"voltage_V":reading.voltage,"acquired_monotonic":reading.acquired})
                print(f"OWON AC voltage: {reading.voltage:.7g} V",flush=True)
                time.sleep(.4)
            (args.out/"reference.json").write_text(json.dumps(readings,indent=2),encoding="utf-8")
            success=True
            return
        # Validate the live reference BEFORE configuring/opening the board.
        first=source.read()
        value=first.mains_value()
        if value > args.max_mains:
            raise ValueError("Present reference exceeds the declared maximum mains voltage")
        board=BoardSession(args.port,args.out)
        board.command("version")
        board.command("rw")
        board.command("registers")
        board.command(f"profile {args.name.replace(' ', '_')}")
        board.command(f"channels {args.channels}")
        board.command(f"pga {args.voltage_pga}")
        board.command(f"input_checked {args.adc_max_mv:.9g}")
        board.command(f"maxline {args.max_mains:.9g}")
        board.command(f"prepare {args.frequency}")
        board.command("registers")
        board.command("arm_removed")
        if args.owon_port:
            feed=ReferenceFeed(source,board,args.out)
            feed.start()
        else:
            board.command(f"reference {value:.9g}")
            (args.out/"reference.json").write_text(json.dumps({"source":"fixed","voltage_V":value},indent=2),encoding="utf-8")
        board.command("check",feed)
        board.command("wave",feed)
        save_waveform(args.out,"before_")
        if args.calibrate:
            board.command("calibrate",feed,timeout=35)
            # Re-capture after convergence: retain the final waveform at a fresh
            # reference value, rather than scaling the earlier check silently.
            board.command("check",feed)
        board.command("report",feed)
        board.command("registers",feed)
        board.command("wave",feed)
        write_waveforms(args.out)
        success=True
    except BaseException as exc:
        summary["error"]=f"{type(exc).__name__}: {exc}"
        if board:
            # Stop the producer first. Then request cooperative gain rollback and
            # full pre-prepare configuration restoration before releasing COM.
            if feed:
                feed.close();feed=None
            try:
                board.command("abort",timeout=5)
                board.command("restore",timeout=8)
                board.command("registers",timeout=5)
                save_registers(args.out)
                summary["error_restoration"]="acknowledged"
            except BaseException as restore_error:
                summary["error_restoration"]=str(restore_error)
                print("RESTORATION NOT CONFIRMED: retain log and reboot before reuse",flush=True)
        raise
    finally:
        if feed:
            feed.close()
        if board:
            board.close()
        if isinstance(source,OwonReference):
            source.close()
        summary["success"]=success
        summary["hardware_test_status"]="completed" if success else "failed or interrupted"
        (args.out/"run.json").write_text(json.dumps(summary,indent=2),encoding="utf-8")
        if (args.out/"registers.json").exists():
            from transformer_record import record_settings
            record_settings(args.out)
    if success and not args.probe_owon:
        print("Saved raw waveform, reference history and calibration log. Gains remain volatile on the board.",flush=True)

def save_waveform(out,prefix=""):
    # Reuse the existing tested parser before marking the run successful.
    """Parse one complete preview into CSV using nominal 8 kHz timing and raw sample counts."""
    import serial_waveform
    import csv
    metadata,rows=serial_waveform.extract((out/"serial.log").read_text(encoding="utf-8"))
    with (out/(prefix+"waveforms.csv")).open("w",newline="",encoding="utf-8") as handle:
        writer=csv.writer(handle);writer.writerow(["sample","nominal_seconds",*metadata["channels"]])
        for row in rows:writer.writerow([row[0],row[0]/8000,*row[1:]])
    (out/(prefix+"waveform_metadata.json")).write_text(json.dumps(metadata,indent=2),encoding="utf-8")
def write_waveforms(out):
    """Save the final preview and its actual register readbacks together."""
    save_waveform(out)
    save_registers(out)

def save_registers(out):
    """Extract complete register snapshots; never invent a missing or partial readback."""
    import csv
    snapshots=[];current={}
    for line in (out/"serial.log").read_text(encoding="utf-8").splitlines():
        if line.startswith("TC_REGISTER,"):
            _,address,name,reset,value=line.split(",")
            current[name]={"address":address,"power_on_default":reset,"value":value}
        if line=="TC_DONE,registers,PASS":
            snapshots.append(current);current={}
    if not snapshots:
        raise ValueError("No complete register snapshot")
    (out/"registers.json").write_text(json.dumps(snapshots,indent=2),encoding="utf-8")
    with (out/"registers.csv").open("w",newline="",encoding="utf-8") as handle:
        writer=csv.writer(handle)
        stages=["before_prepare"]+[f"readback_{n+1}" for n in range(1,len(snapshots)-1)]
        if len(snapshots)>1:stages.append("last_readback")
        writer.writerow(["register","address","power_on_default",*stages])
        for name,row in snapshots[0].items():
            writer.writerow([name,row["address"],row["power_on_default"],*[snapshot[name]["value"] for snapshot in snapshots]])

if __name__ == "__main__":
    main()

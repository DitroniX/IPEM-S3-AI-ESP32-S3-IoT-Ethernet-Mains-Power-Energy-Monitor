"""DitroniX SPI/DMA/microSD logger companion 0.1.0-dev.3.

Use an installed logger, not arbitrary firmware. This tool sends logging commands,
saves serial evidence and optionally downloads the last verified buffered CSV.
It never flashes firmware, formats the card or deletes files. DitroniX.net
"""
import argparse
import csv
import io
import json
from pathlib import Path
import time
import serial

VERSION="0.1.0-dev.3"

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--port",required=True)
    p.add_argument("--mode",choices=["spi","both"],default="both")
    p.add_argument("--cycles",type=int,default=1,choices=range(1,101))
    p.add_argument("--ack-jp9-removed",action="store_true")
    p.add_argument("--output",type=Path,required=True,help="A new PC output directory")
    args=p.parse_args()
    if args.mode=="both" and not args.ack_jp9_removed:p.error("Confirm physical JP9 removal with --ack-jp9-removed")
    args.output.mkdir(parents=True,exist_ok=False)
    port=serial.Serial();port.port=args.port;port.baudrate=115200;port.timeout=.2
    port.dtr=False;port.rts=False;port.open()
    transcript=[];results=[]
    def command(text,end,timeout=30):
        transcript.append("> "+text);port.write((text+"\n").encode("ascii"));port.flush()
        lines=[];deadline=time.monotonic()+timeout
        while time.monotonic()<deadline:
            line=port.readline().decode("utf-8",errors="replace").strip()
            if not line:continue
            transcript.append(line);lines.append(line)
            if line.startswith(("FAULT,","REFUSED,")):raise RuntimeError(line)
            if end(line):return lines
        raise TimeoutError("No completed response to "+text)
    try:
        command("version",lambda s:s==VERSION)
        status=command("status",lambda s:s.startswith("STATUS,"))
        if not any("ready=1" in s and "fault=0" in s for s in status):
            raise RuntimeError("SD startup/meter readiness has not passed. Review the boot output and cold-start instructions.")
        if args.mode=="both":command("arm_removed",lambda s:s.startswith("ARMED,"))
        for cycle in range(1,args.cycles+1):
            lines=command("log "+args.mode,lambda s:s.startswith("LOG_DONE,"))
            final=next(s for s in lines if s.startswith("LOG_DONE,"))
            result={"cycle":cycle,"mode":args.mode,"lines":lines}
            results.append(result)
            (args.output/"results.json").write_text(json.dumps(results,indent=2)+"\n",encoding="utf-8")
            print(final,flush=True)
            if ",ok=1," not in final:raise RuntimeError("Storage or restoration failed; no formatting attempted")
            if args.mode=="both" and ",raw_valid=1" not in final:
                raise RuntimeError("DMA rejected: inspect INFO.TXT/REJECT.BIN, not a valid waveform")
        if args.mode=="both":
            lines=command("export",lambda s:s=="WAVE_END",timeout=45)
            start=next(i for i,s in enumerate(lines) if s.startswith("accepted_frame,"))
            text="\n".join(lines[start:-1])+"\n"
            rows=list(csv.DictReader(io.StringIO(text)))
            for n,row in enumerate(rows):
                if int(row["accepted_frame"])!=n or int(row["nominal_offset_us"])!=n*125:
                    raise RuntimeError("Buffered export index/time format mismatch")
            (args.output/"wave.csv").write_text(text,encoding="utf-8")
            print("Buffered export saved:",len(rows),"frames. This is not continuous USB streaming.")
    finally:
        port.close()
        (args.output/"serial.log").write_text("\n".join(transcript)+"\n",encoding="utf-8")

if __name__=="__main__":main()

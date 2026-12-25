# Dave Williams, DitroniX 2019-2026 (ditronix.net)
# IPEM S3-AI | ESP32-S3 | ATM90E36A | SPI / DMA waveform examples
# Example suite version: 0.1.0-wip.1
# Development example: verify hardware, timing and calibration before use.
# Website: https://ditronix.net
# Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
# DMA source: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code/DMA
# DMA basics: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
# Examples: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples
# Home Assistant / ESPHome: https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI
# Repository licence and notices apply; supplied AS IS.

"""Host tests only. No physical hardware or real DMA readings."""
import csv, pathlib, socket, struct, tempfile, threading, time, unittest
from receive import HEADER, packet, decode, listen
# Software-only checks for the shared binary format and UDP file-writing path.
# Loopback packets are synthetic and do not validate Ethernet hardware or DMA.
class ProtocolTests(unittest.TestCase):
    # Build one signed I1/V1 sample group with optional 32-bit padding. Header
    # fields deliberately use the exact same order as the firmware IPD1 header.
    def make(self,width=4,seq=0):
        raw=(-123456).to_bytes(3,'big',signed=True)+(b'\0' if width==4 else b'')+(654321).to_bytes(3,'big',signed=True)+(b'\0' if width==4 else b'')
        return HEADER.pack(b'IPD1',1,0,0x30,width,1,len(raw),99,seq,seq,1234)+raw
    # Check signed sample decoding and the exact packed header size.
    def test_32(self):
        kind,mask,width,frames,run,seq,first,us,raw=packet(self.make())
        self.assertEqual(list(decode(raw,mask,width)),[{'I1':-123456,'V1':654321}])
        self.assertEqual(HEADER.size,32)
    # Packed 24-bit slots carry the same signed sample precision without padding.
    def test_24(self):
        *_,raw=packet(self.make(3))
        self.assertEqual(list(decode(raw,0x30,3))[0]['I1'],-123456)
    # Malformed length and nonzero padding must be rejected, not plotted as data.
    def test_corrupt(self):
        with self.assertRaises(ValueError):packet(self.make()[:-1])
        bad=bytearray(self.make());bad[-1]=1
        with self.assertRaises(ValueError):list(decode(packet(bad)[-1],0x30,4))
    # Send ordinals 0, 1, 3 to a temporary localhost listener, then verify CSV
    # contents and an observable sequence gap. This deliberately avoids hardware.
    def test_udp_loopback(self):
        with tempfile.TemporaryDirectory() as tmp:
            with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as probe:
                probe.bind(('127.0.0.1',0));port=probe.getsockname()[1]
            dst=pathlib.Path(tmp)/'capture'
            th=threading.Thread(target=listen,args=(dst,port,1.0,'127.0.0.1'));th.start();time.sleep(.2)
            with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as s:
                for seq in (0,1,3):s.sendto(self.make(seq=seq),('127.0.0.1',port))
            th.join(3)
            self.assertFalse(th.is_alive())
            with (dst/'packets.csv').open(encoding='utf-8',newline='') as f:r=list(csv.DictReader(f))
            self.assertEqual(len(r),3);self.assertEqual(r[-1]['seq_delta'],'2')
            with (dst/'waveforms.csv').open(encoding='utf-8',newline='') as f:r=list(csv.DictReader(f))
            self.assertEqual(r[-1]['V1'],'654321')
if __name__=='__main__':unittest.main()

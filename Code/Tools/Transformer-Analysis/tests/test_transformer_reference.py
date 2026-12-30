# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Reference validation and host protocol tests; no physical devices opened."""
import json
from pathlib import Path
import queue
import tempfile
import types
import unittest
from unittest.mock import patch

from transformer_reference import FixedReference, OwonReference, Reading, parse_voltage
from transformer_compare import BoardSession, main, write_waveforms

class FakePort:
    def __init__(self, mode='"VOLT AC"', value='2.407843E+02', identity='OWON,XDM1041,PRIVATE,V4.4.0,3'):
        self.mode=mode;self.value=value;self.identity=identity
        self.buffer=bytearray();self.commands=[];self.closed=False
    def open(self):pass
    def close(self):self.closed=True
    def flush(self):pass
    def write(self,data):
        command=data.decode().strip();self.commands.append(command)
        response={'*IDN?':self.identity,'FUNC?':self.mode,'MEAS1?':self.value}[command]
        self.buffer.extend((response+'\r\n').encode())
    def read(self,n):
        value=bytes(self.buffer[:n]);del self.buffer[:n];return value

class ReferenceTests(unittest.TestCase):
    def test_supported_query_values(self):
        port=FakePort();source=OwonReference('COM62',lambda:port)
        self.assertAlmostEqual(source.read().voltage,240.7843)
        self.assertNotIn('PRIVATE',str(source.identity))
        self.assertEqual(port.commands,['*IDN?','FUNC?','MEAS1?','FUNC?'])
        source.close();self.assertTrue(port.closed)
    def test_wrong_mode(self):
        for mode in ['"VOLT"','"CURR AC"','"RES"']:
            source=OwonReference('fake',lambda:FakePort(mode=mode))
            with self.assertRaises(ValueError):source.read()
    def test_changed_mode(self):
        source=OwonReference('fake',lambda:FakePort())
        with patch.object(source,'query',side_effect=['"VOLT AC"','240','"VOLT"']):
            with self.assertRaises(ValueError):source.read()
    def test_wrong_instrument_closes(self):
        port=FakePort(identity='OTHER,DEVICE,PRIVATE,V1')
        with self.assertRaises(ValueError):OwonReference('fake',lambda:port)
        self.assertTrue(port.closed)
    def test_overload_and_malformed(self):
        for text in ['OL','9.9E37','nan','inf','240,50','-1','240 V','']:
            with self.assertRaises(ValueError):parse_voltage(text)
    def test_fixed(self):
        self.assertEqual(FixedReference(240).read().mains_value(),240)
        for value in [0,.408,601,float('nan')]:
            with self.assertRaises(ValueError):FixedReference(value)
    def test_live_age(self):
        r=Reading(240,10,'OWON XDM1041')
        self.assertEqual(r.mains_value(now=11),240)
        for now in [9,12]:
            with self.assertRaises(ValueError):r.mains_value(now=now)
    def test_query_whitelist(self):
        source=OwonReference('fake',lambda:FakePort())
        with self.assertRaises(ValueError):source.query('*RST')
    def test_reference_failure_requests_abort(self):
        board=BoardSession.__new__(BoardSession)
        board.lines=queue.Queue();board.error=None;sent=[];board.send=sent.append
        with self.assertRaises(RuntimeError):board.command('calibrate',types.SimpleNamespace(error=ValueError('DMM disconnected')))
        self.assertEqual(sent,['calibrate','abort'])
    def test_low_live_voltage_never_opens_board(self):
        with tempfile.TemporaryDirectory() as root:
            args=['tool','--owon-port','COM62','--port','COM11','--hardware-checked',
                  '--dmm-normal-reading-confirmed','--adc-max-mv','220','--max-mains','264','--out',str(Path(root)/'run')]
            with patch('sys.argv',args),patch('serial.Serial',new=lambda:FakePort(value='.4')),patch('transformer_compare.BoardSession') as board:
                with self.assertRaises(ValueError):main()
                board.assert_not_called()
            report=json.loads((Path(root)/'run/run.json').read_text(encoding='utf-8'))
            self.assertFalse(report['success'])
    def test_actual_firmware_protocol(self):
        fixture=Path(__file__).with_name('native-protocol.log')
        if not fixture.exists():fixture=Path(__file__).with_name('fixtures')/'native-protocol.log'
        if not fixture.exists():self.skipTest('Run native controller test to create protocol fixture')
        with tempfile.TemporaryDirectory() as root:
            out=Path(root);(out/'serial.log').write_text(fixture.read_text(encoding='utf-8'),encoding='utf-8')
            write_waveforms(out)
            data=json.loads((out/'waveform_metadata.json').read_text(encoding='utf-8'))
            self.assertEqual(data['channels'],['V1','V2','V3']);self.assertEqual(data['frames'],1600)
            snapshots=json.loads((out/'registers.json').read_text(encoding='utf-8'))
            self.assertEqual(snapshots[-1]['UgainC']['value'],'0x9470') # 38000
    def test_incomplete_waveform_rejected(self):
        with tempfile.TemporaryDirectory() as root:
            out=Path(root);(out/'serial.log').write_text('WAVE_BEGIN,21,4,1600,8000\n',encoding='utf-8')
            with self.assertRaises(ValueError):write_waveforms(out)

    def test_early_setup_failure_has_no_reference_readings(self):
        from transformer_record import record_settings
        with tempfile.TemporaryDirectory() as root:
            folder=Path(root)
            snapshot={'MMode1':{'value':'0x0000'}}
            snapshot.update({name:{'value':'0xCE40','power_on_default':'0xCE40'} for name in ['UgainA','UgainB','UgainC']})
            (folder/'run.json').write_text(json.dumps({'name':'test','tool_version':'test','arguments':{},'success':False,'calibration_requested':True}),encoding='utf-8')
            (folder/'registers.json').write_text(json.dumps([snapshot]),encoding='utf-8')
            (folder/'serial.log').write_text('TC_DONE,profile,FAIL\n',encoding='utf-8')
            result=record_settings(folder)
            self.assertFalse(result['run_success'])
            self.assertEqual(result['reference_statistics_V']['readings'],0)
            self.assertIsNone(result['reference_statistics_V']['mean'])

if __name__=='__main__':unittest.main()

# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# Transformer Analysis utility 0.1.7-dev.1 | see LICENSE.
"""Verify restoration evidence checks with a fake board; never opens serial ports."""
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import restore_settings


class RestoreTests(unittest.TestCase):
    def run_case(self, mismatch=False):
        """Record exact command order and enforce closure even on readback mismatch."""
        with tempfile.TemporaryDirectory() as root:
            root=Path(root);run=root/'capture';run.mkdir();out=root/'restore'
            original={name:{'value':'0x0000'} for name in ['MMode1','UgainA','UgainB','UgainC','CS3']}
            (run/'registers.json').write_text(json.dumps([original]),encoding='utf-8')
            commands=[];closed=[]
            class FakeBoard:
                def __init__(self,port,folder):self.folder=folder
                def command(self,text,timeout=8):commands.append(text)
                def close(self):closed.append(True)
            def save(folder):
                actual={k:dict(v) for k,v in original.items()}
                if mismatch:actual['UgainA']['value']='0xFFFF'
                (folder/'registers.json').write_text(json.dumps([actual]),encoding='utf-8')
            with patch.object(restore_settings,'BoardSession',FakeBoard),patch.object(restore_settings,'save_registers',save):
                args=['--port','FAKE','--run',str(run),'--out',str(out)]
                if mismatch:
                    with self.assertRaises(RuntimeError):restore_settings.main(args)
                else:restore_settings.main(args)
            self.assertEqual(commands,['version','restore','registers','rw'])
            self.assertEqual(closed,[True])
            result=json.loads((out/'restoration.json').read_text(encoding='utf-8'))
            self.assertEqual(result['restored_and_verified'],not mismatch)

    def test_matching_snapshot(self):self.run_case()
    def test_mismatch_is_not_success(self):self.run_case(True)
    def test_missing_snapshot_never_opens_board(self):
        with tempfile.TemporaryDirectory() as root,patch.object(restore_settings,'BoardSession') as board:
            with self.assertRaises(FileNotFoundError):
                restore_settings.main(['--port','FAKE','--run',root,'--out',str(Path(root)/'out')])
            board.assert_not_called()


if __name__=='__main__':unittest.main()

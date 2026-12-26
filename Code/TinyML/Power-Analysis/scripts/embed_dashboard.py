# Dave Williams, DitroniX | https://ditronix.net
"""Embed the editable dashboard in firmware flash. Run after changing the HTML."""
from pathlib import Path
root=Path(__file__).resolve().parents[1]
html=(root/'web/dashboard.html').read_text(encoding='utf-8')
assert ')IPEM_DASH"' not in html
(root/'include/dashboard_html.h').write_text(
    '/* Generated from web/dashboard.html by scripts/embed_dashboard.py. DitroniX.net */\n'
    '#pragma once\n#include <pgmspace.h>\n'
    'const char DASHBOARD_HTML[] PROGMEM=R"IPEM_DASH('+html+')IPEM_DASH";\n',encoding='utf-8')

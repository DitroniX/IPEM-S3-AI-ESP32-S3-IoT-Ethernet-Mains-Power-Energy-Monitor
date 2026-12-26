# DitroniX text and graphic publication rules

Recorded 25 December 2026 after a UTF-8/Windows-1252 copy error damaged punctuation in published DMA pages.

- Read and write documentation, code comments, configuration and generated HTML explicitly as UTF-8. In Python, specify `encoding="utf-8"` on every text read/write. Do not rely on the Windows locale default.
- In PowerShell, specify UTF-8 for text file reads/writes. Pass UTF-8 console encoding to Python subprocesses when needed.
- Never decode UTF-8 bytes as Windows-1252 and then save the result as UTF-8. Preserve the intended Unicode characters; plain ASCII pin labels such as `1-2` are also acceptable.
- Before publishing, scan all changed text and generated HTML for decoding damage. The DMA `validation/check_text_encoding.py` helper detects common damaged punctuation and replacement characters. Fix source files before regenerating output.
- Check rendered page titles, navigation separators, pin numbers and mathematical symbols after deployment. Source-only checks are insufficient.
- Treat text-encoding damage as a publication defect and correct every affected copy, including code READMEs and cross-referenced repositories.
- Visio is the editable master for the board setup guides. Export first, then apply the established outside-corner mask.
- Text in graphics must remain legible in light and dark page themes. Keep title/footer/table text inside a solid contrast panel; do not let the outside mask remove its background. Inspect the final masked PNG against both backgrounds.

- Use the DitroniX standard yellow with a black outline for board-photo arrows and highlight boxes. Keep leader lines clear of labels and show the same treatment consistently across guides.


## Readable code comments

- Use `/* ... */` blocks for multi-line C/C++ explanations. Keep short local notes as `//` comments. Preserve the explanation and avoid commenting every code line.
- Use the appropriate form for other languages: Python docstrings for longer explanations and grouped `#` comments where required by YAML/configuration syntax.
- Every revised document includes the exact footer text DitroniX.net. Print/PDF output repeats it at bottom left on every page, with page numbering at bottom right.

DitroniX.net

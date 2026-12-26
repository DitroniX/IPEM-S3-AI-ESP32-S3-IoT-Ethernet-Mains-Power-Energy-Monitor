# TinyML Power Analysis illustration prompt

Created with the built-in image-generation tool. This is a conceptual overview using rounded values from the actual demonstration, not a wiring diagram or a photograph.

## Generation prompt

```text
Create a polished, friendly, highly legible educational infographic for DitroniX documentation, as a companion to a beginner TinyML guide. This image explains a REAL demonstrated example, not an electrical wiring diagram. Landscape approximately 1600x1100, solid white background behind every label, dark navy type, restrained blue and purple rounded panels. Spacious layout, large sans-serif text, all arrows yellow filled with a clear black outline. Do not invent a physical PCB layout; draw generic labelled chips, a computer, OLED and browser window. No copyrighted fictional characters or franchise artwork.

Exact heading: "From meter readings to a local TinyML result"

Upper narrow panel, labelled "On the computer — prepare the model":
A computer with labelled files "Idle recordings" and "Running recordings" -> "Train + check" -> a model file labelled "796-byte model". Arrow from that file down into the IPEM S3-AI model stage. Show this as preparation, not a computer required during live inference.

Main broad panel, labelled "On the IPEM S3-AI — run locally":
Left a generic chip labelled "ATM90E36A (E36)" with two input labels "Voltage" and "Current". Next arrow labelled "SPI: RMS readings", NOT DMA or raw waveform capture. Next block "8 readings / about 4 seconds" with a simple small sequence of eight dots. Next block "3 features" with three large lines "Mean voltage", "Mean current", "Current variation". Next block a generic ESP32-S3 chip or model box labelled "Run TinyML model" with the sublabel "On the IPEM S3-AI". Arrange these in a readable left-to-right path inside the main panel, with the model file arrow entering only the run-model block.

Outputs at lower right or across bottom, branching FROM the run-model block: an OLED drawing labelled "Optional OLED", a browser drawing labelled "Ethernet web page", and a small terminal labelled "USB serial". Each screen should clearly show the word "Running". On the OLED and browser, also show the same rounded measured example "240.1 V" and "1.36 A". These are measured values, while Running is the model-based interpretation. Do not show confidence percentages, a sine prediction, or an error number.

Include a compact caption near outputs: "Measurements + predicted state"
Include a bottom statement in a solid contrast panel: "Inference stays on the IPEM S3-AI. No cloud is needed."
Bottom-left footer exact text "DitroniX.net".

Keep EVERY label inside the canvas. Avoid tiny dense text, crossing arrows, shadowy text, decorative wiring, faux precision, large-language-model claims, online-training claims or simultaneous DMA claims. The image should make clear that training happens on a computer and the prepared model runs on the board.
```

## Final correction

```text
Replace the illustrated browser address with 'Local Ethernet page'; preserve all other content, layout and styling.
```

DitroniX.net

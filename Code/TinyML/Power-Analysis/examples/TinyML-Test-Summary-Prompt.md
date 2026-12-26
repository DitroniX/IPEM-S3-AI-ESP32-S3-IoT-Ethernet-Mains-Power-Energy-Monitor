# TinyML test summary illustration prompt

Created with the built-in image-generation tool. This is an educational illustration, not a photograph or a wiring diagram.

## Initial prompt

```text
Create a friendly, precise educational roadmap infographic for a DitroniX roundup guide titled "So Long, and Thanks for All the TinyML Fish". This is a new unique image for the summary page, not a variation of a dataflow diagram. Exact image heading: "From first boot to a live TinyML result". Landscape about 1600x1100, solid white background behind every word, large clean navy sans-serif type, restrained pale blue/purple rounded cards. Use yellow arrows with black outlines. Keep all content within generous canvas margins and readable in print or dark/light website themes. Use small generic hardware/computer/display illustrations; do not imitate copyrighted fictional characters, logos or book-cover artwork.

Show a very clear numbered sequence of six cards in two rows, with noncrossing arrows:
1 "Bring up the board" — generic USB microcontroller icon, short caption "Verify the hardware".
2 "Understand TinyML" — small sine-curve/model icon, caption "Run a known example".
3 "Read the E36" — meter chip with V and A symbols, caption "Check measurements + scaling".
4 "Record and train" — computer and two labelled example files Idle / Running, caption "Keep evaluation data separate".
5 "Run on the board" — ESP32-S3 model-chip icon, caption "Verify Idle and Running".
6 "Show and share" — OLED, browser and small data-file icons, caption "OLED + Ethernet + recorded evidence".

Arrange steps 1,2,3 across the top left-to-right and 4,5,6 across the bottom left-to-right. The arrow from 3 to 4 may go around the outer right/bottom edge or use an unmistakable numbered transition, but do not cross other arrows or labels.

Across the bottom, a compact results strip with two equal badges:
"Bench model: 18/18 evaluation windows"
"Current threshold: 18/18 evaluation windows"
Below that, clearly readable qualifier: "One known resistor load. These results do not prove general appliance recognition."
Do not label these results as universal accuracy or confidence.
Footer exact text at bottom left: "DitroniX.net".

The infographic should convey what has actually been achieved: hardware checks, introductory sine inference, real E36 RMS data, labelled training/evaluation, real local inference, and matching display/web output. No cloud dependency, no unproved DMA waveform model, no LLM or automated protection claims. Do not include mains-wiring instructions or circuit schematics.
```

## Final edit prompt

```text
Edit the FIRST image, the six-panel TinyML journey infographic. The SECOND image is ONLY a visual reference for the actual IPEM board. Make two precise changes. (1) In panel 1, replace the generic small USB microcontroller board icon with a simple flat illustrated IPEM S3-AI board inspired by the LOWER PCB in the reference photograph. Do not include the large separate blue OLED panel. Recognisable main features only: dark blue/black rectangular board, silver Ethernet socket on the left, orange terminal block at lower left, grey terminal strip on the right with green ends, small silver ESP32 shield near the upper middle, and two simple rows of black headers. No pin labels, no tiny component lettering, no detailed schematic, no photorealistic replacement. Give the board icon a clear tiny label 'IPEM S3-AI'. Keep its size comfortably inside panel 1 with the original heading and caption. (2) Replace the footer sentence with exactly: 'One known resistive load. These results do not prove general appliance recognition.' No resistor count or part number in the footer. Preserve every other panel, number, caption, arrow, result badge, colour, title and the DitroniX.net footer. Keep the whole image uncropped and all text legible.
```

DitroniX.net

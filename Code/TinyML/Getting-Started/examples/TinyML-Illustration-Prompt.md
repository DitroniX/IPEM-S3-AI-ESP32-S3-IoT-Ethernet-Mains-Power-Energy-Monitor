# TinyML illustration prompt

Created with the built-in image-generation tool for the beginner guide. The illustration uses rounded values from the demonstrated mathematical example.

```text
Use case: scientific-educational infographic illustration for a beginner's guide called The Hitchhiker's Guide to TinyML. Create one polished, friendly, exceptionally legible educational illustration showing how THIS REAL introductory ESP32-S3 TinyML example works. This is an illustrated workflow, with small computer/model-file/microcontroller/display drawings, not a screenshot, not a circuit wiring diagram, and not a photograph.

Use a spacious landscape canvas about 1600 by 1100 pixels. Solid white background/card behind ALL text so it is readable on a dark or light web page. Dark navy text; restrained blue/purple panels. All flow arrows must be yellow filled with a clear black outline, DitroniX's documentation standard. Large clean sans-serif type, minimal words, no tiny labels, generous margins, no clipped content. Do not invent a branded board layout; a generic chip marked ESP32-S3 is sufficient.

Title at top: "What this TinyML example does"

Upper panel, clearly separate from the board panel:
Heading: "1. Training on a computer — already done"
A small computer beside example pairs:
"Angle → sine"
"1.57 → 1.00"
"4.71 → -1.00"
A rightwards yellow/black arrow to a document icon labelled:
"Trained model"
"model.h"
Show that this model is transferred down into the ESP32-S3 panel, not trained on the board.

Lower large panel:
Heading: "2. Inference on the ESP32-S3"
A clear left-to-right path:
Input card: "Typed input" and "predict 1.57"
Arrow to chip/model card: "Run trained model"
Arrow to prediction card: "Prediction ≈ 1.042"

A separate branch FROM THE INPUT, below that main path, goes to a small maths card labelled:
"Maths reference"
"sin(x) ≈ 1.000"
It must not look like sin() creates the model prediction: the model and maths reference are independent routes.

Arrows from the prediction and reference feed a comparison card:
"Difference ≈ 0.042"
"Comparison value, not a fault"

Then point to a simple terminal and small OLED illustration with a common label:
"Display the result"
"USB serial / optional OLED"

Bottom note inside a solid light panel, readable:
"This lesson uses a typed number, not voltage or current."
"ATM90E36A and DMA are not used."

Footer bottom left, inside the white background: "DitroniX.net"

Accuracy constraints: this is a scalar sine-approximation demonstration using a pre-trained model. Do not show live mains wiring, waveforms entering from an ATM chip, a three-phase measurement, a chatbot, on-board training, or claims of appliance recognition. Use the rounded numbers exactly as specified. The input 1.57 means radians, approximately 90 degrees, not volts or amperes. If adding a short input unit label use "radians". Keep the diagram simple enough to read when fitted within an ordinary documentation page.
```

DitroniX.net

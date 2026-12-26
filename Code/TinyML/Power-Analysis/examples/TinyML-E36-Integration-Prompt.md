# E36 integration illustration prompt

Created with the built-in image-generation tool. This is an educational illustration, not a photograph or a wiring diagram.

## Initial prompt

```text
Create a clear educational engineering infographic for a DitroniX guide titled "Life, the Universe and Everything TinyML". This asset is unique to the detailed E36 integration guide. Exact image title: "Inside the IPEM S3-AI". Landscape about 1600x1100. Solid white background, large dark navy sans-serif labels, restrained pale blue/purple rounded panels, yellow arrows with black outlines, generous space. All labels must be legible on dark or light web pages. Generic chip and screen drawings only, no invented actual PCB layout.

Show one large central panel labelled "ESP32-S3". Inside it a simple descending or left-to-right software pipeline with five clearly separated labelled stages:
"Poll RMS registers" -> "Decode + scale" -> "8-reading window" -> "Run TFLM model" -> "Check + present state".
Small note under the first stage "Every 500 ms".
Small note under the window stage "About 4 seconds".
The model receives the measured window; the checks distinguish valid predictions from unsupported inputs. Do not imply protective electrical safety functionality.

Outside the central panel:
Left: generic chip "ATM90E36A (E36)" with short labels "Voltage RMS", "Current RMS", "Frequency". A single arrow FROM E36 TO the poll stage labelled "SPI3: meter readings".
Top above the model stage: model-file icon labelled "Prepared model", arrow into model stage. Label "Trained on a computer".
Right: generic W5500 chip labelled "W5500 Ethernet" connected FROM the final stage with arrow labelled "SPI2", then arrow to a browser labelled "Local web page".
Lower right: small OLED display labelled "Optional OLED", arrow FROM final stage labelled "I2C".
Bottom or lower left: terminal icon labelled "USB serial", arrow FROM final stage. Make the three output branches clear and avoid crossing arrows. The OLED, browser and terminal each can show "Running" as an example output. Keep all arrows inside the canvas.

Bottom explanation on solid white panel: "The browser displays the results. The model runs on the IPEM S3-AI."
Small additional line: "Software architecture — not a wiring diagram. This example uses SPI, not DMA."
Bottom-left exact footer: "DitroniX.net".
Do not add confidence percentages, AI chat icons, LLM claims, raw sine-wave capture, pin wiring, or unsupported performance numbers.
```

## Final edit prompt

```text
Make one precise technical text correction to this existing integration infographic. Replace the lower left purple note inside the ESP32-S3 panel, currently saying 'The model receives the measured window (8 readings).', with exactly 'The model receives 3 features from each window.' The window has eight RMS register readings, but the model input is THREE derived features, not all eight readings. Preserve all other content, layout, labels, arrows, colours, headings, output devices, bottom statement and DitroniX.net footer. Keep all text inside the canvas and legible.
```

DitroniX.net

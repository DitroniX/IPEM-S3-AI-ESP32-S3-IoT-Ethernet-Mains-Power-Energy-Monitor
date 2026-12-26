# TinyML example outputs

The primary files come from the **physical IPEM S3-AI USB-only test on COM11**. Separate host files record the same interpreter/model running on a computer. Neither run samples voltage or current inputs.

| File | Contents |
|---|---|
| `board-output.txt` | Actual board startup, info/version, manual predictions, two sweeps and invalid-input checks. |
| `board-sweep.csv` | The 17 synthetic inputs from the board's first sweep, including actual invocation times. |
| `board-sine-comparison.png` | Primary comparison plot, generated from the board CSV. |
| `BOARD_VALIDATION.json` | Physical setup, check results, memory use and timing range. |
| `IPEM-S3AI-TinyML-OLED-Demonstration.jpg` | Metadata-cleared photograph of the optional expansion-port user display panel showing the prediction. |
| `TinyML-Training-and-Inference.png` | Educational illustration separating computer training from inference and comparison on the ESP32-S3. |
| `TinyML-Illustration-Prompt.md` / `ILLUSTRATION_PROVENANCE.json` | Built-in image-generation prompt and provenance for the illustration. |
| `host-output.txt` | Startup, 17-point sweep, manual predictions and information commands. The preface identifies the host run. |
| `host-sweep.csv` | The 17 synthetic input points and their predictions, reference values, errors and host timings. |
| `sine-model-comparison.png` | Plot generated from that CSV. |
| `HOST_VALIDATION.json` | Host-check results and sweep error summary. |

![Physical board prediction comparison](board-sine-comparison.png)

The host timings are not board timings. The primary board plot and host plot show the same predictions, with their source stated in each title.

[Output explanation](../docs/OUTPUT.md) · [Run the example](../README.md) · [Validation and physical test status](../docs/VALIDATION.md)

DitroniX.net

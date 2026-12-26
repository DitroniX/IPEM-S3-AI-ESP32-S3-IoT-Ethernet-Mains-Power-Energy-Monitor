# Model, library and licences

## Included model

- File: `TinyML_Sine/model.h`.
- Original copyright: **2023 The TensorFlow Authors**.
- Licence: **Apache License 2.0**; the original file header is retained and the complete licence is included in `LICENSES/Apache-2.0.txt`.
- Source: [Chirale's Hello World model at pinned commit 46da2f9](https://github.com/spaziochirale/Chirale_TensorFlowLite/blob/46da2f989205a9216229d38cd3d1c657d79d6781/examples/hello_world/model.h).
- The model byte array is unchanged. This project does not claim to have trained it.
- Serialized model size: **2488 bytes**; one scalar int8 input and one scalar int8 output.
- The registered operation is `FullyConnected`; activation functions are part of those layer configurations.

The model approximates sine over one positive cycle. It is an educational numerical model, not one trained on IPEM measurements or labelled appliance data.

## Runtime dependency

The reference build uses **Chirale_TensorFLowLite 2.0.0**, an Arduino port of TensorFlow Lite Micro. `platformio.ini` downloads the source archive at the same immutable commit listed above. The archive does not require a separate Git installation.

The normal PlatformIO registry package was discoverable during preparation, but its download endpoint returned HTTP 403 on this connection. The tested project therefore uses the pinned upstream GitHub archive directly. Arduino Library Manager remains a documented alternative; its separate IDE workflow is not yet validated here.

The library's TensorFlow and third-party sources retain their upstream licence notices. The dependency is downloaded during setup rather than copied into this example's source ZIP.

## IPEM application and supporting files

The optional display uses **GyverOLED 1.6.4** by AlexGyver, pinned to [source commit 0daa8ab](https://github.com/GyverLibs/GyverOLED/tree/0daa8ab214b891e3fb805d3178be116fd7739a1f). Its MIT licence is included in `LICENSES/GyverOLED-MIT.txt`. PlatformIO downloads this dependency automatically; the Arduino IDE route lists its installation separately.

The DitroniX application, instructions and supporting scripts follow the repository's **GNU GPL v3** licence, included as `LICENSE`. The separately identified upstream model/runtime keep their own notices and Apache 2.0 terms.

Keep the project header, links, version, licence and third-party attribution with downloaded or redistributed copies. The model's copyright and licence are not replaced by the DitroniX header.

## Reproducibility

`PACKAGE_MANIFEST.json` records the source-file hashes in the distributed ZIP. `MODEL_PROVENANCE.json` records the model-byte hash and source commit. See [validation](VALIDATION.md) for the exact checks and their limits.

## Related TinyML pages

[Example instructions](../README.md) · [TinyML Basics](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics) · [Next: Power Analysis](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current)

DitroniX.net

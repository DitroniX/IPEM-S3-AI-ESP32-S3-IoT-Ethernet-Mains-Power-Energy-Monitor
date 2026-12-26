# What this model learns

The first task is deliberately narrow: recognise **idle** versus **running** for one known bench load. It is not a general appliance detector.

The PC learner estimates the centre of each labelled class. It encodes that learned comparison into a real TensorFlow Lite model containing a FullyConnected layer and Softmax. The ESP32-S3 runs that graph using TensorFlow Lite Micro. This simple method learns from examples without backpropagation; it is not a reuse of the sine model.

## Inputs

Each non-overlapping window contains eight consecutive, half-second E36 register polls. These are slow RMS readings, not raw ADC samples. Repeated polls are not necessarily independent E36 measurement updates.

The three features, in fixed order, are:

1. Mean selected-channel RMS voltage, in configured volts.
2. Mean selected-channel RMS current, in configured amperes.
3. Current coefficient of variation: the population standard deviation of the window's currents divided by `max(mean current, 0.01 A)`.

The denominator floor limits unstable division near zero. There is no subtraction or clipping of the idle current baseline.

## Training and model weights

- Compute each class's mean feature vector from the training sessions.
- Centre features around the midpoint of those class centres.
- Divide each feature by its pooled within-class RMS deviation, with minimum scales of 10 V, 0.05 A and 0.02 for current CV. These are explicit demonstration choices, not inferred measurement uncertainty.
- In that normalised space, let a class centre be `c` and a new feature vector be `x`.
- Encode the class logit as `2 × c dot x - c dot c`. The common `-x dot x` term can be omitted, so the largest logit corresponds to the nearest centre.
- Apply Softmax to obtain two normalised relative class scores.

Changing the task or feature definition requires retraining and renewed validation. The S3 does not retrain itself when the load changes.

## Why an Unknown state?

The application rejects an unsupported prediction if the nearest squared distance exceeds 25, or the difference between the two squared distances is less than 2. These are transparent heuristic limits. They do not establish statistically calibrated confidence or guarantee rejection of every unfamiliar load.

The application also checks voltage/frequency plausibility, transport validity, freshness, trained-model status and the settings identifier. A zero-voltage setup is reported as missing mains reference rather than idle. A different gain, software multiplier or selected phase requires a matching model.

## Evaluation

Use separate recording sessions for evaluation. The tool refuses shared session identifiers, changed settings, failed capture manifests, fewer than five windows per class, poorly separated training centres or less than 80% correct recognition in either held-out class.

The 80% check is a development gate, not an accuracy claim. The report must retain the number of windows, unknown results and class counts. The physical deployed model needs its own known-state test. Compare with a simple current threshold, particularly for a steady resistor where a threshold is likely sufficient.

## Attribution

- Application and generated task model: DitroniX repository licence.
- Chirale_TensorFlowLite 2.0.0: pinned library and its included TensorFlow Lite Micro licences, including Apache 2.0 components.
- GyverOLED 1.6.4: MIT licence.
- Arduino Ethernet 2.0.2: its included MIT and other source notices.
- FlatBuffers and the Python TFLite schema package: their supplied licences; used on the PC to construct the model file.

Dependency sources and versions are pinned in `platformio.ini` and `scripts/requirements-model.txt`. Preserve their notices when redistributing library source. The generated model report records model bytes, hash, feature transforms and recording hashes.

## Related TinyML pages

[Firmware and training instructions](../README.md) · [E36 Integration](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-E36-Integration) · [Test Summary](https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary) · [Recorded results](https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Documents/TinyML-Power-Analysis/)

DitroniX.net

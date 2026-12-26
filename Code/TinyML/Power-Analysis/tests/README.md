# Maintainer verification

The files here are small native C++ regression/replay checks, not board firmware or synthetic bench results.

- `test_math.cpp`: RMS units, window boundaries, missing polls, invalid data, clock wrap and checksum calculation.
- `test_model.cpp`: actual TensorFlow Lite Micro execution at model centres and invalid-input rejection. It can run against the disabled template or a trained fixture.
- `replay_model.cpp`: feeds recorded features through the actual interpreter and checks expected states and Unknown limits.
- `test_dashboard.mjs`: synthetic UI checks for displayed voltage, independent current, raw-value preservation and trend resets. Run with `node tests/test_dashboard.mjs`; Node.js is only needed for this maintainer check.

The bench validation reuses the pinned runtime's native objects and the serial/time adapter from the separate Getting-Started example. Native execution verifies model compatibility and arithmetic; its timing is not ESP32-S3 performance.

Physical validation is separately recorded with actual firmware/model hashes, settings and known load changes. The demonstration's midpoint Unknown regression is a synthetic software test and is excluded from the 18 physical held-out evaluation windows.

DitroniX.net

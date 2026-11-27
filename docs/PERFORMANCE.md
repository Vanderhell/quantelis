# Performance and footprint evidence

## Historical ESP32-S3 measurements

The measurements below were taken on an ESP32-S3 revision v0.2 at 240 MHz using Arduino-ESP32 3.3.10, `-Os` and USB CDC. They describe the earlier source revision before product namespace migration and have not been repeated on the current namespaced revision. Each benchmark wrapper ran 20,000 calls in five repeats; the listed median includes the wrapper and loop overhead. It is a representative-input sample, not isolated function cost or WCET.

| Operation | Historical median cycles/call | Approx. time at 240 MHz |
|---|---:|---:|
| `bearing2_q` | 2,996 | 12.48 us |
| `constant_velocity_predict_q` | 267 | 1.11 us |
| `decay_factor_from_halflife_q` | 851 | 3.55 us |
| `q_hypot3` | 1,226 | 5.11 us |
| `trilinear_interp_q` | 304 | 1.27 us |
| `q_mul_round_even` | 121 | 0.50 us |

A separate historical smoke firmware emitted `QUANTELIS_ALL30_PASS passed=30 failed_index=0` at 240 MHz. Its count included the private time-ratio helper in the former public include tree; the current product API count is 29. This historical run is not current-revision hardware validation.

## Historical memory measurements

The complete Arduino benchmark firmware used 367,036 bytes of application flash and reported 54,320 bytes of global/static RAM. These totals include Arduino core, USB CDC, harness and selected library operations; they are not isolated Quantelis totals.

The linker map attributed 1,891 bytes across `.text` and `.literal` to six selected operations in that harness. Their source object `.data` and `.bss` were zero. This is a selected-function contribution only and excludes compiler runtime helpers; it is not the full-library footprint.

The task stack watermark was 6,268 bytes on the first observed pass and 6,104 bytes on later passes. It reflects a whole FreeRTOS task with USB/harness activity and does not establish a per-function stack bound.

## Current revision

Current-revision ESP32-S3 timing, isolated flash/RAM and per-function stack usage: **NOT MEASURED**. Re-measure with the intended board, toolchain, clock, optimization settings and application integration before relying on historical values. Sampled maxima are not mathematical execution bounds.

# Performance

## ESP32-S3 validation run (2026-12-08)

The ESP32-S3 test firmware executed all 23 enabled Quantelis test programs successfully at 240 MHz using ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

This harness does not contain a cycle benchmark. Per-API cycle counts, isolated library flash and static RAM contributions, and stack usage are **not measured**. The complete validation firmware binary was 220,512 bytes; that value includes ESP-IDF runtime and the test harness and is not the library-only footprint.

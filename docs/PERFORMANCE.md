# Performance

## ESP32-S3 validation run (2026-12-08)

The ESP32-S3 test firmware executed all 23 enabled Quantelis test programs successfully at 240 MHz using ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured. The complete validation firmware binary was 220,512 bytes; that value includes ESP-IDF runtime and the test harness and is not the library-only footprint.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **8646 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `31` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `quantelis_bearing2_q` | 120059 | 14459 | 1340 | 18156 |
| `quantelis_bilinear_interp_q` | 425831 | 136 | 47 | 3121 |
| `quantelis_constant_velocity_predict_q` | 100002 | 352 | 205 | 1791 |
| `quantelis_cpx_rotate_q` | 100445 | 14331 | 44 | 25253 |
| `quantelis_decay_factor_from_halflife_q` | 100002 | 1443 | 43 | 9820 |
| `quantelis_decay_factor_from_tau_q` | 9 | 2633 | 42 | 9327 |
| `quantelis_deg_to_rad_q` | 7 | 348 | 38 | 1943 |
| `quantelis_direction_quantize16_q` | 100001 | 42 | 42 | 69 |
| `quantelis_direction_quantize8_q` | 100001 | 42 | 42 | 1478 |
| `quantelis_one_pole_smoother_q` | 1100009 | 70 | 36 | 1504 |
| `quantelis_packet_loss_rate_q` | 2172392 | 240 | 43 | 1724 |
| `quantelis_q64_clamp` | 100012 | 55 | 39 | 1436 |
| `quantelis_q64_lerp` | 100012 | 789 | 65 | 8115 |
| `quantelis_q_div_round_even` | 4120773 | 276 | 46 | 2336 |
| `quantelis_q_hypot2` | 100050 | 1099 | 820 | 2523 |
| `quantelis_q_hypot3` | 110347 | 1114 | 617 | 2646 |
| `quantelis_q_mul_add_sat` | 2091171 | 106 | 36 | 2258 |
| `quantelis_q_mul_round_even` | 3101029 | 95 | 43 | 1775 |
| `quantelis_q_to_i32_round` | 2597506 | 101 | 46 | 2323 |
| `quantelis_rad_to_deg_q` | 9 | 221 | 37 | 936 |
| `quantelis_radps_to_rpm_q` | 6 | 283 | 37 | 1177 |
| `quantelis_range_expand_i32` | 100156 | 54 | 45 | 617 |
| `quantelis_ratio_round_even_u32` | 600354 | 64 | 38 | 1508 |
| `quantelis_roll_pitch_from_accel_q` | 10010 | 31036 | 44 | 33065 |
| `quantelis_rpm_to_radps_q` | 65542 | 99 | 39 | 2527 |
| `quantelis_strain_ratio_q` | 5 | 635 | 49 | 2408 |
| `quantelis_table_inverse_index_q` | 51333 | 237 | 44 | 1734 |
| `quantelis_time_to_target_q` | 100004 | 153 | 49 | 1692 |
| `quantelis_trilinear_interp_q` | 10646881 | 303 | 45 | 6431 |
| `quantelis_voltage_divider_q` | 6 | 406 | 38 | 1710 |

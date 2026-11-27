# Quantelis

![CI](https://github.com/Vanderhell/quantelis/actions/workflows/ci.yml/badge.svg) ![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg) ![Language](https://img.shields.io/badge/language-C99-informational.svg)

![Quantelis banner](docs/banner.svg)

Quantelis provides deterministic fixed-point and bounded integer operations for embedded control, motion, sensors and signal processing. Its 29 public C APIs cover interpolation, unit conversion, norms, prediction, smoothing, ratios and range operations.

## Engineering properties

- C99 static library with explicit public headers and source units.
- No mandatory heap allocation, operating-system service or third-party library.
- Caller-owned state and outputs; failure behavior is documented per API.
- Selective source integration is supported for small firmware builds.

## Quick start

```c
#include <quantelis/fixed_point/q64_clamp.h>

int main(void)
{
    int64_t bounded = 0;
    if (!quantelis_q64_clamp(123, 0, 100, &bounded)) {
        return 1;
    }
    return bounded == 100 ? 0 : 1;
}
```

Build the static library and the optional validation suite:

```sh
cmake -S . -B build -DQUANTELIS_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure -C Release
```

Build the working C example with `-DQUANTELIS_BUILD_EXAMPLES=ON`; examples are disabled by default.

Tests are disabled by default when Quantelis is consumed as a dependency.

## Integration

With an installed package:

```cmake
find_package(Quantelis CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE Quantelis::Quantelis)
```

Alternatively, use `add_subdirectory()` and link `Quantelis::Quantelis`. For direct C99 integration, include a header from `include/quantelis/fixed_point/` and compile its matching `src/quantelis_*.c` unit. `quantelis_q64_lerp` uses the private `src/time_ratio_internal.h` support unit; include `src/quantelis_time_ratio_internal.c` for that direct-source selection.

## Documentation

| Need | Read |
|---|---|
| Choose a functional family | [Family guide](docs/FAMILY_GUIDE.md) |
| Read every operation contract | [API reference](docs/API_REFERENCE.md) |
| Reproduce tests and inspect validation scope | [Testing](docs/TESTING.md) |
| Understand module boundaries | [Architecture](docs/ARCHITECTURE.md) |
| Review performance and footprint evidence | [Performance](docs/PERFORMANCE.md) |

## Validation status

Current namespace-migrated revision: GCC 16.1.0 MinGW Debug and Release each pass 51/51 CTest entries, including 21 behavioral programs, 29 independent C header builds and a C++ include/link smoke test. Direct test source calls cover 29/29 public APIs. This is host evidence, not a proof of exhaustive correctness. Remote CI and sanitizers for this revision are pending.

Historical reports record an ESP32-S3 validation and selected-operation benchmarks for an earlier pre-namespace revision. They are not current-revision hardware validation. See [Testing](docs/TESTING.md) and [Performance](docs/PERFORMANCE.md) for dates, conditions and limits.

## License

Apache License 2.0, copyright Vanderhell. See [LICENSE](LICENSE) and [NOTICE](NOTICE). See [CONTRIBUTING](CONTRIBUTING.md) and [SECURITY](SECURITY.md) for repository policies.

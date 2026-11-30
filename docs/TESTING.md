# Testing and validation

The library exposes 29 public callable APIs. A direct-call inventory confirms that all 29 are called by enabled behavioral tests. The previous 30-callable count included `time_ratio_mul_divmod_u64`, a private implementation helper now located under `src/` and not part of the installed API. The original helper header/source/test evidence is preserved under `tests/oracle/legacy_*`.

## Current namespace-migrated revision

| Toolchain/configuration | Result | Evidence |
|---|---|---|
| GCC 16.1.0 MinGW UCRT Debug, strict warnings | PASS 52/52 | 22 behavior tests, 29 isolated public C headers, C++ aggregate include/link smoke |
| GCC 16.1.0 MinGW UCRT Release, strict warnings | PASS 52/52 | Same CTest suite; checks remain active in Release |
| Clang Debug/Release (Linux CI) | PENDING | Workflow configured; current remote run not yet observed |
| MSVC 19.42.34444 Debug/Release | PASS 52/52 each | Visual Studio 2022 x64; strict warnings |
| AddressSanitizer | PASS 52/52 | GCC GitHub Actions on commit 63fab45 |
| UndefinedBehaviorSanitizer | PASS 52/52 | GCC GitHub Actions on commit 63fab45 |
| ESP32-S3 | NOT VERIFIED | Historical evidence below is for an earlier revision |

Every public header compiles as an isolated C99 translation unit. The aggregate C++ smoke test includes every public header and calls a linked operation. Existing test files that use assertions define an always-active test assertion macro; Release validation does not depend on the standard `assert` behavior under `NDEBUG`.

## Preserved historical host evidence

Before the product namespace migration, the repository recorded GCC 13.3, Clang 18.1.3 and MSVC Debug/Release runs with 21/21 behavior programs, plus GCC ASan/UBSan 21/21. Those results do not substitute for rerunning those configurations against the current namespaced tree.

## Differential and property tests

The seeded audit corpus uses independent `atan2`, `hypot`, `exp` and exact integer-rational references. It covers 100,000 cases each for bearing, direction quantization, 2D/3D norms, half-life decay, constant-velocity prediction, time-to-target and rounded ratios, plus applicable private-helper reference checks. The measured maximum bearing difference was 6 Q0.32 phase codes in the recorded corpus; tests allow 32 codes. This is an empirical observation, not a global error bound. Existing interpolation and checked arithmetic tests include deterministic boundaries, invalid inputs and output-preservation checks where specified.

## Reproduce

```sh
cmake -S . -B build -DQUANTELIS_BUILD_TESTS=ON -DQUANTELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure -C Release
```

The CI workflow covers GCC and Clang Debug/Release, GCC sanitizers, and MSVC Debug/Release. `__int128` is confined to optional reference tests when available; production implementation remains C99.


The ClangCL/MSVC-compatible test path skips the `__int128` differential branch because that ABI cannot link GCC libgcc division helpers (`__udivti3`/`__umodti3`). The existing portable, overflow-safe reference path remains active there; GCC uses exact widened arithmetic where available. This is a test portability correction only.

A new `range_expand_differential` target checks boundary combinations and 100,000 fixed-seed full-range inputs against a widened `int64_t` contract oracle. It checks exact expanded endpoints, invalid bounds, overflow rejection, NULL/aliased output pointers, and unchanged outputs on failure. The targeted strict GCC Release CTest passed 1/1 on this test source; this result is separate from the previously recorded full-suite counts.


The added ange_expand_differential CTest raises the current suite count from 51 to 52. Commit 63fab459bdbacc676a60e84f79e2c0efb99efb53 passed the remote GitHub Actions matrix: GCC/Clang Debug/Release, MSVC Debug/Release, ASan and UBSan, all eight jobs successful. [Workflow run](https://github.com/Vanderhell/quantelis/actions/runs/46432934928).



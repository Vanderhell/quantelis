# Testing and validation

The library exposes 30 public callable APIs, all called by enabled behavioral tests. Earlier inventory counted the private `time_ratio_mul_divmod_u64` helper among the callable declarations; it is under `src/` and is not part of the installed API. The added cpx rotation API brings the public count to 30. The helper evidence is preserved under `tests/oracle/legacy_*`.

## Current source revision after complex rotation ownership migration

| Toolchain/configuration | Result | Evidence |
|---|---|---|
| GCC 16.1.0 MinGW UCRT Debug, strict warnings | PASS 55/55 | 23 behavior tests, 31 isolated public C headers, C++ aggregate include/link smoke |
| GCC 16.1.0 MinGW UCRT Release, strict warnings | PASS 55/55 | Same CTest suite; checks remain active in Release |
| ClangCL 19.1.5 Debug/Release | PASS 55/55 each | Visual Studio 2022 x64; strict warnings |
| MSVC 19.42.34444 Debug/Release | PASS 55/55 each | Visual Studio 2022 x64; strict warnings |
| AddressSanitizer | PASS 55/55 | GitHub Actions run 46438549171, final source commit 6a9d4c8 |
| UndefinedBehaviorSanitizer | PASS 55/55 | GitHub Actions run 46438549171, final source commit 6a9d4c8 |
| GitHub Actions | PASS 8/8 jobs | Final source commit 6a9d4c8; GCC/Clang Debug/Release, MSVC Debug/Release, ASan, UBSan |
| ESP32-S3 | NOT VERIFIED | Historical evidence below is for an earlier revision |

Every public header compiles as an isolated C99 translation unit. The aggregate C++ smoke test includes every public header and calls a linked operation. Existing test files that use assertions define an always-active test assertion macro; Release validation does not depend on the standard `assert` behavior under `NDEBUG`.

## Preserved historical host evidence

Before the product namespace migration, the repository recorded GCC 13.3, Clang 18.1.3 and MSVC Debug/Release runs with 21/21 behavior programs, plus GCC ASan/UBSan 21/21. Those results do not substitute for rerunning those configurations against the current namespaced tree.

## Differential and property tests

The seeded audit corpus uses independent atan2, hypot, exp and exact integer-rational references. It covers 100,000 cases each for bearing, direction quantization, 2D/3D norms, half-life decay, constant-velocity prediction, time-to-target and rounded ratios, plus applicable private-helper reference checks. The 2D and 3D norms are checked against independent restoring-square-root oracles, including all pairs/triples from a signed-boundary set and 100,000 seeded full-width inputs. The measured maximum bearing difference was 6 Q0.32 phase codes in the recorded corpus; tests allow 32 codes. This is an empirical observation, not a global error bound. Existing interpolation and checked arithmetic tests include deterministic boundaries, invalid inputs and output-preservation checks where specified.

The range expansion differential test added on the prior revision checks boundary combinations and 100,000 fixed-seed full-range inputs against a widened int64_t contract oracle. It checks exact endpoints, invalid bounds, overflow rejection, NULL/aliased outputs and unchanged outputs on failure. That revision's targeted strict GCC Release CTest passed 1/1. Its remote Actions run passed all eight jobs: GCC/Clang Debug/Release, MSVC Debug/Release, ASan and UBSan (run 46432934928); a docs-only follow-up also passed (run 46433712445). These results predate complex rotation.

## Complex rotation validation

The direct test tests/test_cpx_rotate_q.c covers 100,441 deterministic cases: int32 extrema, cardinal, diagonal and wrap angles, output overflow, NULL pointers, exact aliasing, and an independent long double sin/cos oracle. GCC 16.1 strict C99 measured maximum component error 37 raw codes on this corpus; the test's accepted maximum is 64 codes. This is an observed corpus result, not a global error bound. The focused CTest and isolated public-header tests passed 3/3. Full GCC 16.1 strict C99 Debug and Release each passed 55/55. ClangCL 19.1.5 and MSVC 19.42 Debug/Release each passed the full 55-entry suite. GCC ASan and UBSan both passed 55/55 on GitHub Actions run 46438549171; all eight workflow jobs passed. ESP32-S3 is NOT VERIFIED.

## Reproduce

```sh
cmake -S . -B build -DQUANTELIS_BUILD_TESTS=ON -DQUANTELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure -C Release
```

The CI workflow is configured for GCC and Clang Debug/Release, GCC sanitizers, and MSVC Debug/Release. The source commit 6a9d4c8 completed that matrix successfully in run 46438549171 (8/8 jobs). __int128 is confined to optional reference tests when available; production implementation remains C99. The portable overflow-safe reference path remains enabled on toolchains without __int128.

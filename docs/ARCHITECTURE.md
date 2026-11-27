# Architecture

Quantelis is a standalone C99 static library with 29 public operations grouped under `include/quantelis/fixed_point/`. Each public operation is implemented in an explicitly listed source unit under `src/`. `src/time_ratio_internal.h` and its source provide a private shared arithmetic helper used by `quantelis_q64_lerp`.

CMake exports the `Quantelis::Quantelis` target and installs a package config for `find_package(Quantelis CONFIG)`. Tests, C++ header compatibility smoke, and test-only compiler setup are opt-in through `QUANTELIS_BUILD_TESTS`; normal consumption needs only a C compiler. Warning flags are private to Quantelis targets. Direct source integration is possible by compiling the operation's source unit and its documented private source dependencies.

Production code requires no operating-system services, heap allocation or third-party library. Current static library source is C99. Test-only independent numerical references may use compiler-supported widened integer types; their availability is not required for production.

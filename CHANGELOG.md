# Changelog

## 0.2.0

- Added the product-specific `quantelis_` public namespace and reorganized public headers under `include/quantelis/fixed_point/`.
- Added the namespaced CMake target, installable package configuration, opt-in examples, and standalone header/build checks.
- Moved the shared time-ratio routine into private implementation support; it is not a public operation.
- Preserved the previous public headers, implementation sources, tests and hardware artifacts under `tests/oracle/legacy_*`.
- The public symbol and include-path change is source-incompatible; existing consumers must update their call sites and includes.

## 0.1.0

- Created the independent Quantelis fixed-point library.

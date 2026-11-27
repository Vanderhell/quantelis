# Contributing

Contributions should preserve the documented C99 API contracts and deterministic behavior. Keep each change focused, add direct tests for behavior changes, and run the strict Debug and Release CMake/CTest configurations. Do not weaken independent references or boundary tests to accommodate implementation changes.

Quantelis does not accept changes that add mandatory operating-system, heap-allocation or third-party-library requirements.

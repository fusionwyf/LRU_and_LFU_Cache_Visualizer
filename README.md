# LRU and LFU Cache Visualizer

A C++ cache simulator and terminal visualizer for comparing LRU and LFU cache
replacement strategies.

## Project Layout

```text
include/             Public headers
  app/               Application bootstrap
  cache/             Cache interfaces and cache implementations
  cli/               Interactive command parsing
  trace/             Trace file execution
  visualization/     Terminal rendering
src/                 Source files matching include/
tests/               CTest-based smoke and unit tests
examples/            Example trace files
docs/                Design notes and extra documentation
cmake/               Optional CMake helper modules
SPEC.md             Product and technical specification
```

## Build

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

With Visual Studio CMake presets on Windows:

```sh
cmake --preset x64-debug
cmake --build out/build/x64-debug
ctest --test-dir out/build/x64-debug
```

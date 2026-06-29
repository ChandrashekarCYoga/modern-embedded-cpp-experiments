# Modern Embedded C++ Experiments

Companion code and measurements for articles published at:

https://chandrashekarcyoga.github.io/

Each experiment includes source code, invalid examples, compiler diagnostics,
generated-code notes, and measured conclusions.

## Experiments

- `concepts-spi-device` — C++20 Concepts for an SPI-connected device contract.

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

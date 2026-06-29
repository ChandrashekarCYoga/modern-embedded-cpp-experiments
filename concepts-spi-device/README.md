# C++20 Concepts for an SPI Device Contract

This experiment asks:

> Can C++20 Concepts make the expected interface of an SPI-connected device
> visible without adding runtime machinery?

The example is intentionally generic and does not represent a proprietary
protocol or product implementation.

## The contract

The integration layer expects:

- `reset()`
- `is_ready() const`
- `transfer(tx, rx)`

## What Concepts can check

Concepts can verify that expressions exist and return the expected types.

## What Concepts cannot check

Concepts do not prove:

- SPI mode or bus frequency correctness
- reset or chip-select timing
- power state
- DMA buffer lifetime
- ISR or thread safety
- timeout behavior
- physical device correctness

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

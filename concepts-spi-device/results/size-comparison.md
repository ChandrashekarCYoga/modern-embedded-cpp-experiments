# Size Comparison

## Build information

- Compiler: GCC 10.2.1
- Build type: Release
- Language mode: C++20
- Target: host x86-64 Linux
- Measurement tools: `size` and `stat`

| Variant | Text | Data | BSS | Total | File size |
|---|---:|---:|---:|---:|---:|
| Unconstrained | 1366 | 528 | 8 | 1902 | 16472 bytes |
| Constrained | 1366 | 528 | 8 | 1902 | 16472 bytes |

A Concept participates in compilation and overload selection. It does not
inherently require runtime state. Total binary size can still change because of
template instantiation, inlining, and selected overloads.

## Result

For this Release build, the constrained and unconstrained variants produced
identical values for:

- `text`
- `data`
- `bss`
- total section size
- on-disk executable size

No binary-size increase was observed in this experiment.

## Limits

This result applies only to this source code, compiler version, target,
optimization level, and build configuration.

Concepts do not inherently require runtime storage, but binary size can still
change indirectly through overload selection, template instantiation, inlining,
or different generated code paths.

# Generated-Code Comparison

Compare the constrained and unconstrained valid paths.

## Build information

- Compiler: GCC
- Version: 10.2.1
- Target: host x86-64 Linux
- Optimization: `-O2`
- Language mode: C++20
- CPU flags: none specified

## Commands

```bash
g++ \
  -std=c++20 \
  -O2 \
  -Wall \
  -Wextra \
  -Wpedantic \
  -Iconcepts-spi-device/include \
  -S \
  concepts-spi-device/src/unconstrained.cpp \
  -o concepts-spi-device/results/raw/unconstrained.s
```

```bash
g++ \
  -std=c++20 \
  -O2 \
  -Wall \
  -Wextra \
  -Wpedantic \
  -Iconcepts-spi-device/include \
  -S \
  concepts-spi-device/src/constrained.cpp \
  -o concepts-spi-device/results/raw/constrained.s
```

## Results

- Runtime branch added by the Concept: no
- Calls inlined in both variants: yes
- Instruction sequences equivalent: yes
- Extra runtime symbols: none observed

The generated assembly differed only in the source-file directive:

```diff
-.file   "unconstrained.cpp"
+.file   "constrained.cpp"

```

No instruction-level differences were observed in this experiment.

## Conclusion

For this source code, compiler version, target, and optimization level, the
Concept changed compile-time validation but did not change the optimized runtime
instruction sequence.

This is evidence for this experiment only, not a universal guarantee for every
compiler, target, or build configuration.

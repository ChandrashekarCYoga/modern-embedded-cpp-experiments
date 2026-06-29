# Generated-Code Comparison

Compare the constrained and unconstrained valid paths.

## Build information

- Compiler:
- Version:
- Target:
- Optimization:
- Language mode:
- CPU flags:

## Example commands

```bash
c++ -std=c++20 -O2 -Iconcepts-spi-device/include   -S concepts-spi-device/src/unconstrained.cpp -o unconstrained.s

c++ -std=c++20 -O2 -Iconcepts-spi-device/include   -S concepts-spi-device/src/constrained.cpp -o constrained.s
```

## Questions

- Does the Concept add a runtime branch?
- Are calls inlined in both variants?
- Are the instruction sequences equivalent?
- Are there extra symbols?

Record measured results here.

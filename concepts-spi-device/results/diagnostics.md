# Compiler Diagnostics

## Goal

Evaluate how GCC reports three different violations of the same named
compile-time SPI device contract:

1. Missing `transfer()`
2. Incorrect `transfer()` return type
3. Non-const `is_ready()`

The purpose is not to prove that Concepts always produce shorter diagnostics.

The more defensible conclusion is:

> Concepts usually move the failure closer to the declared interface and make
> the violated requirement more explicit.

## Environment

- Compiler: GCC 10.2.1
- Language mode: C++20
- Warning flags: `-Wall -Wextra -Wpedantic`
- Concepts diagnostic depth: `-fconcepts-diagnostics-depth=3`

## Evaluation criteria

For each case, record:

- exact compiler command
- compiler exit status
- first useful diagnostic
- location where the error is reported
- whether the missing capability is easy to identify
- amount of unrelated template noise
- whether the diagnostic refers to the intended software contract

## Case 1: Constrained template — missing `transfer()`

### Command

```bash
g++ \
  -std=c++20 \
  -Wall \
  -Wextra \
  -Wpedantic \
  -fsyntax-only \
  -fconcepts-diagnostics-depth=3 \
  -DCOMPILE_INVALID_EXAMPLE \
  -Iconcepts-spi-device/include \
  concepts-spi-device/invalid/missing_transfer.cpp \
  2> concepts-spi-device/results/raw/gcc-missing-transfer.txt
```

### Exit status

`1`

### First useful diagnostic

```text
the required expression ‘device.transfer(tx, rx)’ is invalid
```

### Root cause

```text
‘struct MissingTransferDevice’ has no member named ‘transfer’
```

### Interpretation

The compiler reports the failure through the named `SpiTransferDevice`
requirement, identifies the exact failed expression, and then gives the concrete
reason: the device type has no `transfer()` member.

The missing capability is easy to identify, although GCC still includes several
constraint-instantiation notes.

## Case 2: Constrained template — wrong `transfer()` return type

### Command

```bash
g++ \
  -std=c++20 \
  -Wall \
  -Wextra \
  -Wpedantic \
  -fsyntax-only \
  -fconcepts-diagnostics-depth=3 \
  -DCOMPILE_INVALID_EXAMPLE \
  -Iconcepts-spi-device/include \
  concepts-spi-device/invalid/wrong_return_type.cpp \
  2> concepts-spi-device/results/raw/gcc-wrong-return-type.txt
```

### Exit status

`1`

### First useful diagnostic

```text
‘device.transfer(tx, rx)’ does not satisfy return-type-requirement
```

### Root cause

```text
is_same_v<bool, SpiTransferStatus> evaluated to ‘false’
```

### Interpretation

The compiler identifies the exact expression whose return type violates the
`SpiTransferDevice` contract.

The output is more verbose than the missing-member case because GCC expands the
nested `std::same_as` constraint and shows the deduced type as `bool` instead of
`SpiTransferStatus`.

## Case 3: Constrained template — non-const `is_ready()`

### Command

```bash
g++ \
  -std=c++20 \
  -Wall \
  -Wextra \
  -Wpedantic \
  -fsyntax-only \
  -fconcepts-diagnostics-depth=3 \
  -DCOMPILE_INVALID_EXAMPLE \
  -Iconcepts-spi-device/include \
  concepts-spi-device/invalid/non_const_ready.cpp \
  2> concepts-spi-device/results/raw/gcc-non-const-ready.txt
```

### Exit status

`1`

### First useful diagnostic

```text
the required expression ‘device.is_ready()’ is invalid
```

### Root cause

```text
passing ‘const NonConstReadyDevice’ as ‘this’ argument discards qualifiers
```

### Interpretation

The `ReadyCheckable` Concept requires `is_ready()` to be callable through
`const T&`.

The device provides only a non-const member function, so the compiler rejects
the type and points directly to the const-correctness mismatch.

## Comparison

| Case | Violated requirement | Capability explicit? | Diagnostic noise |
|---|---|---:|---:|
| Missing `transfer()` | Required expression absent | Yes | Low to moderate |
| Wrong return type | `std::same_as<SpiTransferStatus>` | Yes | Moderate to high |
| Non-const `is_ready()` | Callable through `const T&` | Yes | Moderate |

## Conclusion

The observed diagnostics support a narrow claim:

> Named Concepts make the intended software capability visible in the compiler
> error and often identify the failed requirement directly.

They do not guarantee short diagnostics. In this experiment, GCC produced the
clearest output for the missing-member case and more verbose output when nested
library Concepts such as `std::same_as` were expanded.

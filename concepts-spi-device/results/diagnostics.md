# Compiler Diagnostics

Capture output for the same incomplete type in these cases:

1. Unconstrained template
2. Constrained template
3. Direct `static_assert`

Record:

- compiler and version
- command line
- first useful diagnostic
- whether the missing capability is easy to identify

For GCC, try:

```bash
-fconcepts-diagnostics-depth=3
```

Do not claim that Concepts always produce short diagnostics. A better conclusion is:

> Concepts usually move the failure closer to the declared interface and make
> the violated requirement more explicit.

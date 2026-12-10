# loggerman!
a somewhat complex logger for any C project!

## some requirements it must meet:
### A Logger State Struct (`Logger`):
Instead of passing a raw `FILE *` around everywhere, wrap the log destination, current log level, and any extra state (like a mutex or line counter) into a struct, and allocate/initialize it through a constructor function (returning NULL on failure).

### Log Levels + Filtering:
Support levels like `DEBUG`, `INFO`, `WARN`, `ERROR` (for instance via an enum), and let callers set a minimum level so noisy DEBUG messages can be filtered out without changing call sites.

### Variadic Formatting (`...` + `<stdarg.h>`):
Keep printf-style formatting (`"loaded %zu bytes from %s"`), and route messages cleanly (`ERROR/WARN` can go to `stderr` or file depending on your design).

### Timestamps or Context:
Add a timestamp or log-level prefix to each entry so lines in the log actually tell a story over time.

### Strict Lifecycle & Memory Safety:
Every allocation must have a matching destroy/close function, `NULL` pointers must be handled safely, and the whole thing should run cleanly under `-Wall` `-Wextra` `-Werror` and AddressSanitizer / LeakSanitizer.
# loggerman!
a somewhat complex logger for any C project!

**NOT FINISHED**

## some requirements it must meet:
### FINISHED: A Logger State Struct (`Logger`):
Instead of passing a raw `FILE *` around everywhere, wrap the log destination, current log level, and any extra state (like a mutex or line counter) into a struct, and allocate/initialize it through a constructor function (returning NULL on failure).

### SOMEWHAT DONE: Log Levels + Filtering:
Support levels like `DEBUG`, `INFO`, `WARN`, `ERROR` (for instance via an enum), and let callers set a minimum level so noisy DEBUG messages can be filtered out without changing call sites.

so we have log levels but not able to filter/set a minimum level yet

i'll have to work on that

### Variadic Formatting (`...` + `<stdarg.h>`):
Keep printf-style formatting (`"loaded %zu bytes from %s"`), and route messages cleanly (`ERROR/WARN` can go to `stderr` or file depending on your design).

### Timestamps or Context:
Add a timestamp or log-level prefix to each entry so lines in the log actually tell a story over time.

### Strict Lifecycle & Memory Safety:
Every allocation must have a matching destroy/close function, `NULL` pointers must be handled safely, and the whole thing should run cleanly under `-Wall` `-Wextra` `-Werror` and AddressSanitizer / LeakSanitizer.

## some stuff to know

### project layout
```txt
loggerman/
├── CMakeLists.txt
├── include/
│   └── loggerman.h
├── src/
│   └── loggerman.c
└── examples/
    └── loggerman_demo.c
```

### getting started
#### 1. Build and run the demo

Compile the static library and example executable with debug symbols and AddressSanitizer enabled:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target loggerman_demo
./build/loggerman_demo
```

#### 2. Compile the library only (Release)

To build just the static library archive (`build/libloggerman.a`) without sanitizer instrumentation:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target loggerman
```

#### 3. Use loggerman in another CMake project

Add this repository to your project and link `loggerman`:
```cmake
add_subdirectory(path/to/loggerman loggerman_build)

add_executable(your_app main.c)
target_link_libraries(your_app PRIVATE loggerman)
```

In your source file, include the public header:
```c
#include "loggerman.h"
```

### Notes while under active development

Work in progress: API signatures and struct fields may still change as more implomentations are added.

Prerequisites: A C compiler supporting your configured C standard (GCC or Clang) and CMake >= 3.10.

Log output directories: If your target log path includes nested folders that do not exist yet, ensure your initializer creates them before opening the file.
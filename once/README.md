# Once

This is a simple abstraction for a once which will choose from a few
different back-ends:

 * If C11 threads are available, use `call_once()`.
 * On Windows, use
   [InitOnceExecuteOnce()](https://msdn.microsoft.com/en-us/library/windows/desktop/ms683493(v=vs.85).aspx)
 * If `PTHREAD_ONCE_INIT` is defined (*i.e.*, if `<pthread.h>` has
   been included prior to including `once.h`), use `pthread_once()`.
 * Use `[atomic.h](../atomic)`.

## Usage

Include `once/once.h` and run a function exactly once (thread-safe when
the selected back-end supports it):

```c
#include "once/once.h"

static psnip_once library_init = PSNIP_ONCE_INIT;

static void init_library(void) {
  /* one-time setup */
}

void ensure_initialized(void) {
  psnip_once_call(&library_init, init_library);
}
```

On MSVC, `once.h` prefers Win32 `InitOnceExecuteOnce` over C11
`threads.h` (see #48 / PR #54).

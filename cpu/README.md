# CPU Information

This module provides an API for querying some CPU features, such as
ISA extension support, that works across multiple architectures and
platforms.

## Dependencies

This module requires the once portable-snippet module.  If you do not
include once.h before cpu.h, cpu.h will automatically include
"../once/once.h".  If you include once.h manually you are free to use
whatever directory structure you like.

## Limitations

This code currently only supports x86/x86-64 and ARM.

## Usage

Include `cpu/cpu.h` (and `once/once.h` if you do not rely on the automatic include). Feature detection is cached after the first call.

```c
#include "cpu/cpu.h"

if (psnip_cpu_feature_check(PSNIP_CPU_FEATURE_X86_AVX2)) {
  /* use AVX2-specific path */
}

int n = psnip_cpu_count(); /* logical processor count */
```

To require multiple features at once, pass a `NULL`-terminated array to `psnip_cpu_feature_check_many()`:

```c
enum PSnipCPUFeature features[] = {
  PSNIP_CPU_FEATURE_X86_SSE4_1,
  PSNIP_CPU_FEATURE_X86_POPCNT,
  PSNIP_CPU_FEATURE_NONE
};

if (psnip_cpu_feature_check_many(features)) {
  /* all listed features are present */
}
```

See `tests/cpu.c` for comparisons against compiler builtins on x86.

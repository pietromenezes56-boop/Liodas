# Native Plugins

Liodas scripts can call into native code through **plugins**: shared libraries
(`.dll` / `.so` / `.dylib`) that implement the Liodas C API and are loaded on
demand at runtime. This is the same mechanism a C++ game engine uses to
expose its API to scripts, and it works for any language that can produce a
C-ABI shared library (C, C++, Rust `cdylib`, Zig, etc.).

## How it works

1. A Liodas module declares `foreign` classes/methods:

   ```liodas
   // liodas_modules/engine/engine.liodas
   foreign class Vec3 {
     foreign static new_(x, y, z)
     foreign x
     foreign x=(value)
     foreign dot(other)
     foreign length()
     foreign toString
   }
   ```

2. The native implementation lives in `engine.dll`, placed next to
   `engine.liodas` inside `liodas_modules/` (or anywhere on the library search
   path).

3. When the VM cannot find a foreign method, the CLI tries to load
   `<module>.dll` and resolves an exported symbol by convention (see below).
   If found, the function is called directly — no recompilation of `liodas.exe`.

Set `LIODAS_PLUGIN_DEBUG=1` to see which export names are being resolved.

## Export naming convention

| Export | Purpose |
|---|---|
| `liodasfc_<module>_<class>` | Foreign class allocator (`LiodasForeignMethodFn`) |
| `liodasffd_<module>_<class>` | Foreign class finalizer (`LiodasFinalizerFn`) |
| `liodasf_<module>_<class>_<i\|s>_<sig>` | Foreign method; `i` = instance, `s` = static |

`<sig>` is the method signature with every non-alphanumeric character
replaced by `_`:

| Liodas signature | Sanitized |
|---|---|
| `new_(x, y, z)` | `new________` |
| `x` (getter) | `x` |
| `x=(value)` (setter) | `x____` |
| `dot(other)` | `dot___` |
| `length()` | `length__` |
| `toString` | `toString` |

Note: `toString` is looked up as a getter (no parentheses) — declare it as
`foreign toString`, not `foreign toString()`.

## Writing a plugin

Plugins link against the Liodas C API. Two supported targets:

- **Inside `liodas.exe`**: compile with `lib/liodas_host.lib` (the import
  library generated when the CLI is linked). See `build_plugin.bat`.
- **Inside another host** (e.g. a game engine embedding `liodas.dll`): link
  against `lib/liodas.lib` — `liodas.dll` exports the full `liodas.h` API.

Example (see `plugin/engine.c`):

```c
#include "liodas.h"

typedef struct { double x, y, z; } Vec3;

PLUGIN_EXPORT void liodasfc_engine_Vec3(LiodasVM* vm)
{
  Vec3* v = (Vec3*)liodasSetSlotNewForeign(vm, 0, 0, sizeof(Vec3));
  v->x = v->y = v->z = 0.0;
}

PLUGIN_EXPORT void liodasffd_engine_Vec3(void* data) { (void)data; }

PLUGIN_EXPORT void liodasf_engine_Vec3_s_new________(LiodasVM* vm)
{
  Vec3* v = (Vec3*)liodasSetSlotNewForeign(vm, 0, 0, sizeof(Vec3));
  v->x = liodasGetSlotDouble(vm, 1);
  v->y = liodasGetSlotDouble(vm, 2);
  v->z = liodasGetSlotDouble(vm, 3);
}
```

## Building

```bat
build_cli.bat       rem builds bin\liodas.exe + lib\liodas_host.lib
build_plugin.bat    rem builds liodas_modules\engine\engine.dll
```

## Limitations (v1)

- Plugin DLLs are process-wide: all VMs in the process share loaded plugins.
- Foreign data is GC-managed; the finalizer must not `free()` it.
- Method lookup is by exact signature string — overloads are distinct
  exports, which is what you want.

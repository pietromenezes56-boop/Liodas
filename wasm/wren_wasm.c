// Wren VM compiled to WebAssembly: exposes wrenWasmInit / wrenWasmRun /
// wrenWasmFree to JavaScript. Output goes through globalThis.wrenWrite and
// globalThis.wrenError callbacks defined by the page.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <emscripten.h>

#include "wren.h"
#include "wren_opt_meta.h"
#include "wren_opt_random.h"

static WrenVM* wasmVM = NULL;
static int runCounter = 0;

EM_JS(void, jsWrite, (const char* text), {
  if (typeof globalThis.wrenWrite === 'function')
    globalThis.wrenWrite(UTF8ToString(text));
});

EM_JS(void, jsError, (int type, const char* module, int line, const char* msg), {
  if (typeof globalThis.wrenError === 'function')
    globalThis.wrenError(type, UTF8ToString(module), line, UTF8ToString(msg));
});

static void writeFn(WrenVM* vm, const char* text)
{
  (void)vm;
  jsWrite(text);
}

static void errorFn(WrenVM* vm, WrenErrorType type, const char* module,
                    int line, const char* message)
{
  (void)vm;
  jsError((int)type, module, line, message);
}

static WrenForeignMethodFn bindForeignMethod(WrenVM* vm, const char* module,
    const char* className, bool isStatic, const char* signature)
{
#if WREN_OPT_RANDOM
  if (strcmp(module, "random") == 0)
  {
    return wrenRandomBindForeignMethod(vm, className, isStatic, signature);
  }
#endif
#if WREN_OPT_META
  if (strcmp(module, "meta") == 0)
  {
    return wrenMetaBindForeignMethod(vm, className, isStatic, signature);
  }
#endif
  return NULL;
}

static WrenForeignClassMethods bindForeignClass(WrenVM* vm,
    const char* module, const char* className)
{
  WrenForeignClassMethods methods;
  methods.allocate = NULL;
  methods.finalize = NULL;

#if WREN_OPT_RANDOM
  if (strcmp(module, "random") == 0)
  {
    return wrenRandomBindForeignClass(vm, module, className);
  }
#endif
  return methods;
}

EMSCRIPTEN_KEEPALIVE
int wrenWasmInit()
{
  if (wasmVM != NULL) return 0;

  WrenConfiguration config;
  wrenInitConfiguration(&config);
  config.writeFn = writeFn;
  config.errorFn = errorFn;
  config.bindForeignMethodFn = bindForeignMethod;
  config.bindForeignClassFn = bindForeignClass;
  config.initialHeapSize = 1024 * 1024 * 32;

  wasmVM = wrenNewVM(&config);
  return wasmVM != NULL ? 0 : -1;
}

// Interprets [source] as a fresh module ("main<N>") so repeated runs do not
// collide with variables declared by previous runs. Returns the
// WrenInterpretResult code (0 = success).
EMSCRIPTEN_KEEPALIVE
int wrenWasmRun(const char* source)
{
  if (wasmVM == NULL && wrenWasmInit() != 0) return -1;

  char module[32];
  snprintf(module, sizeof(module), "main%d", runCounter++);

  WrenInterpretResult result = wrenInterpret(wasmVM, module, source);
  return (int)result;
}

EMSCRIPTEN_KEEPALIVE
void wrenWasmFree()
{
  if (wasmVM != NULL)
  {
    wrenFreeVM(wasmVM);
    wasmVM = NULL;
  }
}

#ifndef WREN_CLI_PLUGIN_H
#define WREN_CLI_PLUGIN_H

#include "wren.h"

// Attempts to bind a foreign method implemented by a plugin shared library.
//
// Convention: for a foreign method `signature` declared in `className` of
// module `module`, the CLI looks for a shared library named `<module>.dll`
// (or `.so`/`.dylib`) reachable through the normal library search path, then
// resolves the export:
//
//     wrenf_<module>_<class>_<isStatic:i|s>_<sanitized signature>
//
// where the signature has every non-alphanumeric character replaced by '_'.
// For example, `add(_,_ )` becomes `wrenf_engine_Vec3_i_add_____`.
//
// The exported symbol must be a function with the WrenForeignMethodFn
// signature. Foreign class allocators use `wrenfc_`/`wrenffd_` prefixes.
//
// Returns the bound method, or NULL if no plugin provides it.
WrenForeignMethodFn bindPluginForeignMethod(WrenVM* vm, const char* module,
    const char* className, bool isStatic, const char* signature);

// Attempts to bind a foreign class's allocate/finalize pair from a plugin.
WrenForeignClassMethods bindPluginForeignClass(WrenVM* vm, const char* module,
    const char* className);

#endif

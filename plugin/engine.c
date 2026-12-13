// Example Wren plugin: a native Vec3 class for the "engine" module.
//
// This file is compiled into engine.dll (or engine.so) and placed next to
// engine.wren inside wren_modules/engine/. The Wren CLI loads it on demand
// when a foreign method of module "engine" cannot be found.
//
// Export naming convention (see cli/plugin.c):
//   wrenfc_<module>_<class>          -> foreign class allocator
//   wrenffd_<module>_<class>          -> foreign class finalizer
//   wrenf_<module>_<class>_<i|s>_<signature>
//                                     -> foreign method ('i' instance,
//                                        's' static); every non-alphanumeric
//                                        character in the signature becomes '_'

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wren.h"

// Every plugin entry point must be exported from the shared library.
#ifdef _WIN32
  #define PLUGIN_EXPORT __declspec(dllexport)
#else
  #define PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

typedef struct
{
  double x;
  double y;
  double z;
} Vec3;

static Vec3* vec3(WrenVM* vm, int slot)
{
  return (Vec3*)wrenGetSlotForeign(vm, slot);
}

// <allocate>: creates the raw foreign object. Arguments are not available
// here; initialization happens in new_.
PLUGIN_EXPORT void wrenfc_engine_Vec3(WrenVM* vm)
{
  Vec3* v = (Vec3*)wrenSetSlotNewForeign(vm, 0, 0, sizeof(Vec3));
  v->x = v->y = v->z = 0.0;
}

// <finalize>: the foreign data itself is GC-managed, so there is nothing to
// release here. A real plugin would close handles, free native resources,
// etc.
PLUGIN_EXPORT void wrenffd_engine_Vec3(void* data)
{
  (void)data;
}

// static new_(x, y, z)
PLUGIN_EXPORT void wrenf_engine_Vec3_s_new________(WrenVM* vm)
{
  Vec3* v = (Vec3*)wrenSetSlotNewForeign(vm, 0, 0, sizeof(Vec3));
  v->x = wrenGetSlotDouble(vm, 1);
  v->y = wrenGetSlotDouble(vm, 2);
  v->z = wrenGetSlotDouble(vm, 3);
}

// foreign x / x=(_)
PLUGIN_EXPORT void wrenf_engine_Vec3_i_x(WrenVM* vm)
{
  wrenSetSlotDouble(vm, 0, vec3(vm, 0)->x);
}

PLUGIN_EXPORT void wrenf_engine_Vec3_i_x____(WrenVM* vm)
{
  vec3(vm, 0)->x = wrenGetSlotDouble(vm, 1);
}

PLUGIN_EXPORT void wrenf_engine_Vec3_i_y(WrenVM* vm)
{
  wrenSetSlotDouble(vm, 0, vec3(vm, 0)->y);
}

PLUGIN_EXPORT void wrenf_engine_Vec3_i_y____(WrenVM* vm)
{
  vec3(vm, 0)->y = wrenGetSlotDouble(vm, 1);
}

PLUGIN_EXPORT void wrenf_engine_Vec3_i_z(WrenVM* vm)
{
  wrenSetSlotDouble(vm, 0, vec3(vm, 0)->z);
}

PLUGIN_EXPORT void wrenf_engine_Vec3_i_z____(WrenVM* vm)
{
  vec3(vm, 0)->z = wrenGetSlotDouble(vm, 1);
}

// foreign dot(other)
PLUGIN_EXPORT void wrenf_engine_Vec3_i_dot___(WrenVM* vm)
{
  Vec3* a = vec3(vm, 0);
  Vec3* b = vec3(vm, 1);
  wrenSetSlotDouble(vm, 0, a->x * b->x + a->y * b->y + a->z * b->z);
}

// foreign length()
PLUGIN_EXPORT void wrenf_engine_Vec3_i_length__(WrenVM* vm)
{
  Vec3* a = vec3(vm, 0);
  wrenSetSlotDouble(vm, 0, sqrt(a->x * a->x + a->y * a->y + a->z * a->z));
}

// foreign toString()
PLUGIN_EXPORT void wrenf_engine_Vec3_i_toString(WrenVM* vm)
{
  Vec3* a = vec3(vm, 0);
  char buf[128];
  snprintf(buf, sizeof(buf), "Vec3(%.2f, %.2f, %.2f)", a->x, a->y, a->z);
  wrenSetSlotString(vm, 0, buf);
}

// static distance_(a, b)
PLUGIN_EXPORT void wrenf_engine_Vec3_s_distance______(WrenVM* vm)
{
  Vec3* a = vec3(vm, 1);
  Vec3* b = vec3(vm, 2);
  double dx = a->x - b->x;
  double dy = a->y - b->y;
  double dz = a->z - b->z;
  wrenSetSlotDouble(vm, 0, sqrt(dx * dx + dy * dy + dz * dz));
}

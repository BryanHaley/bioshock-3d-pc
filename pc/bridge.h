// What the game's own headers need on a PC in place of the phone and its compiler.
#ifndef BRIDGE_H
#define BRIDGE_H

#include <math.h>
#include <string.h>
#undef NULL
#define NULL 0

// The ARM compiler never lines up anything on more than 4 bytes.
#pragma pack(4)

// Stands where the original's code began. The word before it leads to the phone's helper functions.
extern "C" char *game_start_area[2];
#define game_start (&game_start_area[1])

// The module's constants and variables, at the same distances as in the original.
extern unsigned char game_data[];

// A destructor has two entries in a table with GCC and Clang, and one with Visual C++ and the phone's compiler.
#ifdef _MSC_VER
#define EXTRA_ENTRIES 0
#else
#define EXTRA_ENTRIES 1
#endif

int CallMethod(void *method, void *object, const int *arguments);

// A method found through a table. It may be called with more or fewer arguments than it has, as on ARM.
template <class Result> struct Method {
  void *address;
  template <class T> static int Number(T value) {
    static_assert(sizeof(T) <= 4, "this argument needs more than one register");
    return (int)value;
  }
  template <class Object, class... Arguments> Result operator()(Object object, Arguments... arguments) const {
    const int all[12] = {Number(arguments)...};
    return (Result)CallMethod(address, (void *)object, all);
  }
};

// On a PC a table holds the methods' addresses, not their distances.
#ifdef _MSC_VER
#define TABLE_ENTRY(object, method) AT(void *, AT(int, object, 0), method)
#else
#define TABLE_ENTRY(object, method) AT(void *, AT(int, object, 0), (method) + ((method) != 0 ? 4 : 0))
#endif
#define VCALL(object, method) (Method<int>{TABLE_ENTRY(object, method)})
#define VCALL_VOID(object, method) (Method<void>{TABLE_ENTRY(object, method)})
#define METHOD_ADDRESS(entry, table) (entry)
#define METHOD(address) (Method<int>{(void *)(address)})

struct InPlace {};
inline void *operator new(size_t, void *place, InPlace) { return place; }
inline void operator delete(void *, void *, InPlace) {}
#define CONSTRUCT(object, type, arguments) (new ((void *)(object), InPlace()) type arguments)

#define GET_POSITION(entity, result) (*(Vec3 *)(result) = ((Entity *)(entity))->GetPosition())

#define DATA(type, name, offset) static type &name = *(type *)(game_data + offset)
#define DATA_ARRAY(type, name, offset) static type(&name)[] = *(type(*)[])(game_data + offset)

#include "routines.h"

#endif

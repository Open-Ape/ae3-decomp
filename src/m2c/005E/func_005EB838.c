#include "common.h"
#include "m2c_macros.h"

typedef struct { u8 bytes[4]; } Handle;
typedef struct { s128 a, b; } Name;
typedef int Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
extern const char D_00719B60[];
Name *Octaword_fromText(Name *, const char *);
Handle *func_00165578(Handle *, const Name *, s128);

static inline s128 point(s128 v)
{
    s128 packed;

    /* matching device: pack the homogeneous coordinate from a scalar. */
    __asm__("ppacw %0,%1,%2" : "=&r"(packed) : "r"(0x3F800000), "r"(v));
    s128 zw = (s128)__builtin_mips5900_prot3w((Vec)packed);
    return (s128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

void func_005EB838(void *self)
{
    Handle handle;
    Name name;
    s32 frame = ++M2C_FIELD(self, s32 *, 0xC20);
    if (M2C_FIELD(self, u8 *, 0xC0C) && frame == 1) {
        s128 position = M2C_FIELD(self, s128 *, 0x30);
        Octaword_fromText(&name, D_00719B60);
        s128 pos = point(position);
        func_00165578(&handle, &name, pos);
        M2C_FIELD(self, Handle *, 0xC24) = handle;
        Octaword_fromText(&name, D_00719B60);
        func_00165578(&handle, &name, pos);
        M2C_FIELD(self, Handle *, 0xC28) = handle;
    }
}

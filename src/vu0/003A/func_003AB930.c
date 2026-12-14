#include "common.h"

/* Converts four signed 16-bit fixed-point values (15 fraction bits) to floats. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

void func_003AB930(v4sf *out, u128 packed)
{
    register v4si w asm("$14"); /* matching device: register pins */
    register v4sf v asm("vf4");

    w = (v4si)__builtin_mips5900_pextlh((v8hi)(u128)0, (v8hi)packed);
    w = __builtin_mips5900_psllw(w, 16);
    w = __builtin_mips5900_psraw(w, 16);
    v = (v4sf)w;
    v = __builtin_mips5900_vitof15(15, v, v);
    *out = v;
}

#include "common.h"

/* Converts four signed 16-bit fixed-point values (15 fraction bits) to floats. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* Converts a packed rotation, four signed 16-bit fractions, into floats from -1 to 1, while a key of a motion file is
 * read. */
void i3d_unpackRotation(v4sf *out, u64 packed)
{
    register v4si w asm("$14"); /* matching device: register pins */
    register v4sf v asm("vf4");

    /* matching device: pextlh as asm takes the doubleword as it is; a cast to 128 bits would add a pcpyld. */
    __asm__("pextlh %0,$0,%1" : "=r"(w) : "r"(packed));
    w = __builtin_mips5900_psllw(w, 16);
    w = __builtin_mips5900_psraw(w, 16);
    v = (v4sf)w;
    v = __builtin_mips5900_vitof15(15, v, v);
    *out = v;
}

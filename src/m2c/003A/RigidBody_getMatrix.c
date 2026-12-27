#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

void *Matrix_fromQuaternion(void *, u128);

typedef struct {
    u128 a;
    v4si b;
} Src;

typedef struct {
    u8 pad[0x30];
    v4si w;
} Dst;

/* the game's inline SetW: replaces lane w of v */
static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

/* Gives rotation and position of the body as one matrix, for example to place the model of the vehicle. */
void RigidBody_getMatrix(Src *src, Dst *dst)
{
    Matrix_fromQuaternion(dst, src->a);
    dst->w = SetW(src->b, 1.0f);
}

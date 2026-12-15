#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

typedef struct { u8 pad[0x10]; v4si f10; u8 pad2[0x2C]; f32 f4C; } T;
typedef struct { u8 pad[8]; char *f8; } S;
char *func_00354868(char *);

v4si func_003336D0(S *p) {
    T *t = (T *)func_00354868(p->f8);
    return SetY(t->f10, t->f4C);
}

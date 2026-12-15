#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

typedef struct { v4sf r[3]; v4si r3; } M;
typedef struct { u8 pad[0x20]; v4si q20; u128 q30; v4sf v40; } S;
void func_00441F40(M *);
void func_00359E74(M *, u128);

M *func_002721C4(M *m, S *s) {
    v4sf k;
    func_00441F40(m);
    func_00359E74(m, s->q30);
    k = s->v40;
    m->r[0] = __builtin_mips5900_vmulbc(7, m->r[0], k, 1, m->r[0]);
    m->r[1] = __builtin_mips5900_vmulbc(7, m->r[1], k, 2, m->r[1]);
    m->r[2] = __builtin_mips5900_vmulbc(7, m->r[2], k, 4, m->r[2]);
    m->r3 = SetW(s->q20, 1.0f);
    return m;
}

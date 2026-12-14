#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

extern "C" void func_00441F40(void *);
extern "C" void func_0035A1CC(void *, void *, const void *);

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

struct B_0015DEBC {
    v4si x, y, z, w;
    v4si key;
    B_0015DEBC(const void *);
};

B_0015DEBC::B_0015DEBC(const void *p)
{
    func_00441F40(this);
    func_0035A1CC(this, &key, p);
    w = SetW(w, 1.0f);
}

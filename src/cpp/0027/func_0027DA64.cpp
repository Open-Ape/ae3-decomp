#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetX(u128 v, f32 x)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(x), "r"((v4si)v)); /* matching device: asm helper */
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

struct Obj_0027DA64 {
    u8 pad0[0x70];
    f32 f70;
    f32 f74;
};

extern "C" {
extern const char D_006ED9F0[];
extern const char D_006EDA00[];
int strcmp(const char *, const char *);
u128 func_0027DA64(Obj_0027DA64 *o, const char *name);
}

u128 func_0027DA64(Obj_0027DA64 *o, const char *name)
{
    u128 v = 0;
    if (strcmp(name, D_006ED9F0) == 0) {
        return SetX(v, o->f70);
    }
    if (strcmp(name, D_006EDA00) == 0) {
        return SetX(v, o->f74);
    }
    return v;
}

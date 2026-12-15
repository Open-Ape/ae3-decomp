#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: pceqw result reduction */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}
struct Name_004C3448 {
    v4si a, b;
    bool operator==(const Name_004C3448 &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};
struct Obj_004C3448 {
    s32 pad0;
    Name_004C3448 *name;
    bool found;
};
extern "C" Name_004C3448 *func_0027219C(s32);
extern "C" void func_004C3448(Obj_004C3448 *self, s32 id)
{
    Name_004C3448 *n = self->name;
    if (*n == *func_0027219C(id)) {
        self->found = true;
    }
}

#include "common.h"
typedef int v4si __attribute__((mode(V4SI)));
typedef short v8hi __attribute__((mode(V8HI)));

extern "C" v4si D_006CF450;

/* Retail pceqw / ppach / nor / sltiu: the EE builtins for pceqw and ppach, then the nor+sltiu flag as asm. */
static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    s64 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(p));
    return r;
}

struct EnemyEntity {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10();
    virtual void *f11(v4si name);
};

/* Returns self + 0x60 when the 16-byte name matches D_006CF450, else forwards the name to virtual slot 11.
 * a1 must reach the call (it stays live in $a1), or the compare reuses $a1 and the registers differ. */
extern "C" void *EnemyEntity_query(EnemyEntity *self, v4si name)
{
    if (Eq128(name, D_006CF450)) return (u8 *)self + 0x60;
    return self->f11(name);
}

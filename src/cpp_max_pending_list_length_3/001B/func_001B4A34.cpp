/* matching device: --param max-pending-list-length=3 preserves the load order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(u128 a, u128 b)
{
    s32 r;
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    /* matching device: reduce all four equality lanes to a single flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    struct { u128 a, b; } v;
    bool operator==(const Name &o) const { return Eq128(v.a, o.v.a) && Eq128(v.b, o.v.b); }
};

struct Ent_001B4A34 {
    u8 pad0[0x34];
    void *unk34;
};
struct Obj_001B4A34 {
    u8 pad0[0x4];
    Ent_001B4A34 *ent;
};

extern "C" const Name D_006D5750;
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" void *func_00181858(const Name &) throw();

extern "C" void func_001B4A34(Obj_001B4A34 *self, s32 argc, const char **argv)
{
    if (argc != 0) {
        Name n = Octaword_fromText(argv[0]);
        /* matching device: keep the two literal loads on the same base register. */
        const Name *base = &D_006D5750;
        Name lit;
        lit.v.a = ((volatile const u128 *)base)[0];
        lit.v.b = ((volatile const u128 *)base)[1];

        if (n == lit) {
            Ent_001B4A34 *e = self->ent;
            e->unk34 = func_00181858(Octaword_fromText(argv[1]));
        }
    }
}

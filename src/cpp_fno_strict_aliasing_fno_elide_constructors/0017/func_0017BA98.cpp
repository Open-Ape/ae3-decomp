/* matching device: -fno-strict-aliasing -fno-elide-constructors preserves the instruction order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: reduce the packed comparison to a scalar. */
static inline s32 Eq128(u128 a, u128 b)
{
    s32 r;
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    struct { u128 a, b; } v;
    bool operator==(const Name &o) const { return Eq128(v.a, o.v.a) && Eq128(v.b, o.v.b); }
};

struct Thing_0017BA98 {
    u8 pad0[0x20];
    Name name;
    bool Is(const Name &n) const { return Eq128(name.v.a, n.v.a) && Eq128(name.v.b, n.v.b); }
};
struct Data_0017BA98 {
    u8 pad0[0x10];
    Thing_0017BA98 *unk10;
    void *unk14;
};
struct Obj_0017BA98 {
    u8 pad0[0x8];
    Data_0017BA98 *unk8;
};

extern "C" void *D_00732080;
extern "C" const Name D_006CEFF0;
extern "C" void func_00276F68(void *, void *, s32, s32);
extern "C" void func_00177F70(Obj_0017BA98 *);

extern "C" void func_0017BA98(void *a0, void *a1, Obj_0017BA98 *self)
{
    func_00276F68(self->unk8->unk14, &D_00732080, 0, 0);
    Thing_0017BA98 *t = self->unk8->unk10;
    Name n = D_006CEFF0;
    if (t->Is(n)) {
        func_00177F70(self);
    }
}

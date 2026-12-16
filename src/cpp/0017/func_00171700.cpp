#include "common.h"

typedef int Words __attribute__((mode(V4SI)));
struct V { u128 v; V(u128 x) : v(x) {} };
struct Body_00171700 {
    u8 pad0[0x40];
    u128 unk40;
    u128 unk50;
};
struct Obj_00171700 {
    u8 pad0[0x34];
    Body_00171700 *body;
    u8 pad38[0x7AC - 0x38];
    u8 unk7AC[0x7C8 - 0x7AC];
    bool unk7C8;
    bool unk7C9;
    u8 pad7CA[0x800 - 0x7CA];
    u128 unk800;
    u8 pad810[0xBC0 - 0x810];
    u8 unkBC0[0x10];
};

extern "C" bool D_006354E9;
extern "C" bool D_006354E0;
extern "C" s128 func_0017042C(Obj_00171700 *);
extern "C" void func_00184520(void *, const V &, const V &, const V &);
extern "C" Words func_0016F584(const V &);
extern "C" void *func_00275FF8(Body_00171700 *);
extern "C" int func_0018BFA4(void *, void *);

extern "C" s32 func_00171700(Obj_00171700 *self)
{
    u8 *m = self->unk7AC;
    bool v = false;
    if (D_006354E9) {
        v = D_006354E0 == 0;
    }
    self->unk7C8 = v;
    self->unk7C9 = true;
    {
        Body_00171700 *b = self->body;
        V dir = b->unk50;
        V pos = b->unk40;
        V c = func_0017042C(self);
        func_00184520(m, pos, dir, c);
    }
    self->unk800 = (u128)func_0016F584(func_0017042C(self));
    func_0018BFA4(self->unkBC0, func_00275FF8(self->body));
    return 0;
}

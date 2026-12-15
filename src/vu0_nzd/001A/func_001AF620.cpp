#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Actor_001AF620 {
    virtual void f0();
    virtual void f1();
    virtual s32 state();
};
struct Ent_001AF620 {
    u8 pad0[0x4];
    Actor_001AF620 *actor;
    u8 pad1[0x6E0 - 0x8];
    v4sf unk6E0;
};
struct Obj_001AF620 {
    u8 pad0[0x4];
    Ent_001AF620 *ent;
};
struct Arg_001AF620 {
    u8 pad0[0x10];
    void *unk10;
};

extern "C" v4sf func_0021B458(void *, s32);

extern "C" void func_001AF620(Obj_001AF620 *self, Arg_001AF620 *arg, s32 a2, s32 idx)
{
    if (self->ent->actor->state() != 3) {
        void *m = arg->unk10;
        v4sf a = func_0021B458(m, (idx + 1) % 3);
        v4sf b = func_0021B458(m, (idx + 2) % 3);
        v4sf s = __builtin_mips5900_vadd(15, a, b, s);
        self->ent->unk6E0 = __builtin_mips5900_vmulf(15, s, 0.5f, s);
    }
}

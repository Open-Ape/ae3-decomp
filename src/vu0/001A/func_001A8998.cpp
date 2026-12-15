#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Actor_001A8998 {
    virtual void f0();
    virtual void f1();
    virtual s32 state();
};
struct Body_001A8998 {
    u8 pad0[0x40];
    v4sf pos;
    v4sf dir;
};
struct Ent_001A8998 {
    u8 pad0[0x4];
    Actor_001A8998 *actor;
    u8 pad1[0x48 - 0x8];
    Body_001A8998 *body;
    u8 pad2[0x4C4 - 0x4C];
    u8 unk4C4[0x7A0 - 0x4C4];
    v4sf unk7A0;
    u8 pad3[0x7C4 - 0x7B0];
    s32 unk7C4;
    u8 pad4[0x7D4 - 0x7C8];
    bool unk7D4;
};
struct Obj_001A8998 {
    u8 pad0[0x4];
    Ent_001A8998 *ent;
};

extern "C" u8 D_007347A0[];
extern "C" s32 func_0018B5E8(void *, s32);
extern "C" void func_00276F68(Body_001A8998 *, void *, s32, s32);

extern "C" void func_001A8998(Obj_001A8998 *self)
{
    if (self->ent->actor->state() == 4) {
        Ent_001A8998 *e = self->ent;
        if (!e->unk7D4) {
            /* matching device: body pointer and scale bits share t7, scale pinned to vf3 */
            register Body_001A8998 *b asm("t7") = e->body;
            v4sf pos = b->pos;
            v4sf dir = b->dir;
            register f32 s asm("t7") = 50.0f;
            register v4sf k asm("vf3");
            __asm__("qmtc2 %1,%0" : "=j"(k) : "r"(s));
            dir = __builtin_mips5900_vmulbc(15, dir, k, 1, dir);
            e->unk7A0 = __builtin_mips5900_vadd(15, pos, dir, pos);
            func_0018B5E8(e->unk4C4, 3);
            func_00276F68(self->ent->body, D_007347A0, 0, 0);
            e = self->ent;
            e->unk7D4 = true;
            e->unk7C4 = 0;
        }
    }
}

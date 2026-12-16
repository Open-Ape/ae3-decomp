/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"

struct Owner {
    u8 pad[4];
    s32 id;
};

struct Obj {
    void *vtbl;
    u8 pad004[0x179];
    bool f17D;
    u8 pad17E[0x16];
    Owner *owner;
    u8 pad198;
    bool f199;
    u8 pad19A[2];
    s32 f19C;
    s32 f1A0;
    u8 pad1A4[0xC];
};

extern "C" {
extern char D_006B2090[];
void func_0034C9A8(Obj *, s32);
}

extern "C" Obj *func_00328EFC(Owner *owner)
{
    Obj *o = (Obj *)operator new(sizeof(Obj));
    func_0034C9A8(o, owner->id);
    o->vtbl = D_006B2090;
    o->owner = owner;
    o->f19C = 0;
    o->f1A0 = 0;
    bool on = true;
    /* matching device: materialize each flag separately. */
    __asm__("" : "+r"(on));
    o->f199 = on;
    o->f17D = true;
    return o;
}

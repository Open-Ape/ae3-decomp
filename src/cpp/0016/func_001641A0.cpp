#include "common.h"

typedef struct List_001641A0 {
    struct List_001641A0 *next;
} List_001641A0;

typedef struct Obj_001641A0 {
    u8 pad0[0xB2];
    u16 unkB2;
    u8 pad1[0x11C - 0xB4];
    u8 *unk11C;
    List_001641A0 **unk120;
    u8 pad2[0x138 - 0x124];
    f32 unk138;
} Obj_001641A0;

extern "C" void func_00164240(Obj_001641A0 *, s32);

static inline u8 isPos(Obj_001641A0 *self)
{
    return self->unk138 >= 0.0f;
}

static inline bool isEmpty(Obj_001641A0 *self)
{
    List_001641A0 *h = *self->unk120;
    return h->next == h;
}

extern "C" void func_001641A0(Obj_001641A0 *self)
{
    bool call = false;
    bool arg = false;
    u8 mode = self->unk11C[0xE0];
    u8 pos = isPos(self);

    if (pos) {
        call = true;
        arg = true;
    } else if (mode == 1) {
        call = true;
        arg = true;
    } else if (mode == 2) {
        if (isEmpty(self)) {
            call = true;
            arg = true;
        }
    } else if (mode == 0 && self->unkB2 == 1) {
        if (isEmpty(self)) {
            call = true;
            arg = true;
        }
    } else {
        call = true;
        arg = false;
    }
    if (call) {
        func_00164240(self, arg);
    }
}

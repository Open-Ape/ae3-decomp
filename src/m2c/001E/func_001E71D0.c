#include "common.h"

typedef struct Ctx_001E71D0 {
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    u8 pad1[0x1C - 0x18];
    s32 unk1C;
#ifdef VERSION_SCPS_15096
    u8 pad2[0xB0 - 0x20];
#else
    u8 pad2[0xBC - 0x20];
#endif
    u16 *unkBC;
} Ctx_001E71D0;

typedef struct Obj_001E71D0 {
    u8 pad0[0x18];
    Ctx_001E71D0 *ctx;
} Obj_001E71D0;

void func_001E5CF0(Obj_001E71D0 *, s32);
void func_001E612C(Obj_001E71D0 *, u16, s32);
void func_001E6838(Obj_001E71D0 *);

void func_001E71D0(Obj_001E71D0 *self)
{
    Ctx_001E71D0 *c = self->ctx;
    u16 id;

    switch (c->unk14) {
    case 0:
        func_001E5CF0(self, c->unk10);
        self->ctx->unk14 = 1;
        break;
    case 1:
        id = c->unkBC[c->unk1C];
        if (id != 0) {
            func_001E612C(self, id, 0);
            return;
        }
        func_001E6838(self);
        self->ctx->unk14 = 2;
        break;
    case 2:
        break;
    }
}

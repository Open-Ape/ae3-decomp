#include "common.h"

typedef struct Cfg_00115114 { u8 pad[0xC]; s32 count; } Cfg_00115114;
typedef struct Ent_00115114 {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    f32 unk14;
} Ent_00115114;
typedef struct Obj_00115114 { u8 pad[0x44]; Ent_00115114 *ents[2]; } Obj_00115114;

extern Cfg_00115114 *D_006A59F8;
extern "C" void bzero(void *, unsigned);

extern "C" void func_00115114(Obj_00115114 *self, s32 k)
{
    s32 i;
    bzero(self->ents[k], D_006A59F8->count * 24);
    i = 0;
    goto test;
body:
    self->ents[k][i].unk0 = 0;
    self->ents[k][i].unk8 = 0;
    self->ents[k][i].unkC = 0;
    self->ents[k][i].unk4 = 35.0f;
    self->ents[k][i].unk14 = 60.0f;
    i++;
test:
    if (i < D_006A59F8->count) {
        goto body;
    }
}

#include "common.h"

struct Tbl_00176D30 {
    u8 pad0[0x38];
    s32 *items;
    s32 count;
};
struct Link_00176D30 {
    u8 pad0[0x10];
    void *unk10;
};
struct Sub_00176D30 {
    u8 pad0[0x14];
    Link_00176D30 *link;
    Tbl_00176D30 *tbl;
};
struct Ent_00176D30 {
    u8 pad0[0xB5];
    bool unkB5;
    bool unkB6;
};
struct Obj_00176D30 {
    u8 pad0[0x8];
    Ent_00176D30 *ent;
    u8 padC[0x3B4 - 0xC];
    Sub_00176D30 *sub;
    u8 unk3B8[0x3D8 - 0x3B8];
    s32 unk3D8;
    s32 unk3DC;
    u8 pad3E0[0x43C - 0x3E0];
    s32 unk43C;
    u8 pad440[0x4B0 - 0x440];
    u8 unk4B0[0x4D4 - 0x4B0];
    u8 unk4D4[0x4];
};

extern "C" void func_0018B5E8(void *, s32);
extern "C" void func_004A0F80(void *, s32);

extern "C" s32 func_00176D30(Obj_00176D30 *self)
{
#ifndef VERSION_SCPS_15096
    self->unk43C = 0;
#endif
    u8 *anim = self->unk4B0;
#ifndef VERSION_SCPS_15096
    func_0018B5E8(self->unk4D4, 1);
#endif
    func_004A0F80(anim, 5);
    Ent_00176D30 *e = self->ent;
    Sub_00176D30 *s = self->sub;
    s->link->unk10 = self->unk3B8;
    self->unk3D8 = e->unkB6 ? 10 : 17;
    s32 idx = e->unkB5 ? 8 : 7;
    Tbl_00176D30 *t = s->tbl;
    s32 *out = &self->unk3DC;
    *out = (idx >= 0 && idx < t->count) ? t->items[idx] : 0;
    func_004A0F80(anim, 4);
    return 0;
}

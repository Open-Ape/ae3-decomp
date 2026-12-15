#include "common.h"

struct Item_0015D474;
struct Item_0015D474 {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    Item_0015D474 *unk2C;
};

struct Obj_0015D474 {
    u8 pad0[0x40];
    bool unk40;
    bool unk41;
    s32 unk44;
    Item_0015D474 *item;
};

extern "C" {
void *_Znwj(unsigned int) throw();
void func_0049BCDC(Item_0015D474 *, s32) throw();
void func_0015D7EC(Obj_0015D474 *) throw();
}

extern "C" void func_0015D474(Obj_0015D474 *self, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    Item_0015D474 *prev = self->item;
    Item_0015D474 *it = (Item_0015D474 *)_Znwj(0x54);
    func_0049BCDC(it, e);
    self->item = it;
    self->unk44 = 0;
    it->unk2C = prev;
    it->unk1C = b;
    it->unk20 = c;
    it->unk24 = d;
    it->unk18 = a;
    self->unk40 = 0;
    self->unk41 = 0;
    self->item->unk28 = 0;
    func_0015D7EC(self);
}

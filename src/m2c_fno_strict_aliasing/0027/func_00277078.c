#include "common.h"

typedef struct {
    u32 flags;
    u8 pad4[0x10];
    s32 x14;
} Reg;

typedef struct {
    u8 pad0[4];
    s32 x4;
    Reg *reg;
} Sub;

typedef struct {
    s32 x0;
    Sub sub;
    u8 pad10[0x4C - 0x10];
} Ent;

typedef struct {
    u8 pad[0xDC];
    Ent ent[2];
} Obj;

void func_00277078(Obj *self, s32 mode, u32 idx)
{
    if (idx < 2) {
        if (mode == 0) {
            Ent *e = (Ent *)((u8 *)(idx * sizeof(Ent) + (u32)self) + 0xDC);
            Sub *s = &e->sub;
            s->reg->flags &= ~0x80;
            s->reg->flags &= ~0x40;
            e->x0 = 0;
            e->sub.x4 = 0;
        }
        if (mode == 1) {
            Ent *e = (Ent *)((u8 *)(idx * sizeof(Ent) + (u32)self) + 0xDC);
            Sub *s = &e->sub;
            s->reg->flags |= 0x10;
            s->reg->flags &= ~8;
            s->reg->x14 = 0;
        }
    }
}

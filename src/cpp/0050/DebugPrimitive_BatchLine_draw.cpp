#include "common.h"

struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};

extern "C" {
extern s32 D_00649300;
extern u8 D_006493A0[];
u64 *dmaPacket_addColoredLineStrip(void *, s32, s32, s32, s32, void *, Name, s32);
}

struct Obj {
    u8 pad0[0x10];
    Name name;
};

/* Adds the line between its two points in the shared color of the series to the drawing packet. */
extern "C" u64 *DebugPrimitive_BatchLine_draw(Obj *self, void *target)
{
    s32 g = D_00649300;
    return dmaPacket_addColoredLineStrip(target, g, 0, 2, 0, D_006493A0, self->name, 0);
}

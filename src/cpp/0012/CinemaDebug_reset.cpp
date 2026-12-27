#include "common.h"

struct Obj_00126680 {
    bool b0;
    u8 pad1[3];
    s32 i4;
    bool b8;
    u8 pad9[3];
    s32 iC;
    bool b10;
    bool b11;
    u8 pad12[2];
    s32 i14;
    bool b18;
    u8 pad19[3];
    bool b1C;
    u8 pad1D[3];
    s32 i20;
    s32 i24;
    s32 i28;
    bool b2C;
    u8 pad2D[3];
    s32 i30;
    bool b34;
    bool b35;
    bool b36;
    u8 pad37[1];
    s32 i38;
    bool b3C;
    u8 pad3D[3];
    s32 tab[16];
    bool b80;
    bool b81;
    u8 pad82[2];
    s32 i84;
    bool b88;
    bool b89;
    u8 pad8A[2];
    s32 i8C;
    bool b90;
    u8 pad91[3];
    s32 i94;
    bool b98;
    u8 pad99[3];
    s32 i9C;
};

extern "C" s32 D_00631A78[16];

/* Puts all settings of the debug tool to their defaults: tests off, display time 8, the sixteen listed monkeys from a
 * table. */
extern "C" void CinemaDebug_reset(Obj_00126680 *p)
{
    s32 i;
    p->b0 = 0;
    p->i14 = 8;
    p->b8 = 0;
    p->b18 = 0;
    p->b10 = 1;
    p->i4 = 0;
    p->iC = 0;
    p->b11 = 0;
    p->b34 = 0;
    p->b1C = 0;
    p->i20 = 0;
    p->i24 = 0;
    p->i28 = 0;
    p->b2C = 0;
    p->i30 = 0;
    p->b35 = 0;
    p->b36 = 0;
    p->b3C = 0;
    p->i38 = 0;
    for (i = 0; i < 16; i++) {
        u8 *e = (u8 *)p + i * 4;
        *(s32 *)(e + 0x40) = D_00631A78[i];
    }
    p->i84 = 1;
    p->b80 = 0;
    p->b81 = 0;
    p->i94 = 20;
    p->b88 = 0;
    p->b89 = 0;
    p->i8C = 0;
    p->b90 = 0;
    p->b98 = 0;
    p->i9C = 0;
}

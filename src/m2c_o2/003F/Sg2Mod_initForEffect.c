#include "common.h"

typedef struct Ch {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    s32 x38;
    s32 x3C;
    s32 x40;
    s16 x44;
    s16 x46;
    s32 x48;
    s32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s16 x5C;
    s16 x5E;
    s16 x60;
    s16 x62;
    u8 x64;
    u8 x65;
    u8 x66;
    u8 x67;
    s32 x68;
    s32 x6C;
} Ch;

typedef struct Work {
    s32 x0;
    s32 x4[3];
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    s32 x38;
    s32 x3C;
    s32 x40;
    s32 x44;
    s32 x48;
    u8 pad4C[0x64 - 0x4C];
    s32 x64;
    s8 x68;
    u8 pad69[0x2B0 - 0x69];
    s32 x2B0;
    Ch ch[16];
} Work;

Work *sh_getPointer(s32);

/* Sets a player and its 16 channels to the start values for a sound effect. */
void Sg2Mod_initForEffect(s32 arg0)
{
    Work *w = sh_getPointer(arg0);
    s32 i;

    w->x38 = 0;
    w->x2B0 = 1;
    w->x68 = -0x80;
    w->x2C = 0x7F;
    w->x14 = 2;
    w->x30 = 0x7F;
    w->x34 = 0;
    w->x40 = 0x40;
    w->x24 = 0;
    w->x28 = 0;
    w->x0 = -1;
    w->x1C = 0;
    w->x20 = 0;
    w->x48 = 0x1000;
    w->x44 = 0;
    w->x64 = 0;
    w->x10 = 0;
    for (i = 0; i < 16; i++) {
        Ch *c = &w->ch[i];
        c->x0 = arg0;
        c->x4 = 0;
        c->x8 = 0xFF;
        c->xC = 0x40;
        c->x10 = 0;
        c->x14 = 0x64;
        c->x20 = 0x7F;
        c->x24 = 0;
        c->x30 = 0;
        c->x34 = 0x40;
        c->x64 = 0;
        c->x65 = 0;
        c->x66 = 0;
        c->x67 = 0;
        c->x48 = 0x1000;
        c->x68 = 0;
        c->x6C = 0;
        c->x5C = 0;
        c->x5E = 0;
        c->x60 = 0;
        c->x62 = 0;
        c->x38 = 0;
        c->x3C = 0;
        c->x4C = 0;
        c->x50 = 0;
        c->x54 = 0;
        c->x58 = 0;
        c->x46 = 1;
        c->x44 = 1;
    }
}

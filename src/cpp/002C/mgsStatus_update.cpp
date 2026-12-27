#include "common.h"

struct S {
    u8 pad[0x20]; u8 a20[0x94]; u8 aB4[0x184]; u8 a238[0x60];
    u32 f298 : 1; u32 : 31; u8 pad2[4]; s32 h2A0; u8 pad3[4]; s32 h2A8; s32 h2AC; s32 h2B0; s32 *h2B4; s32 *h2B8; s32 h2BC;
    bool Flag() const { return f298; }
};

extern "C" {
void mgsStatus_drawAlert(s32, void *);
void mgsStatus_drawWeapons(s32, void *, s32, s32);
void mgsStatus_drawHealth(s32, void *, s32);
void Layout_setFlags(s32, s32);

/* Draws the whole status display of Mesal Gear Solid once per frame unless it is hidden. */
void mgsStatus_update(S *p)
{
    if (p->Flag()) {
        return;
    }
    mgsStatus_drawAlert(p->h2B0, p->a20);
    mgsStatus_drawWeapons(p->h2A0, p->aB4, p->h2BC, *p->h2B8);
    mgsStatus_drawHealth(p->h2A8, p->a238, *p->h2B4);
    Layout_setFlags(p->h2AC, 8);
}
}

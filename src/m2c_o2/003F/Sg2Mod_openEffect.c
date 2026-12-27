#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x50 - 0x1C];
    s32 f50;
    s32 f54;
    s32 f58;
    void *f5C;
    s32 f60;
} Sg2Ent;

extern u8 D_0069DE68[];
s32 vab_isOpen(s32);
s32 Sg2Mod_allocate(void);
s32 sh_isValid(s32);
Sg2Ent *sh_getPointer(s32);
s32 Sg2Mod_initForEffect(s32);
s32 vab_getSpuAddress(s32, s32 *, s32 *);
s32 vab_getVibratoWaves(s32, s32 *, void **);
s32 vab_getVelocityTable(s32, s32 *);
s32 Sg2Mod_effectOpened(Sg2Ent *);

/* Creates a player for a sound effect with a sound bank and a core, and returns its handle or -1. */
s32 Sg2Mod_openEffect(s32 arg0, s32 arg1) {
    s32 h;
    Sg2Ent *p;

    if (vab_isOpen(arg0) == 0) {
        return -1;
    }
    h = Sg2Mod_allocate();
    if (sh_isValid(h) != 0) {
        p = sh_getPointer(h);
        Sg2Mod_initForEffect(h);
        p->f18 = arg1;
        vab_getSpuAddress(arg0, &p->fC, &p->f8);
        p->f0 = arg0;
        p->f60 = vab_getVibratoWaves(arg0, &p->f58, &p->f5C);
        if (p->f58 < 0) {
            p->f5C = D_0069DE68;
        }
        p->f54 = vab_getVelocityTable(arg0, &p->f50);
        Sg2Mod_effectOpened(p);
    }
    return h;
}

#include "common.h"

s32 vab_isOpen(s32);
s32 Sg2Mod_allocate(void);
s32 sh_isValid(s32);
s32 *sh_getPointer(s32);
s32 Sg2Mod_initForMusic(s32);
s32 vab_getSpuAddress(s32, s32 *, s32 *);
s32 vab_getVibratoWaves(s32, s32 *, s32 *);
s32 vab_getVelocityTable(s32, s32 *);
extern s32 D_0069DE68;

/* Creates a player for a piece of music with a sound bank and a core, and returns its handle or -1. */
s32 Sg2Mod_openMusic(s32 arg0, s32 arg1) {
    s32 h;
    s32 *p;

    if (vab_isOpen(arg0) == 0) {
        return -1;
    }
    h = Sg2Mod_allocate();
    if (sh_isValid(h) != 0) {
        p = sh_getPointer(h);
        Sg2Mod_initForMusic(h);
        p[6] = arg1;
        vab_getSpuAddress(arg0, &p[3], &p[2]);
        p[0] = arg0;
        p[0x18] = vab_getVibratoWaves(arg0, &p[0x16], &p[0x17]);
        if (p[0x16] < 0) {
            p[0x17] = (s32)&D_0069DE68;
        }
        p[0x15] = vab_getVelocityTable(arg0, &p[0x14]);
    }
    return h;
}

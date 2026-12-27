#include "common.h"
#include "m2c_macros.h"

M2C_UNK genieSongs_getFileName();
M2C_UNK SpuCache_readGenieToIopCache();
extern void *D_006981AC;
extern s32 D_006981D0;

/* Chooses the song for the genie's dance, 0 to 3, and reads its samples into the cache; called after a choice of song
 * or character and after loading a game. */
void genieSongs_select(u32 arg0) {
    u8 sp[0x20];
    if (arg0 < 4U) {
        M2C_FIELD(D_006981AC, u32 *, 0) = arg0;
        genieSongs_getFileName(sp, arg0);
        SpuCache_readGenieToIopCache(D_006981D0, sp);
        { s32 *p = D_006981AC; s32 *q = p + p[0]; p[5] = q[1]; }
    }
}

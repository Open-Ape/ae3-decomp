#include "common.h"

typedef struct {
    s32 a0;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 a10;
} S_003682C4;

extern S_003682C4 *D_006981AC;
extern char D_00714F58[];
extern char D_00714F60[];
extern char D_00714F68[];
extern char D_00714F70[];
s32 bgm_load(char *, s32);
void genieSongs_select(s32);

/* Loads the four songs for the genie's dance once at the start of the game and chooses the first one. */
void genieSongs_loadAll(void) {
    D_006981AC->a4 = bgm_load(D_00714F58, 1);
    D_006981AC->a8 = bgm_load(D_00714F60, 1);
    D_006981AC->aC = bgm_load(D_00714F68, 1);
    D_006981AC->a10 = bgm_load(D_00714F70, 1);
    genieSongs_select(0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}

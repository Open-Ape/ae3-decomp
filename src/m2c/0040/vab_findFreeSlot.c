#include "common.h"

typedef struct { s32 f0; s32 pad[7]; s32 f20; s32 f24; s32 f28; } S2C;
extern S2C D_0074F840[];

/* Looks for an unused place in the table of 32 sound banks; returns -1 if all are taken. */
s32 vab_findFreeSlot(void) {
    S2C *p = D_0074F840;
    s32 i;
    for (i = 0; i < 0x20; i++, p++) {
        if (p->f0 == 0) {
            return i;
        }
    }
    return -1;
}

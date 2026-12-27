#include "common.h"

typedef struct { u8 pad[0xC]; s32 fC; } T;
typedef struct { u8 pad[0x14]; T *f14; } S;
void BgmTask_doNothing(S *);
void Sg2Sequence_setParam(s32, s32, s32, s32);

/* Silences the voices of the music or lets new notes sound again, while the sequence runs on; used while sound memory
 * is still being exchanged. */
void BgmTask_setMuted(S *p, u8 big) {
    BgmTask_doNothing(p);
    if (big) {
        Sg2Sequence_setParam(p->f14->fC, 0x20, 0, 0);
    } else {
        Sg2Sequence_setParam(p->f14->fC, 0x40, 0, 0);
    }
}

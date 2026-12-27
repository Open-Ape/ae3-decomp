#include "common.h"

typedef struct { u8 pad[9]; u8 b9; u8 pad2[2]; s32 fC; } T;
typedef struct { u8 pad[0x14]; T *f14; } S;
void Sg2Sequence_play(s32);
void Sg2Sequence_setParam(s32, s32, s32, s32);
void Sg2Sequence_stop(s32);

/* Orders the end of the music for the next update; with the second value set, the sequence is also silenced and
 * stopped at once. */
void BgmTask_stop(S *p, u8 on) {
    if (on) {
        Sg2Sequence_play(p->f14->fC);
        Sg2Sequence_setParam(p->f14->fC, 2, 0, 0);
        Sg2Sequence_stop(p->f14->fC);
    }
    p->f14->b9 = 1;
}

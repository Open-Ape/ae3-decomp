#include "common.h"

void *_Znwj(u32);
void Debris_construct(void *, s32, s128, s128, s128);

/* Makes the body or the key of an enemy into a loose piece, unless that piece exists already; called at the last hit. */
void EnemyDebris_addPiece(void **arr, s32 i, s32 arg0, s128 arg1, s128 arg2, s128 arg3)
{
    void **slot = (void **)(i * 4 + (s32)arr);

    if (*slot == 0) {
        void *entry = _Znwj(0x60);
        Debris_construct(entry, arg0, arg1, arg2, arg3);
        *slot = entry;
    }
}

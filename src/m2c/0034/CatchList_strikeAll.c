#include "common.h"
#include "m2c_macros.h"

void effects_setPaused(s32);
void CatchTarget_strike(void *, s32);

/* Pauses effects and notifies every listed target of a catch attempt with the same flag. */
void CatchList_strikeAll(void *p, u8 flag)
{
    s32 i;
    effects_setPaused(1);
    for (i = 0; i < M2C_FIELD(p, s32 *, 8); i++)
        CatchTarget_strike(M2C_FIELD(p, void ***, 4)[i], flag);
}

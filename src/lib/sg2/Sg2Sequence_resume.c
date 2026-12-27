#include "common.h"

typedef struct { s32 state, pad, id; u8 rest[0x74]; } Entry;

extern Entry D_0074E440[];
s32 Sg2Mod_setParam(s32, s32, s32, s32);

s32 Sg2Sequence_resume(s32 i)
{
    if (i >= 0)
        D_0074E440[i].state = 2;
    Sg2Mod_setParam(D_0074E440[i].id, 0x40, 0, 0);
    return 0;
}

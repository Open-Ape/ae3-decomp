#include "common.h"

typedef struct { s32 state, pad, id; u8 rest[0x74]; } Entry;

extern Entry D_0074E440[];
s32 Sg2Mod_setParam(s32, s32, s32, s32);

s32 Sg2Sequence_pause(s32 i, s32 enabled)
{
    if (i >= 0) {
        if (enabled) {
            Sg2Mod_setParam(D_0074E440[i].id, 0x20, 1, 0);
            D_0074E440[i].state = 3;
        } else {
            Sg2Mod_setParam(D_0074E440[i].id, 0x40, 1, 0);
            D_0074E440[i].state = 4;
        }
    }
    return 0;
}

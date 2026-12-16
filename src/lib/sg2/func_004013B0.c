#include "common.h"

typedef struct { s32 state, pad, id; u8 rest[0x74]; } Entry;

extern Entry D_0074E440[];
s32 func_003F9158(s32, s32, s32, s32);

s32 func_004013B0(s32 i, s32 enabled)
{
    if (i >= 0) {
        if (enabled) {
            func_003F9158(D_0074E440[i].id, 0x20, 1, 0);
            D_0074E440[i].state = 3;
        } else {
            func_003F9158(D_0074E440[i].id, 0x40, 1, 0);
            D_0074E440[i].state = 4;
        }
    }
    return 0;
}

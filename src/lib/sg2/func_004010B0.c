#include "common.h"

typedef struct { u8 pad[12]; s32 slot; u8 rest[0x70]; } Voice;
extern Voice D_0074E440[];
s32 func_00402AB0(s32);
s32 func_00401058(s32);

s32 func_004010B0(s32 id)
{
    if (func_00402AB0(id)) {
        s32 i;
        Voice *v = D_0074E440;
        for (i = 0; i < 8; i++, v++) {
            if (v->slot == id)
                func_00401058(i);
        }
    }
    return 0;
}

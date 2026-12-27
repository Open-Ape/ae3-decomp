#include "common.h"

typedef struct { u8 pad[12]; s32 slot; u8 rest[0x70]; } Voice;
extern Voice D_0074E440[];
s32 vab_isOpen(s32);
s32 Sg2Sequence_close(s32);

s32 Sg2Sequence_closeAllOfBank(s32 id)
{
    if (vab_isOpen(id)) {
        s32 i;
        Voice *v = D_0074E440;
        for (i = 0; i < 8; i++, v++) {
            if (v->slot == id)
                Sg2Sequence_close(i);
        }
    }
    return 0;
}

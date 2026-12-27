#include "common.h"

typedef struct { s32 active, pad; u8 id; u8 rest[0x77]; } Voice;

extern Voice D_0074E440[];
extern u8 D_0074F040[];
s32 D_0072C69C;

s32 Sg2Sequence_queueMidi(s32 index, s32 count, const u8 *data)
{
    if (index >= 0) {
        Voice *v = &D_0074E440[index];
        if (v->active == 0)
            return -1;
        D_0074F040[D_0072C69C++] = v->id;
        D_0074F040[D_0072C69C++] = count;
        while (count != 0) {
            --count;
            D_0074F040[D_0072C69C++] = *data++;
        }
    }
    return 0;
}

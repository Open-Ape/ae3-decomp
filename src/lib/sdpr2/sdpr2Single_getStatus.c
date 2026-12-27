#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Sdpr2Entry;

extern Sdpr2Entry *sdpr2_getSlot(s32);
extern s32 sdpr2Driver_getStatus(s32);

static inline s32 CheckRange(s32 v, s32 min, s32 max)
{
    if (v < min)
        return -1;
    if (v > max)
        return -1;
    return 0;
}

s32 sdpr2Single_getStatus(s32 id)
{
    Sdpr2Entry *e;

    if (CheckRange(id, 0, 63) == -1)
        return CheckRange(id, 0, 63);
    e = sdpr2_getSlot(id);
    if (e == NULL)
        return -1;
    if (e->unk4 == -1)
        return 0;
    return sdpr2Driver_getStatus(e->unk4);
}

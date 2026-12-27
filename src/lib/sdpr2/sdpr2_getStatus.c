#include "common.h"

typedef struct {
    u8 pad[0x30];
    s32 (*func)(s32);
} Sdpr2Handler;

typedef struct {
    Sdpr2Handler *handler;
    u8 pad[0x28];
} Sdpr2Slot;

extern Sdpr2Slot D_00746218[];

static inline s32 CheckRange(s32 v, s32 min, s32 max)
{
    if (v < min)
        return -1;
    if (v > max)
        return -1;
    return 0;
}

static inline s32 CheckPtr(void *p)
{
    if (p == NULL)
        return -1;
    return 0;
}

s32 sdpr2_getStatus(s32 id)
{
    Sdpr2Handler *h;

    if (CheckRange(id, 0, 63) == -1)
        return CheckRange(id, 0, 63);
    h = D_00746218[id].handler;
    if (CheckPtr(h) == -1)
        return -1;
    if (CheckPtr(h->func) == -1)
        return -1;
    return h->func(id);
}

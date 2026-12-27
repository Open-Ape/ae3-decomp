#include "common.h"

typedef struct {
    u8 pad[0xC];
    s32 *begin;
    s32 *end;
    u8 pad14[8];
    u32 index;
} List;

/* Returns the next loaded set of sounds of a walk through the list, 0 at the end; nothing calls it. */
s32 SoundEffectManager_nextResource(List **self)
{
    List *l = *self;
    s32 *begin = l->begin;
    u32 i = l->index;
    s32 *p = begin + i;
    if (i < (u32)(l->end - begin)) {
        s32 v = *p;
        l->index = i + 1;
        return v;
    }
    return 0;
}



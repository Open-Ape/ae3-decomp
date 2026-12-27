/* Field names are inferred from access offsets and use. */
#include "common.h"
#include "game/entity/ChopCameraEntity.h"

typedef struct { u8 pad[8]; u8 active; } Entry;

void _ZSt20__throw_out_of_rangePKc(const char *);
extern const char D_00717390[];

static inline Entry *at(ChopCameraEntity *list, u32 index)
{
    if (index >= (u32)((Entry **)list->viewsEnd - (Entry **)list->views))
        _ZSt20__throw_out_of_rangePKc(D_00717390);
    /* matching device: add the byte displacement to the list base. */
    return *(Entry **)((u32)(Entry **)list->views + (index << 2));
}

Entry *ChopCameraEntity_getActiveProcess(ChopCameraEntity *list)
{
    s32 i;
    for (i = 9; (s32)i >= 0; --i) {
        if (at(list, i) && at(list, i)->active)
            return at(list, i);
    }
    return 0;
}

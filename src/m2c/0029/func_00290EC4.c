/* The number of a stage in the list, or -1 if there is none of that name. */
#include "world_info.h"

extern StageInfo *D_00691FD8; /* the list of the stages */
void *func_0036D6F4(void **map, const WorldName *key);

s32 func_00290EC4(const WorldName *name)
{
    StageInfo *stage = func_0036D6F4(&worldInfo()->stagesByName, name);
    if (stage != 0)
        return stage - D_00691FD8;
    return -1;
}

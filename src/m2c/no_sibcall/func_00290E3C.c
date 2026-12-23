/* The stage of a name, or null. */
#include "world_info.h"

void *func_0036D6F4(void **map, const WorldName *key);

StageInfo *func_00290E3C(const WorldName *name)
{
    return func_0036D6F4(&worldInfo()->stagesByName, name);
}

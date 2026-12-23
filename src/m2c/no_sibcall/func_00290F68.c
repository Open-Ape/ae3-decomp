/* The area of a name, or null. */
#include "world_info.h"

void *func_0036D6F4(void **map, const WorldName *key);

AreaInfo *func_00290F68(const WorldName *name)
{
    return func_0036D6F4(&worldInfo()->areasByName, name);
}

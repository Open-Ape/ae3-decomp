/* Deletes the maps of the stages and areas at the end of the program. */
#include "world_info.h"

s32 func_0052322C(void **map);
u8 func_0036D5A8(void **map);

/* matching device: declared void in the header, for atexit; the retail code returns the result of the last call. */
s32 destroyMaps(void) __asm__("func_00291148");

s32 destroyMaps(void)
{
    WorldInfo *world = &D_00772748;
    func_0052322C(&world->areasByName);
    return func_0036D5A8(&world->stagesByName);
}

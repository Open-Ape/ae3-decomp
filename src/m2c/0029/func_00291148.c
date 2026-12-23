/* Deletes the maps of the stages and areas at the end of the program. */
#include "world_info.h"

void func_0052322C(void **map);
void func_0036D5A8(void **map);

void func_00291148(void)
{
    WorldInfo *world = &D_00772748;
    func_0052322C(&world->areasByName);
    func_0036D5A8(&world->stagesByName);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}

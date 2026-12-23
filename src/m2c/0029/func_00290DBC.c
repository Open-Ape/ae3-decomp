/* Deletes the lists of the stages and areas. */
#include "world_info.h"

extern StageInfo *D_00691FD8;
s32 func_00523030(WorldInfo *);

void func_00290DBC(void)
{
    func_00523030(worldInfo());
    D_00691FD8 = 0;
}

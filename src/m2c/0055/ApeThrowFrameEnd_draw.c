#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
M2C_UNK shadow_draw(s32);
M2C_UNK stageWalls_draw();
extern void *renderContexts;
extern M2C_UNK D_00702DB8;

/* Runs last in the draw pass of each picture: draws the shadows and, if the debug preference show_wall is on, the
 * walls of the collision world. */
void ApeThrowFrameEnd_draw(void) {
    shadow_draw(M2C_FIELD(renderContexts, s32 *, 0x28));
    stageWalls_draw();
    profiler_endSection(&D_00702DB8);
}

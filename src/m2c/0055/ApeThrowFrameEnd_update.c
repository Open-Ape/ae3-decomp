#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
M2C_UNK stageWalls_build();
extern M2C_UNK D_00702DB0;

/* Runs last in the update pass of each picture: sorts the collision world into its search tree and stops the time
 * measurement. */
void ApeThrowFrameEnd_update(void) {
    stageWalls_build();
    profiler_endSection(&D_00702DB0);
}

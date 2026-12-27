#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
M2C_UNK stageWalls_build();
extern M2C_UNK D_006C50C0;

/* After all objects have entered themselves: finishes the collision world for searches and ends the time measurement
 * of the update. */
void CinemaFrameEnd_update(void) {
    stageWalls_build();
    profiler_endSection(&D_006C50C0);
}

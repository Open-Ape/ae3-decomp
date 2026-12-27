#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
M2C_UNK collisionWorld_clear();
extern M2C_UNK D_006C50C0;

/* Starts the time measurement for the update and empties the collision world, so that all objects can enter themselves
 * again. */
void CinemaFrameBegin_update(void) {
    profiler_beginSection(&D_006C50C0, 0x80000080);
    collisionWorld_clear();
}

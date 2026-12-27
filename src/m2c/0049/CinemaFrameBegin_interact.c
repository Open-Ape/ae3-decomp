#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
extern M2C_UNK D_006C50D0;

/* Starts the time measurement for the contacts between objects; empty in the finished game apart from that. */
void CinemaFrameBegin_interact(void) {
    profiler_beginSection(&D_006C50D0, 0x80000080);
}

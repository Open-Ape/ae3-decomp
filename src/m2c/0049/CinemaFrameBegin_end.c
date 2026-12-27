#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
extern M2C_UNK D_006C50B0;

/* Ends the time measurement of a frame of the film mode. */
void CinemaFrameBegin_end(void) {
    profiler_endSection(&D_006C50B0);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
extern M2C_UNK D_006C50D0;

/* Ends the time measurement for the contacts between objects. */
void CinemaFrameEnd_interact(void) {
    profiler_endSection(&D_006C50D0);
}

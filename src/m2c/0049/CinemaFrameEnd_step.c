#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
extern M2C_UNK D_006C50E0;

/* Ends the time measurement for the steps of the objects. */
void CinemaFrameEnd_step(void) {
    profiler_endSection(&D_006C50E0);
}

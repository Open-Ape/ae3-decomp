#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
extern M2C_UNK D_007013C0;

/* Runs at the end of every picture of Ape Fist: marks the end of the whole scene for the time measurement, which is
 * empty in the finished game. */
void ApeFistFrameBegin_end(void) {
    profiler_endSection(&D_007013C0);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
extern M2C_UNK D_00702DA0;

/* Runs at the end of every picture of Ape Throw: marks the end of the whole scene for the time measurement, which is
 * empty in the finished game. */
void ApeThrowFrameBegin_end(void) {
    profiler_endSection(&D_00702DA0);
}

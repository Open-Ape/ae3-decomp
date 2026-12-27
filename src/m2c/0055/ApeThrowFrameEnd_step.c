#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
extern M2C_UNK D_00702DC0;

/* Runs last in the step pass of each picture: only marks its end for the time measurement, which is empty in the
 * finished game. */
void ApeThrowFrameEnd_step(void) {
    profiler_endSection(&D_00702DC0);
}

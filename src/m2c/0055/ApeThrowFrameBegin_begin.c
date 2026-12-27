#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
M2C_UNK profiler_beginDrawing(M2C_UNK *, s32, M2C_UNK);
extern void *renderContexts;
extern M2C_UNK D_00702DA0;

/* Runs first in every picture of Ape Throw: marks the start of the whole scene for the time measurement, whose
 * functions are empty in the finished game. */
void ApeThrowFrameBegin_begin(void) {
    profiler_beginSection(&D_00702DA0, 0x80000080);
    profiler_beginDrawing(&D_00702DA0, M2C_FIELD(renderContexts, s32 *, 0x28), 0x80000080);
}

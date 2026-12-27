#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
M2C_UNK profiler_beginDrawing(M2C_UNK *, s32, M2C_UNK);
extern void *renderContexts;
extern M2C_UNK D_007013C0;

/* Runs first in every picture of Ape Fist: marks the start of the whole scene for the time measurement, whose
 * functions are empty in the finished game. */
void ApeFistFrameBegin_begin(void) {
    profiler_beginSection(&D_007013C0, 0x80000080);
    profiler_beginDrawing(&D_007013C0, M2C_FIELD(renderContexts, s32 *, 0x28), 0x80000080);
}

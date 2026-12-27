#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
M2C_UNK profiler_beginDrawing(M2C_UNK *, s32, M2C_UNK);
extern void *renderContexts;
extern M2C_UNK D_006C50B0;

/* Starts the time measurement of a frame of the film mode; the functions it calls are empty in the finished game. */
void CinemaFrameBegin_begin(void) {
    profiler_beginSection(&D_006C50B0, 0x80000080);
    profiler_beginDrawing(&D_006C50B0, M2C_FIELD(renderContexts, s32 *, 0x28), 0x80000080);
}

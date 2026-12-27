#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endSection(M2C_UNK *);
M2C_UNK shadow_draw(s32);
extern void *renderContexts;
extern M2C_UNK D_006C50C8;

/* Draws the shadows that were entered in this frame and ends the time measurement of the drawing. */
void CinemaFrameEnd_draw(void) {
    shadow_draw(M2C_FIELD(renderContexts, s32 *, 0x28));
    profiler_endSection(&D_006C50C8);
}

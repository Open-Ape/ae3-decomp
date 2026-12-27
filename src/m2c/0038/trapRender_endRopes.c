#include "common.h"
#include "m2c_macros.h"

void RenderContext_endPacket();
extern void *renderContexts;
extern s32 D_00699A04;

/* Closes the drawing list of the ropes when all of them are drawn. */
void trapRender_endRopes(void) {
    s32 a = M2C_FIELD(renderContexts, s32 *, 0x28);
    s32 b = D_00699A04;
    if (b != 0) {
        RenderContext_endPacket(a, b);
    }
}

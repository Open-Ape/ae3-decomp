#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDraw_construct(M2C_UNK *);
M2C_UNK DbgDraw_drawAll(M2C_UNK *, s32);
M2C_UNK spriteLayers_draw();
extern void *renderContexts;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;

/* Draws all layers of flat pictures (menus, gauges, names) and then the collected debug shapes in the draw pass of
 * each picture. */
void ApeFistFrameScreen_draw(void) {
    s32 temp_s0;

    spriteLayers_draw();
    temp_s0 = M2C_FIELD(renderContexts, s32 *, 0x28);
    if (D_0072C6C8 == 0) {
        DbgDraw_construct(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    DbgDraw_drawAll(&D_0072C6E0, temp_s0);
}

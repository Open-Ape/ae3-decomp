#include "common.h"
#include "m2c_macros.h"
void debugDraw_fillColors();
s128 debugDraw_passColor();
void *debugDraw_drawTriangleStrip();
s32 debugDraw_drawLineStrip();
extern s32 D_00649300;
extern M2C_UNK D_0073BD10;
extern M2C_UNK D_0073BD50;

/* Adds the flat rectangle to the drawing packet, solid or as an outline, and returns the new end of the packet. */
s32 DebugPrimitive_Rectangle_draw(void *arg0, s32 arg1) {
    u8 sp[0x80] __attribute__((aligned(16)));
    s32 temp_t6;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg1;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    if (temp_t6 != 0) {
        var_v0 = var_s1;
        if (temp_t6 == 1) {
            debugDraw_fillColors(sp, debugDraw_passColor(M2C_FIELD(var_s0, s128 *, 0x50)), 4);
            var_v0_2 = (s32)debugDraw_drawTriangleStrip(var_s1, D_00649300, var_s0 + 0x10, 4, 0, sp, &D_0073BD10);
            goto block_3;
        }
    } else {
        M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(var_s0, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0x50) = M2C_FIELD(var_s0, s128 *, 0x20);
        M2C_FIELD(sp, s128 *, 0x60) = M2C_FIELD(var_s0, s128 *, 0x30);
        M2C_FIELD(sp, s128 *, 0x70) = M2C_FIELD(var_s0, s128 *, 0x40);
        var_v0_2 = debugDraw_drawLineStrip(arg1, (sp + 0x40), &D_0073BD50, 4, arg0 + 0x50, 1);
block_3:
        var_s1 = var_v0_2;
        var_v0 = var_s1;
    }
    return var_v0;
}

#include "common.h"
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

void debugDraw_fillColors(s128 *, s128, s32);
s128 debugDraw_passColor(s128);
void *debugDraw_drawTriangleStrip(void *, s32, s32, s32, s32, s32, s32);
void Matrix_construct(void *);
extern s32 D_00649300;
extern M2C_UNK D_0073C730;

/* Row layout inferred from the four quadword stores. */
typedef struct { s128 v[4]; } Matrix;

/* Adds the small pointed body at its place, in its size and color, to the drawing packet. */
void *DebugPrimitive_Marker_draw(void *self, void *context)
{
    Matrix local;
    s128 data[8];
    Matrix copy;
    s32 scale;
    s128 zero, x;
    /* matching device: keep the second pair in t5 until all three pairs exist. */
    register s128 y asm("t5");

    Matrix_construct(&local);
    local.v[3] = M2C_FIELD(self, s128 *, 0x10);
    scale = M2C_FIELD(self, s32 *, 0x20);
    /* matching device: pack only the low words of the scalar inputs. */
    y = m2c_ee_ppacw_bits(scale, 0);
    x = m2c_ee_ppacw_bits(0, scale);
    zero = m2c_ee_ppacw_bits(0, 0);
    /* matching device: finish the scalar packs before constructing the rows. */
    asm("" : "+r"(y));
    s128 row0 = m2c_ee_ppacw(zero, x);
    s128 row1 = m2c_ee_ppacw(zero, y);
    s128 row2 = m2c_ee_ppacw(x, zero);

    local.v[0] = row0;
    local.v[1] = row1;
    local.v[2] = row2;
    debugDraw_fillColors(data, debugDraw_passColor(M2C_FIELD(self, s128 *, 0x30)), 8);
    copy = local;
    return debugDraw_drawTriangleStrip(context, D_00649300, (s32)&copy, 8, 0, (s32)data, (s32)&D_0073C730);
}

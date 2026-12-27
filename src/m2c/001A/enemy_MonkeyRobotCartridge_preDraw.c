#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoftTriangle_getMatrix();
M2C_UNK Model_setMatrix();
M2C_UNK Matrix_construct();

/* Applies the simulated pose to an existing casing model before drawing. */
void enemy_MonkeyRobotCartridge_preDraw(void *arg0) {
    u8 sp[0x40];
    if (M2C_FIELD(arg0, s32 *, 0xA4) != 0) {
        Matrix_construct(sp);
        SoftTriangle_getMatrix(arg0, sp);
        Model_setMatrix(M2C_FIELD(arg0, s32 *, 0xA4), sp);
    }
}

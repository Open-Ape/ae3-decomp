#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDraw_construct();
M2C_UNK DbgDraw_addAxes();
M2C_UNK DbgDraw_setDepthTest();
s32 LocatorSet_getMatrixByName();
s32 Model_getMarks();
M2C_UNK Matrix_construct();
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;

/* Draws the three debug axes at a mark of the robot model; left over from development and not used. */
void MGSMetalBody_drawMarkAxes(void *arg0, s32 arg1) {
    u8 sp[0x40];
    s32 temp_s0;

    temp_s0 = Model_getMarks(M2C_FIELD(arg0, s32 *, 0x204));
    Matrix_construct(sp);
    LocatorSet_getMatrixByName(temp_s0, arg1, sp);
    if (D_0072C6C8 == 0) {
        DbgDraw_construct(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    DbgDraw_setDepthTest(&D_0072C6E0, 1);
    DbgDraw_addAxes(&D_0072C6E0, sp);
}

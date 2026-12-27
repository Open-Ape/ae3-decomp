#include "common.h"
#include "m2c_macros.h"
s32 Matrix_invert();
s32 I3dPreparedCamera_getWorldToView();
void Matrix_construct();
s32 MGSMonicaCamera_preDraw();
extern void *D_0064943C;
extern void *D_00693C84;

void MGSMonicaEntity_preDraw(s32 arg0) {
    u8 sp[0x40];
    s32 temp_s0;
    void *var_s0;

    temp_s0 = I3dPreparedCamera_getWorldToView(M2C_FIELD(D_0064943C, s32 *, 4));
    Matrix_construct(sp);
    Matrix_invert(sp, temp_s0);
    var_s0 = D_00693C84;
    if (D_00693C84 != NULL) {
        do {
            MGSMonicaCamera_preDraw(var_s0, arg0, (*(s128 *)(sp + 48)));
            var_s0 = M2C_FIELD(var_s0, void **, 0xE0);
        } while (var_s0 != NULL);
    }
}

#include "common.h"
#include "m2c_macros.h"

s32 func_00280190(s32, void *);
s32 func_00281870();
s32 func_00281994(s32);

void TexScrollEntity_preDraw(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) == 0) {
        M2C_FIELD(arg0, s32 *, 0x58) = func_00280190(func_00281994(func_00281870()), arg0 + 0x60);
    }
}

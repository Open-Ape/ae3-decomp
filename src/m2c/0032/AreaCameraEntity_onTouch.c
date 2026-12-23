#include "common.h"
#include "m2c_macros.h"

s32 isPlayer(s32);
s32 (***func_0032161C())(M2C_UNK);
extern s32 D_0069706C;

void AreaCameraEntity_onTouch(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (isPlayer(arg1) != 0) {
        D_0069706C = arg3;
    }
}

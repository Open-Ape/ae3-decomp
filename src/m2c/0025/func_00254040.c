#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_006AF100)(void *, s32);
extern s32 (*D_006AF178)(void *, s32);

void func_00254040(s8 ***arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    s8 **temp_t7;

    temp_t7 = *arg0;
    M2C_FIELD(temp_t7, f32 *, 0xF4) = fparg0;
    M2C_FIELD(temp_t7, f32 *, 0) = fparg1;
    M2C_FIELD(temp_t7, f32 *, 4) = fparg2;
    func_00253C88(temp_t7);
}

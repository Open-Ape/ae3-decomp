#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_006AF100)(void *, s32);
extern s32 (*D_006AF178)(void *, s32);

void func_00254094(s8 ***arg0, f32 fparg0) {
    s8 **temp_t7;

    temp_t7 = *arg0;
    M2C_FIELD(temp_t7, f32 *, 0xF4) = fparg0;
    func_00253C88(temp_t7);
}

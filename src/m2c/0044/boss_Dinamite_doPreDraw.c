#include "common.h"
#include "m2c_macros.h"
void func_00285774(s32, s128, f32, void *, s32);
void func_00285EEC(s128, void *, f32, f32);

void boss_Dinamite_doPreDraw(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) == 2) {
        func_00285774(4, M2C_FIELD(arg0, s128 *, 0xF0), 5.0f, arg0, 0);
    }
    func_00285EEC(M2C_FIELD(arg0, s128 *, 0xF0), arg0, 5.0f, 40.0f);
}

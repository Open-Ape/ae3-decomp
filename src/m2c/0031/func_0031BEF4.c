#include "common.h"
#include "m2c_macros.h"
void func_00347580(s32, s128, f32, u8);

void func_0031BEF4(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    f32 value = M2C_FIELD(temp_t7, f32 *, 0x10);
    func_00347580(1, M2C_FIELD(temp_t7, s128 *, 0), value, 1);
}

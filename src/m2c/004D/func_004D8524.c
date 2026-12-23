#include "common.h"
#include "m2c_macros.h"

void func_001656F4();
void entities_setRunningKinds();
int func_0020BA94();
void func_0020C2D8();
void func_0020C5CC();
s32 func_0026CC60();
void func_004D85D4();
void *func_004D88B8();

s32 func_004D8524(void *arg0) {
    f32 temp_f1;
    s32 temp_s0;

    if (M2C_FIELD(arg0, u8 *, 0xC0) != 0) {
        func_004D85D4(arg0);
        entities_setRunningKinds(0);
        func_001656F4(1);
        func_0020C5CC(0);
        M2C_FIELD(arg0, _Bool *, 0xC0) = 0U;
    }
    if (func_0026CC60() == 0) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 4);
        func_0020C2D8(temp_s0, func_004D88B8(arg0));
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC4);
    if (temp_f1 > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (temp_f1 * 0.985f);
        M2C_FIELD((void *)func_0020BA94(), f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0xC4);
    }
    return 0;
}

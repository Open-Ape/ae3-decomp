#include "common.h"
#include "m2c_macros.h"
void func_002889A8(void *, f32, f32, f32, f32);
s32 func_0038E4E0(void **, s32);

void func_0038ED70(void *arg0, s32 arg1, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    func_0038E4E0((void **)arg0, arg1);
    func_002889A8(*(void **)((arg1 * 0x18) + M2C_FIELD(arg0, s32 *, 8)), fparg0, fparg1, fparg2, fparg3);
}

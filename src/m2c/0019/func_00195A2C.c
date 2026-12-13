#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8(void *, M2C_UNK);
extern M2C_UNK D_006AB328;
extern s8 D_00733050;
extern M2C_UNK *D_00733058;

s32 func_00195A2C(void *arg0) {
    if (D_00733050 == 0) {
        D_00733050 = 1;
        D_00733058 = &D_006AB328;
    }
    M2C_FIELD(arg0, f32 *, 0x4D8) = 0.2f;
    M2C_FIELD(arg0, f32 *, 0x4D4) = 0.2f;
    M2C_FIELD(arg0, M2C_UNK ***, 0x4E8) = &D_00733058;
    M2C_FIELD(arg0, s32 *, 0x4DC) = 5;
    func_0018B5E8(arg0 + 0x4EC, 3);
    return 0;
}

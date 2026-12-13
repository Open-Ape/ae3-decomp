#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8(void *, M2C_UNK);
extern M2C_UNK D_006AC318;
extern s8 D_00734100;
extern M2C_UNK *D_00734108;

s32 func_001A5F48(void *arg0) {
    if (D_00734100 == 0) {
        D_00734100 = 1;
        D_00734108 = &D_006AC318;
    }
    M2C_FIELD(arg0, f32 *, 0x398) = 0.1f;
    M2C_FIELD(arg0, s32 *, 0x39C) = 1;
    M2C_FIELD(arg0, f32 *, 0x394) = 0.1f;
    M2C_FIELD(arg0, M2C_UNK ***, 0x3A8) = &D_00734108;
    func_0018B5E8(arg0 + 0x3AC, 3);
    return 0;
}

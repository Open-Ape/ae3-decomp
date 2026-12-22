#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AAEE8;
extern M2C_UNK D_00732DC0;
extern s8 D_00732F30;
extern M2C_UNK *D_00732F38;

s32 func_001932E0(void *arg0) {
    if (D_00732F30 == 0) {
        D_00732F30 = 1;
        D_00732F38 = &D_006AAEE8;
    }
    M2C_FIELD(arg0, s32 *, 0x498) = 0;
    func_0018B5E8(arg0 + 0x4A4, 1);
    M2C_FIELD(arg0, s32 *, 0x5BC) = 0;
    M2C_FIELD(arg0, s8 *, 0x5C0) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x5B4) = &D_00732DC0;
    M2C_FIELD(arg0, s8 *, 0x5C2) = 0;
    M2C_FIELD(arg0, M2C_UNK ***, 0x5CC) = &D_00732F38;
    func_0018B5E8(arg0 + 0x5D8, 3);
    return 0;
}

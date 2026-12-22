#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */
M2C_UNK func_00276F68(s32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_00733930;

void func_001A1D94(s32 arg0, s32 arg1, void *arg2) {
    func_00276F68(M2C_FIELD(arg2, s32 *, 0x30), &D_00733930, 0, 0);
    func_0018B5E8(arg2 + 0x658, 2);
}

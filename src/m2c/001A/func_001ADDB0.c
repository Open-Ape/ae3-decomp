#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018904C(void *, M2C_UNK);
M2C_UNK func_0018B5E8(void *, M2C_UNK);
M2C_UNK func_00180A5C(void *, M2C_UNK);

void func_001ADDB0(s32 arg0, s32 arg1, void *arg2) {
    void *temp_s1;

    M2C_FIELD(arg2, s32 *, 0x4B8) = 0;
    temp_s1 = arg2 + 0x72C;
    func_0018B5E8(arg2 + 0x4C4, 1);
    func_0018904C(arg2, ((M2C_FIELD(*M2C_FIELD(temp_s1, void ***, 4), s32 (**)(s32), 8)(M2C_FIELD(arg2, s32 *, 0x730)) ^ 2) == 0) ? 7 : 1);
    func_00180A5C(temp_s1, 2);
}

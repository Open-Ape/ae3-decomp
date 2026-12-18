#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
M2C_UNK *func_0025F0CC(void);
int func_0025F230(void *, unsigned);
int func_0025F2E0(void *, unsigned);
int func_0025F300(void *, unsigned);
int func_0025F4A8(void *, unsigned);
struct C_006AF570 *func_00265884(s32);
extern M2C_UNK D_006AF4D8;

void func_0025F514(void **arg0, s32 arg1) {
    s32 temp_s1;
    void *temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    void *temp_s0;

    temp_v0 = func_0025F0CC();
    temp_v0_2 = func_0025F2E0(temp_v0, arg1);
    switch (temp_v0_2) {
    case 0:
        temp_s0 = _Znwj(0xC);
        temp_s1 = func_0025F230(temp_v0, arg1);
        temp_v0_3 = func_0025F4A8(temp_v0, arg1);
        *arg0 = temp_s0;
        M2C_FIELD(temp_s0, s32 *, 4) = temp_s1;
        M2C_FIELD(temp_s0, s32 *, 8) = temp_v0_3;
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006AF4D8;
        break;
    case 1:
        *arg0 = func_00265884(func_0025F300(temp_v0, arg1));
        break;
    default: break;
    }
}

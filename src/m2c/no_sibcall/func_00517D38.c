#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_001DDB60(void *);                      /* extern */
M2C_UNK func_00517A90(void *);                      /* extern */
M2C_UNK scePad2DeleteSocket(s32);                   /* extern */
void func_004E1D44(void *arg0);                     /* static */
/*
Decompilation failure in function func_0051BEB8:
Cannot find branch target func_0051BEB8
*/

void func_00517D38(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, void **, 0x38);
    if (temp_s0 != NULL) {
#ifdef VERSION_SCPS_15096
        sceClose(M2C_FIELD(temp_s0, s32 *, 0x184));
#else
        func_00517A90(temp_s0);
#endif
        _ZdlPv(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x3C);
    if (temp_s0_2 != NULL) {
#ifdef VERSION_SCPS_15096
        sceClose(M2C_FIELD(temp_s0_2, s32 *, 0x18C));
#else
        func_001DDB60(temp_s0_2);
#endif
        _ZdlPv(temp_s0_2);
    }
    scePad2DeleteSocket(M2C_FIELD(arg0, s32 *, 0x20));
    scePad2DeleteSocket(M2C_FIELD(arg0, s32 *, 4));
}

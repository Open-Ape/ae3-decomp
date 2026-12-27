#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();
M2C_UNK Sg2Mem_checkInit();
s32 DIntr();
M2C_UNK EIntr();
void sg2_fatalError();
extern M2C_UNK D_00727AC0;
extern M2C_UNK D_00727BA0;
extern M2C_UNK D_0072C5B0;
extern s32 (*D_0072C610)(void *, s32, s32, s32);

void Sg2MemFree(s32 arg0) {
    s32 temp_s1;

    Sg2Mem_checkInit();
    temp_s1 = DIntr();
    if (arg0 == 0) {
        sg2_fatalError(&D_00727AC0, (s64 *)0x18C, &D_00727BA0, &D_0072C5B0);
    }
    free(arg0);
    if (temp_s1 != 0) {
        EIntr();
    }
}

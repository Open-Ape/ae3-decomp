#include "common.h"
#include "m2c_macros.h"

s32 *malloc();
M2C_UNK Sg2Mem_checkInit();
M2C_UNK sg2_clearMemory();
s32 DIntr();
M2C_UNK EIntr();
void sg2_fatalError();
extern M2C_UNK D_00727AC0;
extern M2C_UNK D_00727B90;
extern M2C_UNK D_0072C5B0;
extern s32 (*D_0072C610)(void *, s32, s32, s32);

s32 *Sg2MemAlloc(s32 arg0) {
    s32 *temp_v0;
    s32 temp_s2;

    Sg2Mem_checkInit();
    temp_s2 = DIntr();
    temp_v0 = malloc(arg0);
    if (temp_v0 == NULL) {
        sg2_fatalError(&D_00727AC0, (s64 *)0x17C, &D_00727B90, &D_0072C5B0);
    }
    sg2_clearMemory(temp_v0, arg0);
    if (temp_s2 != 0) {
        EIntr();
    }
    return temp_v0;
}

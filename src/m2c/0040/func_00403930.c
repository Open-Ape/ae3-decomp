#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0();                         /* extern */
M2C_UNK func_004030E8();                            /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                         /* extern */
void func_00403B00(); /* static */
extern M2C_UNK D_00727AC0;
extern M2C_UNK D_00727BA0;
extern M2C_UNK D_0072C5B0;
extern s32 (*D_0072C610)(void *, s32, s32, s32);

void Sg2MemFree(s32 arg0) {
    s32 temp_s1;

    func_004030E8();
    temp_s1 = DIntr();
    if (arg0 == 0) {
        func_00403B00(&D_00727AC0, (s64 *)0x18C, &D_00727BA0, &D_0072C5B0);
    }
    func_001015D0(arg0);
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
}

#include "common.h"
#include "m2c_macros.h"

s32 *func_00101584();                            /* extern */
M2C_UNK func_004030E8();                            /* extern */
M2C_UNK func_00403BF0();                  /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                         /* extern */
void func_00403B00(); /* static */
extern M2C_UNK D_00727AC0;
extern M2C_UNK D_00727B90;
extern M2C_UNK D_0072C5B0;
extern s32 (*D_0072C610)(void *, s32, s32, s32);

s32 *Sg2MemAlloc(s32 arg0) {
    s32 *temp_v0;
    s32 temp_s2;

    func_004030E8();
    temp_s2 = DIntr();
    temp_v0 = func_00101584(arg0);
    if (temp_v0 == NULL) {
        func_00403B00(&D_00727AC0, (s64 *)0x17C, &D_00727B90, &D_0072C5B0);
    }
    func_00403BF0(temp_v0, arg0);
    if (temp_s2 != 0) {
        func_0043FBF0();
    }
    return temp_v0;
}

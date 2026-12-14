#include "common.h"
#include "m2c_macros.h"

s128 *func_001EFBA4();                /* extern */
M2C_UNK func_001EFC78();                 /* extern */
s32 func_003704E8();              /* extern */
s32 func_0037052C();                          /* extern */
void func_003755E0(s128 arg0, s128);                /* static */
extern void *D_00697F10;
extern M2C_UNK D_00714140;

void func_00361918(s32 arg0, s128 *arg1) {
    if (func_0037052C(arg1) & 0xFF) {
        func_001EFC78(func_003704E8(func_001EFBA4(func_003704E8(M2C_FIELD(D_00697F10, s128 **, 0xC)), &D_00714140)), arg1);
    }
}

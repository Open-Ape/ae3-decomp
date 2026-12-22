#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031C378(s32);                         /* extern */
s32 func_0033F318(s32, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK func_0034C8D8(s32, M2C_UNK);                /* extern */
M2C_UNK func_0035127C(void *, s32);                 /* extern */
extern s32 D_00697CF8;

void func_00325320(void *arg0) {
    func_0034C8D8(M2C_FIELD(arg0, s32 *, 0x2C), 1);
    func_0031C378(D_00697CF8);
    func_0035127C(arg0, func_0033F318(M2C_FIELD(arg0, s32 *, 0x20), 0x1E, 1));
}

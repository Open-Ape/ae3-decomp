#include "common.h"
#include "m2c_macros.h"

void func_0031C390(s32, s32);                   /* extern */
M2C_UNK func_0035377C();                         /* extern */
extern s32 D_00697CF0;
extern s32 D_00697CF8;

void func_00353C48(s32 arg0) {
    func_0035377C(arg0 + 0x10);
    s32 b = D_00697CF0;
    s32 a = D_00697CF8;
    func_0031C390(a, b);
    return;
}

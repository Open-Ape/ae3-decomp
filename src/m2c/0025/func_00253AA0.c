#include "common.h"

s32 func_0041B8B0(s32);                             /* extern */
void func_00253B44();                               /* static */
extern s32 D_00649430;
extern s32 D_00649434;
extern s32 D_00649438;

void func_00253AA0(s32 arg0) {
    D_00649430 = arg0;
    D_00649434 = func_0041B8B0(arg0 * 4);
    D_00649438 = func_0041B8B0(D_00649430);
    func_00253B44();
}

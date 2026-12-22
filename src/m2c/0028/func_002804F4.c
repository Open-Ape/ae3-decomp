#include "common.h"

void func_0026A4AC(s32, void *);
s32 func_0026A854(s32);
s32 func_003AE900(s32, void *);
void func_003B76F8(s32, s32);
extern s32 D_0064942C;

void func_002804F4(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    func_0026A4AC(func_0026A854(arg2), sp);
    func_003B76F8(arg1, func_003AE900(D_0064942C, sp));
}

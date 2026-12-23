#include "common.h"

extern s32 func_005B4AD8(s32 *a);
extern void func_005B4AB8(s32 a, s32 b);
extern s32 func_0050B42C(s32 *a);
extern void func_0050B2C4(s32 a, s32 b);



void func_0050B3FC(s32 *a) {
    func_0050B42C(a);
    func_0050B2C4(*a, 1);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}

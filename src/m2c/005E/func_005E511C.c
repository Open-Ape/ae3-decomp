#include "common.h"

extern s32 func_005B4AD8(s32 *a);
extern void func_005B4AB8(s32 a, s32 b);
extern s32 func_005E5358(s32 *a);
extern void func_005E5318(s32 a, s32 b);



void func_005E511C(s32 *a) {
    func_005E5358(a);
    func_005E5318(*a, 1);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}

#include "common.h"

extern s32 func_005B4AD8(s32 *a);
extern void func_005B4AB8(s32 a, s32 b);
extern s32 func_005138D4(s32 *a);
extern void func_00512258(s32 a, s32 b);



void func_00512228(s32 *a) {
    func_005138D4(a);
    func_00512258(*a, 1);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}

#include "common.h"

void *func_0038AA78(void *, s32);
s32 func_00292F1C(s32, s32, s32, s32);
void func_002937C4(u8 *);
s32 func_00362178(const void *);
extern u8 D_00699D38[];

void func_00293954(u8 *self)
{
    s32 input = (s32)func_0038AA78(D_00699D38, 0);
    s32 next;
    if (input == 6) {
        func_00362178(self + 0x60);
        self[4] = 1;
        return;
    }
    if (input == 4 || input == 8 || input == 5) {
        next = func_00292F1C(*(s32 *)(self + 12), *(s32 *)(self + 16), *(s32 *)(self + 20), 1);
    } else if (input == 3 || input == 7) {
        next = func_00292F1C(*(s32 *)(self + 12), *(s32 *)(self + 16), *(s32 *)(self + 20), -1);
    } else {
        return;
    }

    if (next != *(s32 *)(self + 20)) {
        *(s32 *)(self + 20) = next;
        func_002937C4(self);
        func_00362178(self + 0xC0);
    }
}

#include "common.h"

typedef struct {
    s32 mode;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} UnkD70;

extern UnkD70 D_00699D70;
void func_00390908(f32);
void func_00390A54(f32);
void func_00390B0C(f32);
void func_00390C10(f32);
void func_00390DC0(f32);
void func_003900B8(void);

void func_00390F7C(void) {
    s32 mode = D_00699D70.mode;
    f32 t = (f32)D_00699D70.f14 / (f32)(D_00699D70.fC - 4);

    if (t > 0.9f) {
        func_00390908((t - 0.9f) * 10.0f);
    }
    if (mode == 0) {
        func_00390A54(t);
    } else if (mode == 1) {
        func_00390B0C(t);
    } else if (mode == 2) {
        func_00390C10(t);
    } else {
        func_00390DC0(t);
    }
    func_003900B8();
}

/* 0x0039104C: an empty function right after func_00390F7C (retail "jr ra; nop" there; nothing references it, in
   code or data), not a dead end of func_00390F7C.
   Evidence: retail has 1015 empty "jr ra; nop" functions and 91 of them have no reference at all. 90 of those
   91 follow a function ending in jr/j, which the splitter ends by itself. Only 10 functions in the whole binary
   end in an unreachable "jr ra; nop" after a final unconditional b (this one, func_0036F06C, func_0038CCB0,
   func_0036B280, func_00159EA4, func_0018B840, func_001B8954, func_001EB964, func_00271ED0, func_0028ED00):
   exactly the case where an unreferenced empty function cannot be told apart from the previous function.
   No GCC 3.2 pass leaves a dead return_internal there; C/C++ shapes, return types, goto/return forms do not. */
void func_0039104C(void) {
}

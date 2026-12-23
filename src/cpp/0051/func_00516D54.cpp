#include "common.h"

extern "C" s32 func_002840B0(s32);
extern "C" s32 func_002840E8(s32);
extern "C" void func_00284118(s64);

struct Fade516D54 {
    f32 value;
    f32 delta;
};

extern "C" s32 func_00516D54(Fade516D54 *p) {
    s32 r;

    if (p->value == 0.0f) {
        func_002840B0(0);
    }
    if (p->value == 1.0f) {
        return 0;
    }
    p->value = (p->value + p->delta) >? 0.0f <? 1.0f;
    if (p->value >= 1.0f) {
        func_002840E8(0);
        func_00284118(0x80);
    }
    r = 0;
    if (0.0f < p->value && p->value < 1.0f) {
        r = 1;
    }
    return r;
}

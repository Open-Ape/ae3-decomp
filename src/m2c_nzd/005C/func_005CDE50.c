#include "common.h"

typedef struct {
    u8 pad0[0x190];
    f32 value;
    u8 pad194[0x2D8 - 0x194];
    s32 *begin;
    s32 *end;
    u8 pad2E0[8];
    u32 target;
    u32 index;
} Obj;

s32 func_005CDE50(Obj *o, f32 *out) {
    u32 n = o->end - o->begin;
    u32 index = o->index;
    u32 target = o->target;
    u32 prev = (index - 1) % n;
    u32 next = (index + 1) % n;
    if (target == index || target == prev || target == next) {
        if (target == prev || target == index) {
            *out = o->value;
        } else {
            *out = -o->value;
        }
        return 1;
    }
    return 0;
}

#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

s32 func_003C2220(void *, void *, void *);

s32 func_00242978(void *object, v4sf *seg) {
    struct { u128 p; v4sf a; v4sf d; } t;
    t.p = *(u128 *)((u8 *)object + 0x20);
    t.a = seg[0];
    t.d = __builtin_mips5900_vsub(15, seg[1], t.a, t.d);
    return func_003C2220(&t.p, &t.a, &t.d) != 0;
}

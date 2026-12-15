#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

s32 func_003C2A68(void *, void *, void *, void *);

s32 func_00243210(void *object, v4sf *seg) {
    struct { u128 p; u128 q; v4sf a; v4sf d; } t;
    t.p = *(u128 *)((u8 *)object + 0x20);
    t.q = *(u128 *)((u8 *)object + 0x30);
    t.a = seg[0];
    t.d = __builtin_mips5900_vsub(15, seg[1], t.a, t.d);
    return func_003C2A68(&t.p, &t.q, &t.a, &t.d) != 0;
}

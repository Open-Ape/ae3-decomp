#include "common.h"

typedef struct {
    u128 a, b;
} Pair;

s32 func_00269E08(void *, s32, s32, Pair *, s32);

s32 func_0026AAD0(void **self, s32 a, s32 b, s32 c) {
    Pair p;
    p.a = 0;
    p.b = 0;
    return func_00269E08(*self, a, b, &p, c);
}

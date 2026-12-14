#include "common.h"

typedef struct {
    u128 q;
} Vec;

extern void *D_00692720;
s32 func_005425D8(void *, s32, s32, s32, Vec *, Vec *);

s32 func_002BD474(s32 a, s32 b, s32 c, Vec v, Vec w) {
    if (D_00692720 == 0)
        return 0;
    return func_005425D8(D_00692720, a, b, c, &v, &w);
}

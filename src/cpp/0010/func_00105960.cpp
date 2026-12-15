#include "common.h"

typedef struct {
    u128 a;
    u128 b;
    f32 c;
    u8 pad[12];
    u128 d;
    u64 id;
} R_105960;

typedef struct { u8 pad[0x40]; f32 f40; } X_105960;

extern u64 D_006A2F28;

extern "C" R_105960 func_00105960(X_105960 *x) {
    R_105960 r;
    u64 id = D_006A2F28++;
    r.a = 0;
    r.b = 0;
    r.c = x->f40;
    r.d = 0;
    r.id = id;
    return r;
}

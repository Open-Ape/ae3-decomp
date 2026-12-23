#include "common.h"

typedef struct { u128 q[2]; } Name;
typedef struct { u8 pad[0x20]; u128 q20; u8 pad2[0x10]; f32 f40; } X;
typedef struct R { u128 a; u128 b; f32 f20; u8 pad[0xC]; u128 q30; s64 d40; } R;
extern void *D_00630238;
void Octaword_fromText(Name *, const char *);
s32 func_001C4F5C(u8 **, Name *);

R *func_00105998(R *out, const char *s, u128 a, u128 b, s64 d) {
    Name n;
    X *x;
    Octaword_fromText(&n, s);
    x = (X *)func_001C4F5C((u8 **)D_00630238, &n);
    {
        X *y = x;
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("" : "+r"(y));
        u128 q = x->q20;
        f32 f = y->f40;
        out->a = a;
        out->b = b;
        out->d40 = d;
        out->f20 = f;
        out->q30 = q;
    }
    return out;
}

#include "common.h"

typedef struct { s32 h0; u8 pad[0x35C]; s32 h360; } S;
extern S D_0072D858;
void func_00102608(S *);
void * func_001029B4(s32, s32);

void * func_00102F34(s32 x) {
    S *s = &D_0072D858;
    s32 a;
    if (s->h0 == 0) {
        func_00102608(s);
    }
    a = s->h360;
    return func_001029B4(a, (x + a - 1) & -a);
}

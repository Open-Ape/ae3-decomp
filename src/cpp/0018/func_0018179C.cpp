#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

extern "C" {
extern char D_006CFD20[];
extern char D_006CFD28[];
s32 strncmp(const char *, const char *, u32);
int func_0036252C(const Name &, s128, int, int, int, int, int, f32);
s32 func_0036484C(const void *, u128, s32, f32);
}

extern "C" void func_0018179C(const Name &name, s128 pos, f32 t)
{
    if (strncmp((const char *)&name, D_006CFD20, 3) == 0 || strncmp((const char *)&name, D_006CFD28, 3) == 0) {
        Name copy(name);
        func_0036484C(&copy, pos, 0, t);
    } else {
        func_0036252C(name, pos, 64, 64, 0, 0, 0, t);
    }
}

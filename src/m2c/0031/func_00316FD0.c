#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } T;
extern T D_00696CA0;
extern T D_00696CD0;
void func_0057BA00(T *);

s32 func_00316FD0(void) {
    s32 r = 0;

    func_0057BA00(&D_00696CA0);
    if (D_00696CA0.f8 != 0 || (func_0057BA00(&D_00696CD0), D_00696CD0.f8 != 0))
        r = 1;
    return r;
}

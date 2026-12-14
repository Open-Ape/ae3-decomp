#include "common.h"
#include "m2c_macros.h"

typedef struct {
    s32 x[3];
    s32 c;
    f32 d;
    s32 e;
} S;

void func_005094C4(S *, S *);

typedef struct { char unused; } CopyTag;

S *func_00509808(S *arg0, S *arg1, S *arg2, CopyTag tag) {
    s32 n;
    for (n = arg1 - arg0; n > 0; n--) {
        --arg2;
        --arg1;
        func_005094C4(arg2, arg1);
        arg2->c = arg1->c;
        arg2->d = arg1->d;
        arg2->e = arg1->e;
    }
    return arg2;
}

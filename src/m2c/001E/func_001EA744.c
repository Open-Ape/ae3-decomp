#include "common.h"

typedef struct Str {
    char *p;
} Str;

typedef struct Obj {
    Str s0;
    s32 pad[2];
    Str s1;
    Str s2;
    Str s3;
    Str s4;
} Obj;

extern Obj *D_0063F968;
extern u8 D_0072BFB4;
s32 func_001EA9E4(char *p);
s32 func_001E9670(Str *s);

#define LEN(s) (((s32 *)(s)->p)[-3])

void func_001EA744(void)
{
    Obj *o = D_0063F968;
    o->s0.p[LEN(&o->s0)] = D_0072BFB4;
    func_001EA9E4(o->s0.p);
#ifndef VERSION_SCPS_15096
    if (LEN(&D_0063F968->s1) != 0) {
        func_001E9670(&D_0063F968->s1);
    }
    if (LEN(&D_0063F968->s2) != 0) {
        func_001E9670(&D_0063F968->s2);
    }
    if (LEN(&D_0063F968->s3) != 0) {
        func_001E9670(&D_0063F968->s3);
    }
    if (LEN(&D_0063F968->s4) != 0) {
        func_001E9670(&D_0063F968->s4);
    }
#endif
}

#include "common.h"
typedef struct { s128 lo, hi; } Name;
extern s32 D_00649910;
extern const char D_00712338[];
extern s8 D_00742240;
extern Name D_00742250;

Name func_00350C18(const char *, s32, s32, s32);
Name Octaword_fromText(const char *);

Name *func_0034A7FC(void)
{
    Name *result;
    Name tmp;
    if (!D_00742240) D_00742240 = 1;
    result = &D_00742250;
    tmp = func_00350C18(D_00712338, D_00649910, 0, 0);
    *result = tmp;
    tmp = Octaword_fromText((const char *)result + 3);
    *result = tmp;
    return result;
}

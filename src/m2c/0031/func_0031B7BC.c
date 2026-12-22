#include "common.h"

typedef struct {
    u128 q[2];
} Name;
void *func_0025F0CC(Name *);
s32 func_0025F14C(void *, Name *);

s32 func_0031B7BC(Name *p)
{
    Name tmp = *p;
    return func_0025F14C(func_0025F0CC(p), &tmp);
}

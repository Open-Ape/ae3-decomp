#include "common.h"
#include "m2c_macros.h"

s32 func_0024E514(void *p, int i)
{
    int *q = M2C_FIELD(p, int **, 12);
    q += i;
    return *q;
}

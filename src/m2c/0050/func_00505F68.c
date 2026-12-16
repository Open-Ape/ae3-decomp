#include "common.h"

extern s128 D_006493A0[];
s128 func_002475AC(s128);

void *func_00505F68(s128 *self, void *result)
{
    s128 value = self[1];
    D_006493A0[0] = func_002475AC(value);
    D_006493A0[1] = func_002475AC(value);
    return result;
}

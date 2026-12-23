#include "common.h"

void _set_sreg(s32 *a, s32 *b)
{
    ((s32 *)b[7])[a[4]] = a[5];
}

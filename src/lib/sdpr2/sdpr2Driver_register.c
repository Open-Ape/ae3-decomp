#include "common.h"

extern void *D_00746DF8;

s32 sdpr2Driver_register(void *p)
{
    if (D_00746DF8 != NULL)
        return -1;
    D_00746DF8 = p;
    return 0;
}

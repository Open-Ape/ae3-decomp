#include "common.h"

s32 ***func_00253074(void);
int func_002533BC(void **p, const void *key, int i);
u8 func_00267D2C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

u8 func_00267CC0(void *self, s32 arg1, const void *key, s32 arg3)
{
    return func_00267D2C(self, arg1, func_002533BC((void **)func_00253074(), key, 0), arg3);
}

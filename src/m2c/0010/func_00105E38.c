#include "common.h"

s32 func_001C55B4(void **arg0, s32 arg1);
typedef float v4sf __attribute__((vector_size(16)));
v4sf func_00105E18(void *arg0);

u128 func_00105E38(void **arg0, s32 arg1)
{
    return (u128)func_00105E18((void *)func_001C55B4(arg0, arg1));
}

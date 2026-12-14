#include "common.h"

typedef struct Mgr Mgr;
s32 func_00521D50(Mgr *, const char *, s32, u8);

s32 func_0028A3D0(Mgr **mgr, const char *name, s32 arg, s32 flag)
{
    return func_00521D50(*mgr, name, arg, (u8)flag);
}

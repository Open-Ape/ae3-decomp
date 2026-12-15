#include "common.h"

typedef struct E_func_0028A624 {
    s32 a;
    void *p;
    s32 c;
    s32 d;
} E_func_0028A624;

s32 func_0028A624(E_func_0028A624 ***arg0, s32 arg1)
{
    E_func_0028A624 *e = **arg0;
    e += arg1;
    return (*(u64 *)((u8 *)e->p + 0x10) >> 34) & 1;
}

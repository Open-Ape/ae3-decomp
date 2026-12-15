#include "common.h"

typedef struct E_func_0028A798 {
    s32 a;
    void *p;
    s32 c;
    s32 d;
} E_func_0028A798;

s32 func_0028A798(E_func_0028A798 ***arg0, s32 arg1)
{
    E_func_0028A798 *e = **arg0;
    e += arg1;
    return (*(u64 *)((u8 *)e->p + 0x10) >> 20) & 0x3F;
}

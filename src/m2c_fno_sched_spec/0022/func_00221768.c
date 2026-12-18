#include "common.h"

typedef struct { s128 a, b; } Val32;
extern Val32 D_006E48F0, D_006E4910;
s32 func_00236908(void);
s32 *func_002716BC(void);
Val32 *func_003714A0(Val32 *, s32 *, void *);
s32 func_00290EC4(s32);

s32 func_00221768(void)
{
    Val32 value, key;
    int useDefault = func_00236908();
    const Val32 *fallback = &D_006E48F0;
    /* matching device: prepare a0 before the branch and reload it after the lookup. */
    register Val32 *arg asm("a0") = &value;

    if (useDefault) {
        value = *fallback;
    } else {
        /* matching device: with -fno-sched-spec the shared address fills the delay slot. */
        asm("" :: "r"(fallback));
        s32 *table = func_002716BC();
        key = D_006E4910;
        func_003714A0(&value, table, &key);
        arg = &value;
    }
    return func_00290EC4((s32)arg);
}

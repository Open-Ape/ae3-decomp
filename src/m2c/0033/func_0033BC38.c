#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033B204();             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */

void func_0033BC38(void **arg0, s32 arg1, void *arg2, void *arg3) {
    s32 base;
    void **slot;
    void *p;

    if (((s32 **)arg0)[0][1] == 0) {
        return;
    }
    base = (s32)arg0 + 0x20;
    slot = (void **)((arg1 << 2) + base);
    {
        p = *slot;
        if (p != NULL) {
            func_0033B204(p);
            func_0041A3B0(p);
            *slot = NULL;
        }
        p = func_0041B800(0x80);
        func_0033AF20(p, arg0, arg2, arg3);
        *slot = p;
    }
}

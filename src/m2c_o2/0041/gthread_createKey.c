#include "common.h"

s32 *gthread_getKeysInUse(void);
s32 DIntr(void);
s32 EIntr(void);

/* Reserves one of eight keys for values that each thread has for itself; fails if no destructor is given, but does not
 * keep the destructor. */
s32 gthread_createKey(s32 *out, s32 flag)
{
    s32 *p;
    s32 i;
    s32 st;

    i = 0;
    p = gthread_getKeysInUse();
    st = DIntr();
    for (; i < 8; i++, p++) {
        if (*p == 0 && flag) {
            *p = 1;
            if (st) {
                EIntr();
            }
            *out = i;
            return 0;
        }
    }
    if (st) {
        EIntr();
    }
    return -1;
}

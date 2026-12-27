#include "common.h"

extern s32 D_007696C0;
s32 *gthread_getValues(void);
s32 *gthread_getKeysInUse(void);
s32 QueryIntrContext(void);
s32 GetThreadId(void);
void free(void *);

/* Would free the exception state of a thread at its end; it is handed over when the thread key is created, but never
 * stored there, so nothing calls it. */
void get_globals_dtor(void *p)
{
    s32 id = D_007696C0;

    if (p != 0) {
        s32 *a = gthread_getValues();
        s32 *b = gthread_getKeysInUse();

        if (id < 9 && b[id] != 0) {
            s32 idx = 0;

            if (QueryIntrContext() != 1) {
                idx = GetThreadId();
            }
            a[idx * 8 + id] = 0;
        }
        if (p != 0) {
            free(p);
        }
    }
}

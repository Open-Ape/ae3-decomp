#include "common.h"

typedef struct {
    s32 f0;
    s32 count;
    s32 ids[1];
} Set25D;

void **func_00252E1C(void);
void func_00252CA4(void *mgr, s32 h, s32 id);

s32 func_0025D6A4(Set25D *self, s32 id)
{
    s32 ret = -1;
    void *mgr = func_00252E1C();
    s32 n = self->count;
    s32 i;

    if (n > 0) {
        i = 0;
    loop:
        {
            s32 *slot = (s32 *)(i * 4 + (s32)self->ids);
            if (*slot == -1) {
                *slot = id;
                /* matching device: preserve the neighboring load and store order. */
                while (0) {}
                func_00252CA4(mgr, self->f0, id);
                ret = i;
                goto done;
            }
        }
        i++;
        if (i < n)
            goto loop;
    }
done:
    return ret;
}

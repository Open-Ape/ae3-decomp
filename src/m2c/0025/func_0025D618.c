#include "common.h"

typedef struct {
    s32 f0;
    s32 count;
    s32 ids[1];
} Set25D;

void *func_00252E1C(void);
void func_00252C88(void *mgr, s32 h);
void func_0025D738(Set25D *self, s32 i);

void func_0025D618(Set25D *self)
{
    s32 i;

    if (self->count > 0) {
        i = 0;
    loop:
        {
            u8 *e = (u8 *)self + i * 4;
            if (*(s32 *)(e + 8) != -1)
                func_0025D738(self, i);
        }
        i++;
        if (i < self->count)
            goto loop;
    }
    if (self->count > 0)
        func_00252C88(func_00252E1C(), self->f0);
    self->count = 0;
}

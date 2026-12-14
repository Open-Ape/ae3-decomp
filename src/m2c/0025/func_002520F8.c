#include "common.h"

u8 func_0024E840(void *);
s32 func_0024E6F4(void *, s32);

typedef struct {
    u8 pad[0x10];
    void *f10;
} S_2520F8;

u8 func_002520F8(S_2520F8 *self, u8 wait)
{
    u8 ret = 1;

    if (self->f10 != 0) {
        if (wait != 0) {
            while (!func_0024E840(self->f10)) {
                func_0024E6F4(self->f10, wait);
            }
            ret = 1;
        } else {
            ret = func_0024E840(self->f10);
        }
    }
    return ret;
}

#include "common.h"

void func_001DEEA4(void *p, s32 j, s32 i);
s32 func_001DF144(void *self, s32 x);
s32 func_001DF214(void *self);
void *func_001E96DC(void);

void func_001DF270(u8 **self)
{
    s32 i;
    s32 j;
    u8 *p;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            p = *self + i * 0x140;
            p += j * 0x14;
            func_001DEEA4(p + 8, j, i);
        }
    }
    func_001DF144(self, 0);
    func_001DF214(self);
    func_001DF144(func_001E96DC(), 1);
}

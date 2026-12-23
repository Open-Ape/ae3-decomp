#include "common.h"

extern s32 D_006A2E40;
extern s32 D_006A2E44;
extern u8 D_00771288[];
void *memset(void *, s32, u32);

void sceSifInitRebootNotify(void)
{
    D_006A2E40 = 0;
    D_006A2E44 = 0;
    memset(D_00771288, 0, 0x200);
}

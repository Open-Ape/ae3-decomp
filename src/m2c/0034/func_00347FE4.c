#include "common.h"

void func_00348404(void *);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_0035C5A0(char *);
extern s32 D_00697640[];

void func_00347FE4(void *self)
{
    s32 i;
    func_00348404(self);
    for (i = 0; i < 2; i++) {
        s32 *slot = &D_00697640[i];
        if (func_0037052C(*slot) & 0xFF)
            func_0035C5A0((char *)func_003704E8(*slot));
    }
}

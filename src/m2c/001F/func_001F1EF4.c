#include "common.h"

s32 *func_0028A31C(void);
s32 func_0028A4B0(s32 **, s32);
s32 func_0028A4DC(s32 **, s32);
s32 func_0028A508(s32 *, const char *);
extern s32 D_006465D0;
extern const char D_006DC610[];

void func_001F1EF4(void)
{
    s32 id = func_0028A508(func_0028A31C(), D_006DC610);
    u8 *row = (u8 *)func_0028A4B0((s32 **)func_0028A31C(), id);
    s32 base, count, first;
    func_0028A4DC((s32 **)func_0028A31C(), id);
    base = D_006465D0;
    row += 0xC800;
    count = 99;
    D_006465D0 = base + 1;
    first = base + 101;
    do {
        s32 j = first;

        do {
            u8 *dst = row + j;
            j++;
            *dst = 0;
        } while (j < first + 100);
        count--;
        row += 512;
    } while (count >= 0);
}

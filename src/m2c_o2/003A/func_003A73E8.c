#include "common.h"

s32 func_003A7390(u8 *);
s32 func_003A85E0(void *, void *);
void func_003A8490(void *, void *);
s32 func_003AEB90(char *);
void func_003AED00(void *);

s32 func_003A73E8(u8 *h, s32 mode)
{
    s32 err;
    if (func_003A7390(h))
        return 3;
    if (*(s32 *)(h + 8) != 0x100001)
        return 4;
    if (*(s32 *)(h + 12) == mode)
        return 0;
    switch (mode) {
    case 0:
        func_003AED00(h);
        func_003A8490(h + 16, h + 16);
        *(s32 *)(h + 12) = 0;
        break;
    case 1:
        err = func_003A85E0(h + 16, h + 16);
        if (err)
            return err;
        *(s32 *)(h + 12) = mode;
        func_003AEB90((char *)h);
        break;
    }
    return 0;
}

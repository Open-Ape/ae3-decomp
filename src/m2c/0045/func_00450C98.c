#include "common.h"

extern s32 *entities_find_0020B130(const void *);

s32 func_00450C98(u8 *self)
{
    s32 *p;
    if (!entities_find_0020B130(self + 0x10))
        return 0;
    p = entities_find_0020B130(self + 0x10);
    if (p[0xDC / 4])
        return 1;
    return p[0xE0 / 4] != 0;
}

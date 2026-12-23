#include "common.h"

int entities_find_0020B130(u8 *);
extern u8 D_006BA018[], D_006BA240[];

u8 *func_0044F10C(u8 *p)
{
    return entities_find_0020B130(p + 16) ? D_006BA018 : D_006BA240;
}

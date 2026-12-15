#include "common.h"

typedef struct {
    u8 pad[0x70];
    s32 value;
} Item_00278E20;

typedef struct {
    u8 pad[0xC];
    Item_00278E20 **items;
} S_00278E20;

s32 func_00519C1C(S_00278E20 *p, s32 key);

s32 func_00278E20(S_00278E20 *p, s32 key, s32 value)
{
    s32 i = func_00519C1C(p, key);
    s32 r;

    if (i >= 0) {
        u8 *e = (u8 *)p->items + i * 4;
        (*(Item_00278E20 **)e)->value = value;
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

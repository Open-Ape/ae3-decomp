#include "common.h"

typedef struct {
    u8 pad[0x74];
    s32 value;
} Item_00279368;

typedef struct {
    u8 pad[0xC];
    Item_00279368 **items;
} Tbl_00279368;

s32 func_00279350(Tbl_00279368 **p, s32 key);

s32 func_00279368(Tbl_00279368 **p, s32 key, s32 value)
{
    s32 i = func_00279350(p, key);

    if (i >= 0) {
        u8 *e = (u8 *)(*p)->items + i * 4;
        Item_00279368 *it = *(Item_00279368 **)e;
        s32 old = it->value;
        it->value = value;
        return old;
    } else {
        return value;
    }
}

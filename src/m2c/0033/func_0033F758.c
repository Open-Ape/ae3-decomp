#include "common.h"

typedef struct {
    s32 v[10];
} Table;

extern Table D_007110E8;

s32 func_0033F758(u8 *self)
{
    Table table;
    u8 *obj = *(u8 **)(*(u8 **)(self + 4) + 0x40);

    /* matching device: schedule copy addresses before testing the override. */
    if (__builtin_expect(*(s32 *)(obj + 0x484) > 0, 0)) {
        return *(s32 *)(obj + 0x488);
    } else {
        table = D_007110E8;
        s32 value = *(s32 *)(obj + 0x840);
        /* matching device: separate the descending index and table address. */
        register s32 i asm("t5") = 9;
        register u32 cursor asm("t6");
        cursor = (u32)&table.v[9];
        /* matching device: materialize the index before the address. */
        asm("" : "+r"(i));
        do {
            s32 current = *(s32 *)cursor;
            if (current < value)
                return i;
            cursor -= sizeof(s32);
            /* matching device: finish the address update before decrementing i. */
            asm("" : : "r"(cursor));
        } while (--i >= 0);
        return 6;
    }
}

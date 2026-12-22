#include "common.h"

typedef struct { s32 a, b, c, d, e; } Entry;
typedef struct { s32 a, b, c; } Item;
extern Entry D_006E5868[];
s32 func_00229220(void *, s32);
void func_00221E58(void *, s32);

void func_002271BC(u8 *self)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        Entry *entry = D_006E5868;
        Item *item;

        /* matching device: keeps the table address as the first operand of the addition. */
        __asm__("" : "+r"(entry));
        entry += i;
        item = &(*(Item **)(self + 0x18))[i];
        func_00221E58(item, func_00229220(self + 0x14, entry->d));
    }
}

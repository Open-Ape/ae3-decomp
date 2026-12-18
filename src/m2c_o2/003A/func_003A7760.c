#include "common.h"

s32 func_003A7620(void *);
s32 func_003A7668(void *);
void func_003A7650(s32 *, s32);

/* matching device: -O2 for the table walk. */
/* The table appears to hold 12-byte records with addresses at offsets 0 and 8. */
s32 func_003A7760(u8 *data)
{
    s32 result = func_003A7620(data);
    if (result != 0)
        return result;
    if (func_003A7668(data) == 0)
        return 4;
    if (*(u16 *)(data + 0x16) == 1)
        return 0;
    s32 count = *(u16 *)(data + 0x14);
    s32 i = 0;
    s32 delta;
    if (count) {
        delta = -(s32)data;
        s32 offset = 0;
        do {
            ++i;
            func_003A7650((s32 *)(*(u8 **)(data + 0x1C) + offset), delta);
            s32 *second = (s32 *)(*(u8 **)(data + 0x1C) + offset + 8);
            offset += 12;
            func_003A7650(second, delta);
        } while (i < count);
    } else {
        delta = -(s32)data;
    }
    func_003A7650((s32 *)(data + 0x20), delta);
    func_003A7650((s32 *)(data + 0x24), delta);
    func_003A7650((s32 *)(data + 0x28), delta);
    func_003A7650((s32 *)(data + 0x1C), delta);
    *(u16 *)(data + 0x16) = 1;
    return 0;
}

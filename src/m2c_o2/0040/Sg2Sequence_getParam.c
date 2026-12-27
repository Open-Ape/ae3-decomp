#include "common.h"

s32 dptoli(f64);
extern u8 D_0074E440[];
static inline u8 *entry(s32 index)
{
    return (index << 7) + D_0074E440;
}

/* Returns one setting of a music sequence, or 0 for settings that cannot be read; nothing calls this. */
s32 Sg2Sequence_getParam(s32 index, s32 field)
{
    f64 number;
    s32 value = 0;

    if (index >= 0) {
        switch (field) {
        case 0x2:
            value = *(s32 *)(entry(index) + 0x10);
            break;
        case 0x200:
            number = *(f64 *)(entry(index) + 0x30);
            value = dptoli(number);
            break;
        case 0x8:
            value = *(s32 *)(entry(index) + 0x1C);
            break;
        case 0x4:
            value = *(s32 *)(entry(index) + 0x18);
            break;
        }

    }
    return value;
}

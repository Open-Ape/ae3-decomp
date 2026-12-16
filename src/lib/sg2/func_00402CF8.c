#include "common.h"

typedef struct {
    u8 pad[0x30];
    u16 *table;
} Bank;

typedef struct {
    u8 pad[0x14];
    Bank *bank;
    u8 rest[0x14];
} Slot;

extern Slot D_0074F840[];
s32 func_00402AB0(s32);

u8 *func_00402CF8(s32 id, s32 index)
{
    Slot *slot = &D_0074F840[id];
    s32 valid = func_00402AB0(id);
    u8 *result = 0;
    if (valid && slot->bank) {
        u16 *p = slot->bank->table;
        if (p && !((u32)p & 1) && index <= p[0])
        {
            u16 offset = p[index + 1];
            if (offset != 0xFFFF)
                result = (u8 *)p + offset;
        }
    }
    return result;
}

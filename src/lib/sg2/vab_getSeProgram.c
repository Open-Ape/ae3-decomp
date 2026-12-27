#include "common.h"

typedef struct {
    u8 pad[0x44];
    u16 *table;
} Bank;

typedef struct {
    u8 pad[0x14];
    Bank *bank;
    u8 rest[0x14];
} Slot;

extern Slot D_0074F840[];
s32 vab_isOpen(s32);

u8 *vab_getSeProgram(s32 id, s32 index)
{
    Slot *slot = &D_0074F840[id];
    s32 valid = vab_isOpen(id);
    u8 *result = 0;
    if (valid && slot->bank) {
        u16 *p = slot->bank->table;
        if (p && !((u32)p & 1) && index <= p[0])
            result = (u8 *)p + p[index + 1];
    }
    return result;
}

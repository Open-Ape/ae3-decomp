/* matching device: -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"

typedef struct { s32 pad, value; } Bank;
typedef struct { s32 valid; u8 pad[0x10]; Bank *bank; u8 rest[0x14]; } Slot;

extern Slot D_0074F840[];
s32 vab_isOpen(s32);

static inline s32 Value(Slot *entry)
{
    s32 value = -1;
    if (entry->valid)
        value = entry->bank->value;
    return value;
}

/* Returns the second word of a bank's header, whose meaning is open, or -1 if the bank is not open; no caller is known. */
s32 vab_getHeaderSecondWord(s32 id)
{
    Slot *entry = &D_0074F840[id];
    s32 valid = vab_isOpen(id);
    s32 result = -1;
    if (valid)
        result = Value(entry);
    return result;
}

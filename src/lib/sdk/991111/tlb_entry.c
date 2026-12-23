#include "common.h"

s32 _SetTLBEntry(u32 index, u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1);

s32 SetTLBEntry(u32 index, u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    if (index < 13 || index >= 48)
        return -1;
    return _SetTLBEntry(index, pageMask, entryHi, entryLo0, entryLo1);
}

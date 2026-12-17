/* matching device: -Os -G0 -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"

typedef struct { u16 tag; u8 pad[14]; } Slot;
extern s32 D_0062EBA0;
extern Slot *D_0062EB94;
extern s32 DIntr(void);
extern s32 func_0043FBF0(void);

s32 func_001013EC(s32 index)
{
    s32 enabled, negative, freeSlot;
    u16 *tag;
    if ((negative = index < 0) || index >= D_0062EBA0)
        return -1;
    enabled = DIntr();
    tag = &D_0062EB94[index].tag;
    freeSlot = *tag == 0xFFFF;
    if (enabled)
        func_0043FBF0();
    return freeSlot;
}

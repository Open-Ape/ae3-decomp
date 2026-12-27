#include "common.h"

/* Sg2 slot table: 0x30 entries of 0xE8 bytes at D_0074B700. The words at +0x14/+0x18 are pointer-typed
 * (a different alias set from the int fields), which is what lets the scheduler order the stores like retail. */
typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} Sg2SlotLink;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    Sg2SlotLink link;
    u8 pad[0xE8 - 0x1C];
} Sg2Slot;

extern Sg2Slot D_0074B700[];

/* Marks a voice as taken for a purpose, such as 3 for streams, while it does not belong to a player yet. */
void Sg2Slot_setType(s32 arg0, u32 arg1)
{
    if (arg1 < 0x30) {
        Sg2Slot *p = &D_0074B700[arg1];
        Sg2SlotLink *l = &p->link;
        p->unk0 = 0;
        p->unk4 = arg0;
        l->unk8 = (void *)-1;
        l->unk4 = (void *)-1;
        p->unkC = -1;
    }
}

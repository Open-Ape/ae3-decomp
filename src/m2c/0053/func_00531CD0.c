#include "mc_access.h"

/* matching device: a pointer to the object that moves on by one slot, so that slots[0] is the next one. */
#define NEXT_SLOT(self) ((McAccess *)((SaveSlot *)(self) + 1))

/* Marks the saved games that are not on the card: there is nothing to read, and the next save writes them. */
void func_00531CD0(McAccess *self)
{
    s32 left = MC_SLOTS - 1;
    McAccess *next = self;

    do {
        left--;
        if (!next->slots[0].present)
            next->slots[0].dirty = next->slots[0].loaded = 1;
        next = NEXT_SLOT(next);
    } while (left >= 0);
}

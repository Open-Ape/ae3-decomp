#include "mc_access.h"

s32 func_005319A8(SaveData *save, const void *data, s32 size);

/* matching device: a pointer to the object that moves on by one slot, so that slots[0] is the next one. */
#define NEXT_SLOT(self) ((McAccess *)((SaveSlot *)(self) + 1))

/* Starts to read all saved games for the menu. */
void func_00530158(McAccess *object)
{
    McAccess *self = object;
    McAccess *next = object;
    s32 left = MC_SLOTS - 1;

    do {
        next->slots[0].present = 0;
        next->slots[0].loaded = 0;
        next->slots[0].dirty = 0;
        func_005319A8(next->slots[0].save, 0, 0);
        next = NEXT_SLOT(next);
    } while (--left >= 0);
    self->error = 0;
    self->hasIconSys = 0;
    self->hasIcon = 0;
    self->found = 0;
    self->operation = MC_READ;
    self->step = MC_LIST_FILES;
}

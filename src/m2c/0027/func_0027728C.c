/* Switch the object to a new mode: release the slot held in the old mode's table, then take a slot in the new one. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 counts[1];
} Table27728C;

typedef struct {
    u8 pad0[0x94];
    s32 mode;
    s32 slot;
} Obj27728C;

Table27728C *func_0027723C(Obj27728C *self, s32 mode);
s32 func_00519800(Table27728C *table, s32 kind, s32 arg);

void func_0027728C(Obj27728C *self, s32 mode)
{
    Table27728C *table;

    if (self->slot >= 0) {
        s32 *counts;

        table = func_0027723C(self, self->mode);
        if (table != NULL) {
            counts = table->counts;
            counts[self->slot]--;
        }
    }
    self->mode = mode;
    table = func_0027723C(self, mode);
    switch (mode) {
    case 0:
        self->slot = -1;
        break;
    case 1:
        self->slot = func_00519800(table, 2, 0);
        break;
    case 2:
        self->slot = func_00519800(table, 3, 0);
        break;
    case 3:
        self->slot = func_00519800(table, 4, 0);
        break;
    }
}

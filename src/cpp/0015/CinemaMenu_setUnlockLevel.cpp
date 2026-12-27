#include "common.h"

/* Inferred from the mode-dependent counts and zero-terminated lists. */
struct Menu {
    u8 pad[0x140];
    s32 count;
    s32 items[10];
    s32 selected;
};

extern "C" void CinemaMenu_placeItems(Menu *, s32);

/* Chooses which icons the menu shows: level 0 has four of them, level 3 has nine; the second argument is the icon that
 * is selected first. */
extern "C" void CinemaMenu_setUnlockLevel(Menu *self, s32 mode, s32 selected)
{
    switch (mode) {
    case 0: self->count = 4; break;
    case 1: self->count = 6; break;
    case 2: self->count = 7; break;
    case 3: self->count = 9; break;
    }

    switch (mode) {
    case 0:
        self->items[3] = 0;
        self->items[2] = 3;
        self->items[1] = 1;
        self->items[0] = 9;
        break;
    case 1:
        self->items[5] = 0;
        self->items[4] = 4;
        self->items[3] = 2;
        self->items[2] = 3;
        self->items[1] = 1;
        self->items[0] = 9;
        break;
    case 2:
        self->items[6] = 0;
        self->items[5] = 6;
        self->items[4] = 4;
        self->items[3] = 2;
        self->items[2] = 3;
        self->items[1] = 1;
        self->items[0] = 9;
        break;
    case 3:
        self->items[8] = 0;
        self->items[7] = 8;
        self->items[6] = 7;
        self->items[5] = 6;
        self->items[4] = 4;
        self->items[3] = 2;
        self->items[2] = 3;
        self->items[1] = 1;
        self->items[0] = 9;
        break;
    }
    self->selected = selected;
    CinemaMenu_placeItems(self, selected);
}

#include "common.h"
#include "m2c_macros.h"

void (**filmSave_getInstance(M2C_UNK))();
typedef struct { s32 a; u8 pad[0x2C]; } S1531D4;
extern S1531D4 D_00633C18[];

/* Finds the place of a kind of menu item in the table of the ten items, -1 if it is not there. */
s32 CinemaMenu_getItemIndex(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_00633C18[i].a == arg1) {
            return i;
        }
    }
    return -1;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsPauseMenu_close(s32);
extern M2C_UNK **D_00693D24;

/* Switches the menu with its lines off when the pause ends. */
void mgsPause_closeMenu(void) {
    mgsPauseMenu_close(M2C_FIELD(D_00693D24, s32 *, 0x10));
}

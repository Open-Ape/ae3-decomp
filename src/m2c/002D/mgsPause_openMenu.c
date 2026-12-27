#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsPauseMenu_open(s32, M2C_UNK, M2C_UNK);
extern M2C_UNK **D_00693D24;

/* Opens the menu itself as soon as the background of the pause has finished its opening. */
void mgsPause_openMenu(void) {
    mgsPauseMenu_open(M2C_FIELD(D_00693D24, s32 *, 0x10), 0, 0);
}

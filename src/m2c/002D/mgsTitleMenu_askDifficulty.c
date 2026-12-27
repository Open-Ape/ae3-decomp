#include "common.h"
#include "m2c_macros.h"

extern void *D_00693D20;

/* Makes the title menu ask for the difficulty when it returns; the save screen calls it after loading a save that was
 * made after the ending. */
void mgsTitleMenu_askDifficulty(void) {
    if (D_00693D20 != NULL) {
        M2C_FIELD(D_00693D20, s32 *, 0x1D0) = 1;
    }
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK memcpy(s32, s32, M2C_UNK);

/* Copies one film record into the spare record; done when the player chooses saving in the studio menu, so that it
 * survives a reload of the list. */
void FilmList_copyToSpare(void *arg0, s32 arg1) {
    memcpy(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s32 *, 0xC) + (arg1 << 8), 0x100);
}

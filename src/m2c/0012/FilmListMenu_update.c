#include "common.h"
#include "m2c_macros.h"

M2C_UNK MenuPointer_update(s32);

/* Moves the pointer of the film list one picture further. */
void FilmListMenu_update(void *arg0) {
    MenuPointer_update(M2C_FIELD(arg0, s32 *, 0x5C));
}

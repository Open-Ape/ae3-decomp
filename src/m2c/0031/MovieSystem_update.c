#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
extern s64 D_00696FD0;
extern s64 D_00696FD8;

/* Notes at the start of a frame how many fields of the picture have been shown. */
void MovieSystem_update(void) {
    D_00696FD8 = D_00696FD0;
}

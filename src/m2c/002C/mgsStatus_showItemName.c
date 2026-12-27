#include "common.h"
#include "m2c_macros.h"

M2C_UNK **mgsItemName_create();
extern void *D_00693A1C;

/* Shows a short text at its place in the world when the player takes an item or has no room for it, and for a dog tag
 * or a freed hostage. */
void mgsStatus_showItemName(s128 arg0, s32 arg1) {
    if (D_00693A1C != NULL) {
        mgsItemName_create(M2C_FIELD(D_00693A1C, s32 *, 0x29C), arg0, arg1);
    }
}

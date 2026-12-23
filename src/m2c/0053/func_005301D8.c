#include "mc_access.h"

u8 func_00531F18(McAccess *self, s32 slot); /* McAccess::decodeData */
void func_00531CFC(McAccess *self); /* it has no use for the argument */

/* Loads one saved game after the other and takes over what each of them has unlocked. */
void func_005301D8(McAccess *self)
{
    s32 i;

    for (i = 0; i < MC_SLOTS; i++) {
        if (func_00531F18(self, i))
            func_00531CFC(self);
    }
}

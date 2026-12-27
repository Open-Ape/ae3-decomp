#include "common.h"
#include "m2c_macros.h"

s32 PlayerState_isForOther(void *, s32);
void PlayerState_setInner(void *, s32);
s32 PlayerState_updateAll(void *);

s32 PlayerState_changeTo(void *self, s32 current)
{
    while (current) {
        M2C_FIELD(self, u8 *, 0x2A) = 1;
        if (PlayerState_isForOther(self, current))
            return current;
        PlayerState_setInner(self, current);
        current = PlayerState_updateAll(M2C_FIELD(self, void **, 0x24));
    }
    return 0;
}

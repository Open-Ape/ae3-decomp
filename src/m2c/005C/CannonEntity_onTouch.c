#include "common.h"
#include "game/entity/CannonEntity.h"
s32 entity_existsAndIsPlayer();

void CannonEntity_onTouch(CannonEntity *self, s32 arg1, s32 arg2, s32 arg3)
{
    u32 temp_s0;

    if (entity_existsAndIsPlayer(arg1) != 0) {
        temp_s0 = arg3 - 0x64;
        if (temp_s0 < 6U) {
            self->target = temp_s0;
        }
        self->touched = 1;
    }
}

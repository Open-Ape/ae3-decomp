/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/InfraredRaysEntity.h"
s32 PlaceholderTable_find();
u128 getPlayerPosition();
extern s32 stagePlaceholders;

/* The position of one end of the ray, 0 or 1; it follows an object of the stage if the settings name one. */
s128 InfraredRaysEntity_getEndPoint(InfraredRaysEntity *self, s32 arg1) {
    s128 var_v0;
    void *var_a1;
    void *var_v0_2;

    if (arg1 == 0) {
        var_v0_2 = self->first;
        var_a1 = &self->settings.firstPoint;
        if (var_v0_2 != NULL) {
            goto block_2;
        }
        goto block_4;
    }
    if (arg1 == 1) {
        var_v0_2 = self->second;
        if (var_v0_2 == NULL) {
            var_a1 = &self->settings.secondPoint;
block_4:
            var_v0 = M2C_FIELD((void *)PlaceholderTable_find(stagePlaceholders, var_a1), s128 *, 0x20);
        } else {
block_2:
            var_v0 = M2C_FIELD(var_v0_2, s128 *, 0x30);
        }
    } else {
        var_v0 = getPlayerPosition();
    }
    return var_v0;
}

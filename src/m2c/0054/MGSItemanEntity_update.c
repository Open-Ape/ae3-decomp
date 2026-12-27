#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSItemanEntity.h"
s32 Matrix_invert();
s32 I3dPreparedCamera_getWorldToView();
void Matrix_construct();
s32 MGSItem_update();
extern void *D_0064943C;

void MGSItemanEntity_update(MGSItemanEntity *self) {
    u8 sp[0x40];
    s32 temp_s0;
    s32 temp_s1;
    s32 var_v0;

    temp_s1 = (s32)self->items;
    if (temp_s1 != 0) {
        temp_s0 = I3dPreparedCamera_getWorldToView(M2C_FIELD(D_0064943C, s32 *, 4));
        Matrix_construct(sp);
        Matrix_invert(sp, temp_s0);
        var_v0 = temp_s1;
        do {
            var_v0 = MGSItem_update(var_v0, (*(s128 *)(sp + 48)));
        } while (var_v0 != 0);
    }
}

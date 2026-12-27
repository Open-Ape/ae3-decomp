#include "common.h"
#include "m2c_macros.h"
#include "game/entity/GuideEntity.h"

M2C_UNK guide_deleteSign(s32);
M2C_UNK guide_releaseLayouts();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK GuideEntity_vtable;

void GuideEntity_delete(GuideEntity *self) {
    s32 temp_t6;

    self->vtable = &GuideEntity_vtable;
    temp_t6 = (s32)self->sign;
    if (temp_t6 != 0) {
        guide_deleteSign(temp_t6);
        *(s32 *)&self->sign = 0;
    }
    guide_releaseLayouts();
    self->vtable = &Entity_vtable;
    operator_delete(self);
}

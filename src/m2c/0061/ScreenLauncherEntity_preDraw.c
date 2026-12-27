#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ScreenLauncherEntity.h"

s32 entities_find(void *);
M2C_UNK EntityHandle_assign(void *, s32);
s32 EntityHandle_isValid(void *);

void ScreenLauncherEntity_preDraw(ScreenLauncherEntity *self) {
    void *var_s1;
    void *temp_t5;
    void *var_s0;

    var_s0 = self;
    var_s1 = &self->triggerEntity[0];
    temp_t5 = self->holder.screen;
    M2C_FIELD(self, u8 *, 0x100) = (u8) M2C_FIELD(self, u8 *, 0x110);
    if (temp_t5 != NULL) {
        M2C_FIELD(temp_t5, u8 *, 4) = (u8) M2C_FIELD(temp_t5, u8 *, 5);
        M2C_FIELD(M2C_FIELD(temp_t5, void **, 0), void (**)(void *), 8)(temp_t5);
    }
    if (EntityHandle_isValid(var_s1) == 0) {
        EntityHandle_assign(var_s1, entities_find(var_s0 + 0xB0));
    }
}

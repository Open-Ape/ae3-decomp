#include "common.h"
#include "m2c_macros.h"
#include "game/scripts/ScreenLauncherEvent.h"

M2C_UNK StationCommentSlot_destruct();
M2C_UNK operator_delete();
extern void *ModelEvent_vtable;
extern void *ScreenLauncherEvent_vtable;

void ScreenLauncherEvent_delete(ScreenLauncherEvent *self) {
    void **temp_t6;

    self->vtable = &ScreenLauncherEvent_vtable;
    temp_t6 = self->unknown_8;
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    StationCommentSlot_destruct((u8 *)self + 0x40);
    self->vtable = &ModelEvent_vtable;
    operator_delete(self);
}

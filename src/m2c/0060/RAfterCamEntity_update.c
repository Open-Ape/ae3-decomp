#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/entity/RAfterCamEntity.h"

void cameras_change(s32, s32, f32);
/* The tail call also passes the subobject in a0 and zero in a1. */
void cameras_changeByName(void *, s32, f32);
void **playerCamera_findInterface(void);
int playerCamera_find(void);
s32 MessagePipe_takeText(s32, const char *);
void RAfterCamEntity_followMotion(void *);
extern s128 D_0071C630; /* "MessagePipe" */
extern const char D_0071C640[];
extern const char D_0071C648[];

void RAfterCamEntity_update(RAfterCamEntity *self) {
    s32 mode;
    void **manager;

    RAfterCamEntity_followMotion(self);
    mode = self->on;
    switch (mode) {
    case 0:
        if (MessagePipe_takeText(((Entity *)self)->vtable->query((Entity *)self, D_0071C630), D_0071C648) != 0) {
            self->on = 1;
            cameras_changeByName(&self->settings.name, 0, self->settings.timeEnabled);
            return;
        }
        break;
    case 1:
        if (MessagePipe_takeText(((Entity *)self)->vtable->query((Entity *)self, D_0071C630), D_0071C640) != 0) {
            self->on = 0;
            manager = playerCamera_findInterface();
            M2C_FIELD(*manager, void (**)(void **), 0x18)(manager);
            cameras_change(playerCamera_find(), 0, self->settings.timeDisabled);
            return;
        }
        break;
    }
}

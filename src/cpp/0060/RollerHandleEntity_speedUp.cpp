#include "common.h"
#include "game/entity/RollerHandleEntity.h"

/* Layout inferred from the event kind, per-frame adjustment and state change. */
struct SettingEvent { u8 pad[0x48]; s32 kind; };

extern "C" {
extern const char D_0071C090[], D_0071C0B0[], D_0071C0C8[], D_0071C0E0[], D_0071C0F8[], D_0071C118[];
extern f32 game_pictureTime;
extern s32 D_0064991C;
extern void *D_00699A00;
f32 TrapConfig_getNumber(void *, const char *);
s32 entity_existsAndIsPlayer(SettingEvent *);
s32 isSlingshot(SettingEvent *);

/* Makes the handle turn faster after a hit; the added speed and the seconds of boost depend on the costume and the
 * weapon of the player. */
void RollerHandleEntity_speedUp(RollerHandleEntity *self, SettingEvent *event)
{
    f32 rate = 0.1f;
    self->boostTime = TrapConfig_getNumber(D_00699A00, D_0071C090);
    if (entity_existsAndIsPlayer(event)) {
        if (D_0064991C == 1)
            self->boostTime = TrapConfig_getNumber(D_00699A00, D_0071C0B0);
        else if (D_0064991C == 5)
            self->boostTime = TrapConfig_getNumber(D_00699A00, D_0071C0E0);
        else
            rate = TrapConfig_getNumber(D_00699A00, D_0071C0C8);
    } else if (event->kind == 7 && isSlingshot(event)) {
        if (D_0064991C == 2)
            rate = TrapConfig_getNumber(D_00699A00, D_0071C118);
        else
            rate = TrapConfig_getNumber(D_00699A00, D_0071C0F8);
    }
    self->stopFrames = 3;
    self->speed += rate * self->push / game_pictureTime;
}
}

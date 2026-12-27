#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/ShieldRobot.h"
s32 enemySound_keepAlive(void *, void *, f32);

/* Keeps the pistol sound alive, if present, before drawing the attacking robot. */
s32 ShieldRobot_preDrawImpulse(ShieldRobot *self) {
    u8 sp[0x10];
    *(s128 *)sp = M2C_FIELD(self->model, s128 *, 0x40);
    enemySound_keepAlive(&self->unknown_CD4, sp, 1.0f);
    return 0;
}

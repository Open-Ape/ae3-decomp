#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/PowerLoader.h"
s32 enemySound_keepAlive(void *, void *, f32);

/* Keeps the movement sound alive, if present, before drawing the approaching loader. */
s32 PowerLoader_preDrawApproach(PowerLoader *self) {
    u8 sp[0x10];
    *(s128 *)sp = M2C_FIELD(self->body, s128 *, 0x40);
    enemySound_keepAlive(&self->handle, sp, 1.0f);
    return 0;
}

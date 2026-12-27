#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Camera.h"

M2C_UNK ClutAnimation_update();
M2C_UNK Zenmai_update();
s128 NavMover_move();
void cameraEnemy_putOnGround();
M2C_UNK enemy_CameraLook_update();
void Puppet_setPosition();
void Puppet_update();

/* Updates aiming, state, animation and flash, advances movement actions when no debris controls the body and refreshes
 * the puppet, winding key and palette each frame. */
s32 enemy_Camera_update(enemy_Camera *self, void *arg1) {
    s128 sp;
    s128 sp10;
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_t7;
    void *temp_s2;

    enemy_CameraLook_update(&self->unknown_660);
    temp_s2 = &self->second;
    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = self->a5B8;
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, &self->a5B8);
    temp_a0_3 = self->unknown_5E8;
    M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, &self->unknown_5E8);
    if ((s32)self->state == 0) {
        temp_t7 = self->first;
        M2C_FIELD(*temp_t7, M2C_UNK (**)(void **, void *), 0x40)(temp_t7, &self->first);
        temp_a0_4 = self->second;
        M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, temp_s2);
        temp_a0_5 = self->third;
        M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, &self->third);
        if (M2C_FIELD(*M2C_FIELD(temp_s2, void ***, 4), s32 (**)(s32), 8)(self->unknown_4C8) == 2) {
            sp = M2C_FIELD(self->body, s128 *, 0x40);
            sp10 = NavMover_move((u8 *)self + 0x380, &sp, 1);
            Puppet_setPosition(self->body, &sp10);
            cameraEnemy_putOnGround(self->body);
        }
    }
    Puppet_update(self->body);
    Zenmai_update((u8 *)self + 0x7F0);
    self->unknown_910 = (f32) self->unknown_89C;
    ClutAnimation_update((u8 *)self + 0x8C0);
    return 0;
}

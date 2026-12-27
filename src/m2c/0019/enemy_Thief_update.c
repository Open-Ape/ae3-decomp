#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Thief.h"

M2C_UNK ClutAnimation_update();
M2C_UNK Zenmai_update();
s128 NavMover_move();
void thief_putOnGround();
void Puppet_setPosition();
void Puppet_update();

/* Advances the state and actions, applies navigation and conditional ground correction, then updates the puppet, key
 * and palette animations. */
s32 enemy_Thief_update(enemy_Thief *self, void *arg1) {
    s128 sp;
    s128 sp10;
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_a0_6;
    void **temp_a0_7;
    void **temp_a0_8;
    void **temp_a0_9;
    void *temp_s2;

    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    temp_s2 = &self->vertical_state;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = self->steps;
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, &self->steps);
    temp_a0_3 = self->nextSteps;
    M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, &self->nextSteps);
    temp_a0_4 = self->mover_steps;
    M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, &self->mover_steps);
    temp_a0_5 = self->vertical_state;
    M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, temp_s2);
    temp_a0_6 = self->unknown_58C;
    M2C_FIELD(*temp_a0_6, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_6, &self->unknown_58C);
    temp_a0_7 = self->thirdSteps;
    M2C_FIELD(*temp_a0_7, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_7, &self->thirdSteps);
    temp_a0_8 = self->fourthSteps;
    M2C_FIELD(*temp_a0_8, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_8, &self->fourthSteps);
    if (self->unknown_748 < 0.0f) {
        self->unknown_748 = 0.0f;
    }
    sp = M2C_FIELD(self->body, s128 *, 0x40);
    sp10 = NavMover_move((u8 *)self + 0x3A0, &sp, 1);
    Puppet_setPosition(self->body, &sp10);
    temp_a0_9 = M2C_FIELD(arg1, void ***, 4);
    if (M2C_FIELD(*temp_a0_9, s32 (**)(void **), 8)(temp_a0_9) != 5) {
        if (M2C_FIELD(*M2C_FIELD(temp_s2, void ***, 4), s32 (**)(s32), 8)(self->unknown_4E8) == 2) {
            thief_putOnGround(self->body);
        }
    }
    Puppet_update(self->body);
    Zenmai_update((u8 *)self + 0x760);
    self->unknown_880 = (f32) self->unknown_80C;
    ClutAnimation_update((u8 *)self + 0x830);
    ClutAnimation_update((u8 *)self + 0x888);
    return 0;
}

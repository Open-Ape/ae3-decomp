#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyUfo.h"
M2C_UNK ClutAnimation_update();
M2C_UNK Zenmai_update();
s128 NavMover_move();
s128 enemy_MonkeyUfo_getHoverPosition();
void enemy_MonkeyUfoLaser_update();
void Puppet_setPosition();
void Puppet_update();

/* Advances the active UFO's state, actions, hover height, navigation, puppet, palettes, rider and laser each frame. */
s32 enemy_MonkeyUfo_update(enemy_MonkeyUfo *self, void *arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void **temp_a0;
    void **temp_a0_10;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_a0_6;
    void **temp_a0_7;
    void **temp_a0_8;
    void **temp_a0_9;
    void *var_s0;

    var_s0 = self;
    if (self->flag702 != 0) {
        temp_a0 = M2C_FIELD(arg1, void ***, 4);
        M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
        temp_a0_2 = M2C_FIELD(var_s0, void ***, 0x5F8);
        M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, var_s0 + 0x5F8);
        temp_a0_3 = M2C_FIELD(var_s0, void ***, 0x464);
        M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, var_s0 + 0x464);
        temp_a0_4 = M2C_FIELD(var_s0, void ***, 0x4A4);
        M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, var_s0 + 0x4A4);
        temp_a0_5 = M2C_FIELD(var_s0, void ***, 0x54C);
        M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, var_s0 + 0x54C);
        temp_a0_6 = M2C_FIELD(var_s0, void ***, 0x5AC);
        M2C_FIELD(*temp_a0_6, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_6, var_s0 + 0x5AC);
        temp_a0_7 = M2C_FIELD(var_s0, void ***, 0x668);
        M2C_FIELD(*temp_a0_7, M2C_UNK (**)(void **, void *), 0x2C)(temp_a0_7, var_s0 + 0x668);
        temp_a0_8 = M2C_FIELD(var_s0, void ***, 0x628);
        M2C_FIELD(*temp_a0_8, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_8, var_s0 + 0x628);
        M2C_FIELD(var_s0, f32 *, 0x6E8) = (f32) (M2C_FIELD(var_s0, f32 *, 0x6E8) + M2C_FIELD(var_s0, f32 *, 0x6EC));
        M2C_FIELD(sp, s128 *, 0) = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x24), s128 *, 0x40);
        M2C_FIELD(sp, s128 *, 0x10) = enemy_MonkeyUfo_getHoverPosition(var_s0, sp);
        Puppet_setPosition(M2C_FIELD(var_s0, void **, 0x24), &M2C_FIELD(sp, s128 *, 0x10));
        M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x24), s128 *, 0x40);
        M2C_FIELD(sp, s128 *, 0x30) = NavMover_move(var_s0 + 0x360, &M2C_FIELD(sp, s128 *, 0x20), 1);
        Puppet_setPosition(M2C_FIELD(var_s0, void **, 0x24), &M2C_FIELD(sp, s128 *, 0x30));
        temp_a0_9 = M2C_FIELD(var_s0, void ***, 0x654);
        M2C_FIELD(*temp_a0_9, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_9, var_s0 + 0x654);
        Puppet_update(M2C_FIELD(var_s0, void **, 0x24));
        Zenmai_update(var_s0 + 0x710);
        M2C_FIELD(var_s0, f32 *, 0x830) = (f32) M2C_FIELD(var_s0, f32 *, 0x7BC);
        ClutAnimation_update(var_s0 + 0x7E0);
        ClutAnimation_update(var_s0 + 0x838);
        if (M2C_FIELD(var_s0, u8 *, 0x701) != 0) {
            temp_a0_10 = M2C_FIELD(var_s0, void ***, 0x8B0);
            M2C_FIELD(*temp_a0_10, M2C_UNK (**)(void **, void *), 0x3C)(temp_a0_10, var_s0 + 0x8B0);
        }
        enemy_MonkeyUfoLaser_update(var_s0 + 0xBC0);
    }
    return 0;
}

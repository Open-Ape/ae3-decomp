#include "common.h"
#include "m2c_macros.h"
int zak_btk_Machine_dispatch();
M2C_UNK ClutAnimation_update();
void Zenmai_update();
s128 NavMover_move();
void butanko_putOnGround();
void Puppet_setPosition();
void Puppet_update();

/* Updates state, actions, model, key and palettes each frame, keeps it on the mesh unless jumping or destroyed, and
 * requests an encounter once the helmet is lost. */
s32 enemy_Butanko_update(void *arg0, void *arg1) {
    s128 sp, sp10;
    void **temp_a0;
    void **temp_a0_10;
    void **temp_a0_11;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_a0_6;
    void **temp_a0_7;
    void **temp_a0_8;
    void **temp_a0_9;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s0 = arg0;
    var_s1 = arg1;
    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    var_s2 = var_s0 + 0x514;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = M2C_FIELD(var_s0, void ***, 0x608);
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, var_s0 + 0x608);
    temp_a0_3 = M2C_FIELD(var_s0, void ***, 0x6FC);
    M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, var_s0 + 0x6FC);
    temp_a0_4 = M2C_FIELD(var_s0, void ***, 0x4D4);
    M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, var_s0 + 0x4D4);
    temp_a0_5 = M2C_FIELD(var_s0, void ***, 0x514);
    M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, var_s2);
    temp_a0_6 = M2C_FIELD(var_s0, void ***, 0x5BC);
    M2C_FIELD(*temp_a0_6, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_6, var_s0 + 0x5BC);
    temp_a0_7 = M2C_FIELD(var_s0, void ***, 0x638);
    M2C_FIELD(*temp_a0_7, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_7, var_s0 + 0x638);
    temp_a0_8 = M2C_FIELD(var_s0, void ***, 0x68C);
    M2C_FIELD(*temp_a0_8, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_8, var_s0 + 0x68C);
    temp_a0_9 = M2C_FIELD(var_s0, void ***, 0x728);
    M2C_FIELD(*temp_a0_9, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_9, var_s0 + 0x728);
    if (M2C_FIELD(var_s0, f32 *, 0x7B8) < 0.0f) {
        M2C_FIELD(var_s0, f32 *, 0x7B8) = 0.0f;
    }
    if (M2C_FIELD(*M2C_FIELD(var_s2, void ***, 4), s32 (**)(s32), 8)(M2C_FIELD(var_s0, s32 *, 0x518)) == 2) {
        temp_a0_10 = M2C_FIELD(var_s1, void ***, 4);
        if (M2C_FIELD(*temp_a0_10, s32 (**)(void **), 8)(temp_a0_10) != 4) {
            sp = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x20), s128 *, 0x40);
            sp10 = NavMover_move(var_s0 + 0x3D0, &sp, 1);
            Puppet_setPosition(M2C_FIELD(var_s0, void **, 0x20), &sp10);
            butanko_putOnGround(M2C_FIELD(var_s0, void **, 0x20));
        }
    }
    Puppet_update(M2C_FIELD(var_s0, void **, 0x20));
    Zenmai_update(var_s0 + 0x7D0);
    M2C_FIELD(var_s0, f32 *, 0xCE0) = (f32) M2C_FIELD(var_s0, f32 *, 0x87C);
    ClutAnimation_update(var_s0 + 0xC90);
    ClutAnimation_update(var_s0 + 0xCE8);
    if (M2C_FIELD(var_s0, s32 *, 0x7A8) == 1) {
        void ***slot = (void ***)(var_s0 + 0x8A0);
        if (M2C_FIELD(var_s0, u8 *, 0xC74) == 0) {
            M2C_FIELD(var_s0, s32 *, 0x7A8) = 0;
            zak_btk_Machine_dispatch(var_s1, 5);
        } else {
            temp_a0_11 = *slot;
            M2C_FIELD(*temp_a0_11, M2C_UNK (**)(void **, void *), 0x50)(temp_a0_11, slot);
        }
    }
    return 0;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_System_unregisterSpawnPlace();
M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
void enemySpawnRing_remove();
extern s32 D_006B6530;
extern s32 D_006B6534;
extern M2C_UNK State_enemyspawn_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &State_enemyspawn_vtable;
    var_s0 = arg0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x58);
    if (temp_t6 == 0) {
        goto block_2;
    }
    enemy_System_unregisterSpawnPlace(temp_t6);
block_2:
    D_006B6534 -= 1;
    enemySpawnRing_remove((u8 *)var_s0 + 0x48, var_s0, &D_006B6530);
    EntityState_destruct_base(var_s0);
    if (release)
        operator_delete(var_s0);
    return;
}

void State_enemyspawn_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void State_enemyspawn_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}

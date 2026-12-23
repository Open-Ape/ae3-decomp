#include "common.h"
#include "m2c_macros.h"

void EnemyEntity_zak_dro_yel_doInteract(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x90);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0xE0)(temp_a0, arg0 + 0x90);
}

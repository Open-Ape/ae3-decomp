#include "common.h"
#include "m2c_macros.h"

void EnemyEntity_default_doInteract(void *arg0) {
    void **temp_t7;

    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE4), s32 *, 0xD4) != 0) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x144);
        M2C_FIELD(*temp_t7, M2C_UNK (**)(void **, void *), 0x108)(temp_t7, arg0 + 0x144);
    }
}

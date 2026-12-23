#include "common.h"
#include "m2c_macros.h"

void EnemyEntity_zak_btk_nrm_doInteract(void *arg0) {
    void **temp_t7;

    if (M2C_FIELD(arg0, u8 *, 0xE50) == 0) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x90);
        M2C_FIELD(*temp_t7, M2C_UNK (**)(void **, void *), 0xC0)(temp_t7, arg0 + 0x90);
    }
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_dro_Machine_dispatch(void *, M2C_UNK);

/* Resets the sequence cursor and requests idle, once the entity has created and initialized the thief. */
s32 enemy_Thief_start(void **arg0, void *arg1) {
    M2C_FIELD(*arg0, M2C_UNK (**)(void **), 0xE4)(arg0);
    zak_dro_Machine_dispatch(arg1, 0xA);
    return 0;
}

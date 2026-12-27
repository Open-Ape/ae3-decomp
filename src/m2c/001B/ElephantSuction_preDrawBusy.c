#include "common.h"
#include "m2c_macros.h"
s32 enemySound_keepAlive(void *, void *, f32);

/* Before drawing, refreshes the suction sound if it is still playing. */
s32 ElephantSuction_preDrawBusy(void *arg0) {
    u8 sp[0x10];
    *(s128 *)sp = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x38), s128 *, 0x40);
    enemySound_keepAlive(arg0 + 0x34, sp, 1.0f);
    return 0;
}

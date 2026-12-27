#include "common.h"

s32 SHandle_isAlive(s32);
s32 SHandle_none(void);

/* Clears the stored sound handle only if it is live and reports whether it was cleared. */
s32 enemySound_clearHandle(s32 *self) {
    s32 ret;
    if ((u8)SHandle_isAlive(*self) == 0) {
        ret = 0;
    } else {
        *self = SHandle_none();
        ret = 1;
    }
    return ret;
}

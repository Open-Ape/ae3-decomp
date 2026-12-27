#include "common.h"
#include "m2c_macros.h"

/* Increments the thief's collected item count by one for each pickup. */
void ThiefItemCatcher_collect(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t6, s32 *, 0x764) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x764) + 1);
}

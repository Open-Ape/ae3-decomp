#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoftTriangle_construct();

/* Prepares an empty casing slot with a physics body and no scene model. */
void enemy_MonkeyRobotCartridge_construct(void *arg0) {
    SoftTriangle_construct(arg0);
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
}

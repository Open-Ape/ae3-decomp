#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoftTriangle_construct();

/* Initializes a cartridge base with no scene model during derived construction. */
void enemy_MonkeyRobotCartridge_construct_base(void *arg0) {
    SoftTriangle_construct(arg0);
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
}

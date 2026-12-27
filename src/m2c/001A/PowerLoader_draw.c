#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_draw(s32);

/* Draws the loader's main puppet during rendering. */
s32 PowerLoader_draw(void *arg0) {
    Puppet_draw(M2C_FIELD(arg0, s32 *, 0x20));
    return 0;
}

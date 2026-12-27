#include "common.h"
#include "m2c_macros.h"

/* Tells the radar where a security camera hangs, for its dot. */
s128 MGSMonicaCamera_getPosition(void *arg0) {
    return M2C_FIELD(arg0, s128 *, 0x70);
}

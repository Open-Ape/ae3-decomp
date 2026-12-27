#include "common.h"
#include "m2c_macros.h"

/* Tells the radar in which direction a security camera looks at the moment. */
s128 MGSMonicaCamera_getAim(void *arg0) {
    return M2C_FIELD(arg0, s128 *, 0x90);
}

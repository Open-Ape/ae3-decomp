#include "common.h"
#include "m2c_macros.h"

void *PlayerBody_getMotion(void *arg0) {
    return M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4);
}

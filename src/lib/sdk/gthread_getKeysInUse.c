#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_0069E694)();
extern M2C_UNK D_006A0BE0;

M2C_UNK *gthread_getKeysInUse(void) {
    return &D_006A0BE0;
}

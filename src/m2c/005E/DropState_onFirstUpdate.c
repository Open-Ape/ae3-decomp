#include "common.h"
#include "m2c_macros.h"

void DropState_onFirstUpdate(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s8 *, 0x198) = 1;
}

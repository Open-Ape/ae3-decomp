#include "common.h"
#include "m2c_macros.h"

void DropableEntity_onTouch(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x3C4) = 1;
}

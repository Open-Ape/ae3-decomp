#include "common.h"
#include "m2c_macros.h"

void ExploadeEntity_preDraw(void *arg0) {
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg0, s128 *, 0x70);
}

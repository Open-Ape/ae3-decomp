#include "common.h"
#include "m2c_macros.h"

void AlertTriggerEntity_preDraw(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x84) = (u8) M2C_FIELD(arg0, u8 *, 0x94);
}

#include "common.h"
#include "m2c_macros.h"

void KeepWatchOnEntity_preDraw(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0xB4);
}

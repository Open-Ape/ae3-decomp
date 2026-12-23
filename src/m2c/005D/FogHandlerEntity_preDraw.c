#include "common.h"
#include "m2c_macros.h"

void FogHandlerEntity_preDraw(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x344) == 0) {
        M2C_FIELD(arg0, u8 *, 0x344) = 1U;
    }
}

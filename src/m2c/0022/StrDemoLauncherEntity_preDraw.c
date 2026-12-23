#include "common.h"
#include "m2c_macros.h"

void StrDemoLauncherEntity_preDraw(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xD8) = (u8) M2C_FIELD(arg0, u8 *, 0xE8);
}

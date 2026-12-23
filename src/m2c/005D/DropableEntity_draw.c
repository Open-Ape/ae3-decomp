#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037A598();
s32 isDebugDisplayOn();
extern M2C_UNK D_00718028;

void DropableEntity_draw(void *arg0) {
    if (isDebugDisplayOn() != 0) {
        func_0037A598(M2C_FIELD(arg0, s128 *, 0x30), &D_00718028, arg0 + 0x10);
    }
}

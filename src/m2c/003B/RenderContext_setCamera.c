#include "common.h"
#include "m2c_macros.h"

/* Sets the camera for everything that is drawn into this context from now on. */
s32 RenderContext_setCamera(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x834) = arg1;
    return 0;
}

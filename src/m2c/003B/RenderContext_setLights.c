#include "common.h"
#include "m2c_macros.h"

/* Sets the lights for all models that are drawn into this context from now on. */
s32 RenderContext_setLights(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x82C) = arg1;
    return 0;
}

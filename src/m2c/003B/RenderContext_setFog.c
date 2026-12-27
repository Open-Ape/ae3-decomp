#include "common.h"
#include "m2c_macros.h"

/* Sets the fog for everything that is drawn into this context from now on; 0 means none. */
s32 RenderContext_setFog(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x830) = arg1;
    return 0;
}

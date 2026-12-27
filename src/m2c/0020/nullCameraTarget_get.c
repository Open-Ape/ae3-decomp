#include "common.h"
#include "m2c_macros.h"

M2C_UNK atexit(void (*)());
void nullCameraTarget_destructAtExit();
extern M2C_UNK NullCameraTarget_vtable;
extern s8 D_0073B478;
extern M2C_UNK *D_0073B480;

/* The one camera target that does nothing and whose vectors are all zero; made at the first call. */
M2C_UNK **nullCameraTarget_get(void) {
    if (D_0073B478 == 0) {
        D_0073B480 = &NullCameraTarget_vtable;
        D_0073B478 = 1;
        atexit(nullCameraTarget_destructAtExit);
    }
    return &D_0073B480;
}

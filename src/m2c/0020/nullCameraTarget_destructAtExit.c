#include "common.h"
#include "m2c_macros.h"

M2C_UNK NullCameraTarget_destruct(M2C_UNK **);
extern M2C_UNK *D_0073B480;

/* Destroys the static camera target that does nothing; runs at the end of the program. */
void nullCameraTarget_destructAtExit(void) {
    NullCameraTarget_destruct(&D_0073B480);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraSceneProcess_destruct(M2C_UNK **);
extern M2C_UNK *D_0073B490;

/* Destroys the static process of the cameras; runs at the end of the program. */
void cameras_destructProcessAtExit(void) {
    CameraSceneProcess_destruct(&D_0073B490);
}

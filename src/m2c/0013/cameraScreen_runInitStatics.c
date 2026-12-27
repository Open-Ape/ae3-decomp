#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameraScreen_initStatics(M2C_UNK, M2C_UNK);

/* Runs once at program start and prepares the static vectors of the camera screen. */
void cameraScreen_runInitStatics(void) {
    cameraScreen_initStatics(1, 0xFFFF);
}

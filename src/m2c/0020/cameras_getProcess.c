#include "common.h"
#include "m2c_macros.h"

M2C_UNK atexit(void (*)());
void cameras_destructProcessAtExit();
extern M2C_UNK CameraSceneProcess_vtable;
extern s8 D_0073B488;
extern M2C_UNK *D_0073B490;

/* The process that lets the scene run all cameras each frame; made at the first call. */
M2C_UNK **cameras_getProcess(void) {
    if (D_0073B488 == 0) {
        D_0073B490 = &CameraSceneProcess_vtable;
        D_0073B488 = 1;
        atexit(cameras_destructProcessAtExit);
    }
    return &D_0073B490;
}

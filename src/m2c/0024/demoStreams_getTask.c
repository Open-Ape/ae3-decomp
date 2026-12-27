#include "common.h"
#include "m2c_macros.h"

M2C_UNK atexit();
extern M2C_UNK DemoStreamTask_vtable;
extern s8 D_0073F240;
typedef struct { void *vt; s32 pad; s64 x; } S73F248;
extern S73F248 D_0073F248;
extern M2C_UNK demoStreams_destroyTask;

/* The process that keeps the demo streams going while a stage or a real-time demo runs. */
void *demoStreams_getTask(void) {
    if (D_0073F240 != 0) {
        goto block_2;
    }
    D_0073F248.vt = &DemoStreamTask_vtable;
    D_0073F248.x = 0;
    D_0073F240 = 1;
    atexit(&demoStreams_destroyTask);
block_2:
    return &D_0073F248;
}

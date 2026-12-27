#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK atexit(void (*)());
void ipicStreams_destructTask();
extern M2C_UNK IpicStreamTask_vtable;
extern s8 D_00741928;
extern M2C_UNK *D_00741930;

/* The process that keeps the films of single pictures going in stages and in the monkey book. */
M2C_UNK **ipicStreams_getTask(void) {
    if (D_00741928 == 0) {
        D_00741930 = &IpicStreamTask_vtable;
        D_00741928 = 1;
        atexit(ipicStreams_destructTask);
    }
    return &D_00741930;
}

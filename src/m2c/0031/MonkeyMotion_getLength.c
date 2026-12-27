#include "common.h"
#include "m2c_macros.h"
s32 I3dMotionHandle_construct();

/* Gives how long the whole motion takes, in seconds of real play. */
f32 MonkeyMotion_getLength(void *arg0) {
    u8 sp[0x10];
    f32 temp_f20;

    I3dMotionHandle_construct(sp, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0xFC));
    temp_f20 = M2C_FIELD(*(*(void ** *)(sp + 0)), f32 (**)(void **), 0x18)((*(void ** *)(sp + 0))) * M2C_FIELD(arg0, f32 *, 0x24);
    if ((*(void ** *)(sp + 0)) != NULL) {
        M2C_FIELD(*(*(void ** *)(sp + 0)), void (**)(void **), 4)((*(void ** *)(sp + 0)));
    }
    return temp_f20;
}

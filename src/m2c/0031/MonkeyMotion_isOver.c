#include "common.h"
#include "m2c_macros.h"
s32 I3dMotionHandle_construct();
extern f32 game_pictureTime;

/* True from the last frame of the motion on; the processes then go on with the next step. */
s32 MonkeyMotion_isOver(void **arg0) {
    u8 sp[0x10];
    f32 temp_f20;
    s32 var_v0;
    void *temp_t6;

    I3dMotionHandle_construct(sp, M2C_FIELD(*arg0, s32 *, 0xFC));
    temp_f20 = M2C_FIELD(*(*(void ** *)(sp + 0)), f32 (**)(void **), 0x18)((*(void ** *)(sp + 0)));
    if ((*(void ** *)(sp + 0)) != NULL) {
        M2C_FIELD(*(*(void ** *)(sp + 0)), void (**)(void **), 4)((*(void ** *)(sp + 0)));
    }
    temp_t6 = *arg0;
    temp_f20 -= game_pictureTime * M2C_FIELD(temp_t6, f32 *, 0xF8);
    var_v0 = 1;
    if (!(temp_f20 < M2C_FIELD(temp_t6, f32 *, 0x100))) {
        var_v0 = 0;
    }
    return var_v0;
}

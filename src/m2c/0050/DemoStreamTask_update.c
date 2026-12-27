#include "common.h"
#include "m2c_macros.h"
s32 demoStreams_advanceAll();
s64 MovieSystem_getFrameFieldCount();
extern u8 D_00635548;

/* Measures how many fields of the picture have passed since the last frame and moves all demo streams on, unless the
 * game is paused. */
void DemoStreamTask_update(void *arg0)
{
    s32 var_s1;

    var_s1 = 0;
    if (M2C_FIELD(arg0, s64 *, 8) != 0) {
        var_s1 = (s32)(MovieSystem_getFrameFieldCount() - M2C_FIELD(arg0, s64 *, 8));
    }
    M2C_FIELD(arg0, s64 *, 8) = MovieSystem_getFrameFieldCount();
    if ((D_00635548 == 0) && (var_s1 != 0)) {
        demoStreams_advanceAll(var_s1);
    }
}

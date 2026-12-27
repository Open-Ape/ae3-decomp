#include "common.h"
#include "m2c_macros.h"

extern void *_Znwj(u32);
extern void _ZdlPv(void *);
extern void I3dMotionHandle_construct(void *, s32);

/* Length of the path in seconds. */
f32 PathMotion_getLength(void *arg0) {
    f32 temp_f20;
    void ***temp_v0;
    void **temp_a0;
    void **temp_t7;

    temp_v0 = _Znwj(4);
    I3dMotionHandle_construct(temp_v0, M2C_FIELD(*(void **)arg0, s32 *, 0xB0));
    temp_a0 = *temp_v0;
    temp_f20 = M2C_FIELD(*temp_a0, f32 (**)(void **), 0x18)(temp_a0);
    /* matching device: retain the null check before destruction. */
    __asm__("" : "+r"(temp_v0));
    if (temp_v0 != NULL) {
        temp_t7 = *temp_v0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        _ZdlPv(temp_v0);
    }
    return temp_f20;
}

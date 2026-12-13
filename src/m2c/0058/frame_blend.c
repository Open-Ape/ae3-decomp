#include "common.h"
#include "m2c_macros.h"

f32 func_00344DC4(void *);
extern void *D_00697154;

s32 func_0058C6D8(void *self) {
    f32 frame;
    f32 blend;

    frame = func_00344DC4(M2C_FIELD(self, void **, 0x20));
    if ((frame > 10.0f) && (frame < 17.0f)) {
        blend = M2C_FIELD(D_00697154, f32 *, 0xC4);
        M2C_FIELD(D_00697154, f32 *, 0xC4) = (f32) (blend + ((0.9f - blend) * 0.3f));
    }
    M2C_FIELD(D_00697154, s128 *, 0xB0) = 0;
    M2C_FIELD(D_00697154, f32 *, 0xC0) = 6.0f;
    M2C_FIELD(D_00697154, s128 *, 0xA0) = 0;
    return 0;
}

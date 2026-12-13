#include "common.h"
#include "m2c_macros.h"

void func_002E4E44(void *object) {
    f32 position;
    u16 flags;

    position = M2C_FIELD(object, f32 *, 0x6D8);
    if (position <= 0.0f) {
        M2C_FIELD(object, u16 *, 0x6EC) = (u16) (M2C_FIELD(object, u16 *, 0x6EC) | 1);
    }
    flags = M2C_FIELD(object, u16 *, 0x6EC);
    if (((u8)flags & 1) && (position >= 1.0f)) {
        M2C_FIELD(object, u16 *, 0x6EC) = (u16) (flags | 2);
    }
}

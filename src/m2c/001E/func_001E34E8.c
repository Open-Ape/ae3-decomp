#include "common.h"

typedef struct {
#ifdef VERSION_SCPS_15096
    u8 pad[0x44];
#else
    u8 pad[0x40];
#endif
    f32 x;
    f32 y;
} Obj;

extern const f32 D_006DB798;

void func_001E34E8(Obj *self, f32 x, f32 y) {
    if (x != D_006DB798)
        self->x = x;
    if (y != D_006DB798)
        self->y = y;
}

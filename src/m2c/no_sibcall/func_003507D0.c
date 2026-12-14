#include "common.h"

s32 func_00350754(void *);
s32 func_001D8594(void);
s32 func_00246F88(void *, s32);
s32 func_001D8530(s32, s32);

extern u8 D_00713128[];

typedef struct {
    u8 pad[0x3C];
    s32 f3C;
} Object;

s32 func_003507D0(Object *self)
{
    s32 r;
    if (func_00350754(self) != 0) {
        r = func_001D8530(func_00246F88(D_00713128, func_001D8594()), 9);
    } else {
        r = self->f3C;
    }
    return r;
}


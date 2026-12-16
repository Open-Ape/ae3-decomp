/* matching device: -O2 for instruction scheduling and register allocation. */
#include "common.h"

void func_00343FB8(void *);
s32 func_00351218(void *);

typedef struct {
    u8 pad0[0x84C];
    s32 f84C;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[8];
    s32 anim[2];
} Actor;

extern const s32 D_00710850[2];

s32 func_005A92D8(Actor *self)
{
    Body *b = self->body;
    func_00343FB8(b);
    if (b->f84C == 0) {
        s32 x = D_00710850[0];
        s32 y = D_00710850[1];
        self->anim[0] = x;
        self->anim[1] = y;
        return func_00351218(self);
    }
    return 0;
}

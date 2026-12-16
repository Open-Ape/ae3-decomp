#include "common.h"
#include "m2c_macros.h"

void *func_00344D90(void *);
f32 func_00345160(void *);
s32 func_00351218(void *);
f32 func_005A6330(u8 *);
f32 func_005A63B8(void *);
s32 func_005A7490(void *);
extern void *D_00697CF4;
/* The two adjacent words are copied as a single transition record. */
typedef struct { s32 first, second; } State;
extern const State D_0070FF88;

s32 func_005A5AD0(void *self)
{
    f32 scale;
    s32 state;
    s32 transition;
    void *target;
    void *player;

    player = M2C_FIELD(self, void **, 0x20);
    state = M2C_FIELD(player, s32 *, 0x84C);
    if (state != 0) {
        /* matching device: preserve the distinct state checks before the input call. */
        __asm__("" : "+r"(state));
        if (state != 1) return 0;
    }
    transition = func_00345160(player) >= 0.98f ? 2 : 0;
    if (transition != 0) {
        M2C_FIELD(self, State *, 0x2C) = D_0070FF88;
        return func_00351218(self);
    }

    scale = M2C_FIELD(D_00697CF4, f32 *, 0x20);
    M2C_FIELD(self, f32 *, 0x38) = (f32) (func_005A63B8(self) * scale);
    M2C_FIELD(self, f32 *, 0x3C) = (f32) (func_005A6330(self) * scale);
    target = M2C_FIELD(func_00344D90(player), void **, 8);
    f32 speed = func_00345160(player);
    M2C_FIELD(M2C_FIELD(target, void **, 0x148), f32 *, 0x34) = speed * 0.83333325f + 0.5f;
    return func_005A7490(self);
}

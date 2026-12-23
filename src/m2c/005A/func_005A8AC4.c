#include "common.h"

typedef struct { s32 x, y; } Pair;
typedef struct { u8 pad[0x20]; void *owner; u8 skip[8]; Pair value; } Self;
typedef struct { u8 pad[0x40]; s32 active; } State;
typedef struct { u8 pad[0x140]; State *state; } Result;

extern Pair D_007107A8;
extern const char D_007107B0[];
s32 func_00350FA8(s32, s32);
void *func_00344DA0(void *);
Result *func_0031AF8C(void *, void *, s32, f32);
s32 func_00351218(Self *);

s32 func_005A8AC4(Self *self)
{
    u8 name[0x30];
    void *owner = self->owner;
    func_00350FA8((s32)name, (s32)D_007107B0);
    func_0031AF8C(func_00344DA0(owner), name, 0, 1.0f)->state->active = 1;
    /* matching device: retain the two words in their transfer registers */
    register Pair * pair asm("t4") = &D_007107A8;
    register s32 x asm("t7") = D_007107A8.x;
    register s32 y asm("t6") = pair->y;
    asm("" : "+r"(x));
    self->value.x = x;
    self->value.y = y;
    return func_00351218(self);
}

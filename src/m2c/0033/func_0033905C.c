#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Name;

/* Inferred from the pointer chain and the flag cleared after the call. */
typedef struct {
    u8 pad[0x6C];
    u8 *p6C;
} Inner;

typedef struct {
    u8 pad[0x30];
    s128 position;
    u8 pad2[0x58 - 0x40];
    Inner *p58;
    u8 pad3[0x3FA - 0x5C];
    u8 active;
} Obj;

/* matching device: preserve the two name reads across the conditional call. */
extern volatile Name D_0070F3E0;
void func_00349CB8(s32, s32);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);

void func_0033905C(Obj *self, u8 show)
{
    if (self->active != 0) {
        func_00349CB8((s32)(self->p58->p6C + 0x3D0), 0);
        self->active = 0;
        if (show) {
            Name copy = D_0070F3E0;
            s128 position;
            /* matching device: load the position after both halves of the name. */
            asm("lq %0,%1" : "=r"(position) : "m"(self->position), "r"(copy.b));

            func_0036252C(&copy, position, 0x40, 0x40, 0, 0, 0, 1.0f);
        }
    }
}

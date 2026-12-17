#include "common.h"

typedef struct { s128 a, b; } Name;
typedef struct {
    s32 pad, count, index;
    u8 active, padD[3];
    s32 mode;
    f32 step, value;
    u8 locked;
} State;

extern Name D_006F74C0;
s32 **func_005254DC(s32);
void func_002B01E4(void *, s32);
s32 func_00362178(Name *);

void func_002B3DF0(State *self, s32 mode)
{
    if (!self->locked) {
        if (mode == 3)
            func_002B01E4(func_005254DC(0), 0);
        if (mode == 2) {
            self->mode = mode;
            /* matching device: separate the mode store from the active flag. */
            while (0) {}
            self->active = 1;
            self->index = 0;
            self->step = 0.001f;
            self->value = 0.3f;
        } else if (mode == 3) {
            self->mode = mode;
            self->active = 1;
            self->value = 0.032f;
            self->step = 0.001f;
        } else if (!self->active) {
            Name key = D_006F74C0;
            func_00362178(&key);
            self->mode = mode;
            self->count = 60;
            self->value = 0.0f;
            self->active = 1;
            /* matching device: keep the increment store in the shared return path. */
            __asm__ volatile("");
            self->step = 0.001f;
        }
    }
}

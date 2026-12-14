#include "common.h"

typedef struct {
    u8 pad[0x60];
    s32 mode;
    u8 skip[8];
    f32 time;
    u8 extra[8];
    u8 stop;
    u8 a[0x120 - 0x79];
    f32 speed;
    u8 b[0x430 - 0x124];
    f32 left, right;
} Actor;

void func_00104470(Actor *, s32);
void func_0046C7CC(Actor *self)
{
    int state = -1;
    if (!self->stop && !(self->time > 0.0f))
        state = self->mode;
    switch (state) {
    case -1: break;
    case 0:
        self->right = 0;
        self->left = 1.0f;
        func_00104470(self, 1);
        break;
    case 1:
        self->right += self->speed * 0.5f;
        self->left -= self->speed * 0.5f;
        if (self->right >= 1.0f) {
            self->right = 1.0f;
            self->left = 0;
            func_00104470(self, 1);
        }
        break;
    }
}

#include "common.h"

typedef struct {
    void *model;
    _Bool active;
    f32 step;
    f32 scale;
    f32 alpha;
    u8 falling;
    u8 wasFalling;
} Pulse;

void func_0038D9CC(void *model, s32 flags);
void func_0038EBB8(void *model, f32 a, f32 b);
void func_0038F998(void *model, int index, f32 a, f32 b);
void func_0038DBF8(void *model, f32 value, u8 mode);
void func_0038DE20(void *model, f32 a, f32 b, f32 c);
void func_0038E17C(void *model, int index, int value);

void func_0053A520(Pulse *self, f32 level) {
    if (self->active) {
        f32 zero = 0;

        func_0038D9CC(self->model, 8);
        func_0038EBB8(self->model, self->alpha * 0.8f, zero);
        func_0038F998(self->model, 0, self->scale, self->scale);
        if (self->scale > 1.1f) {
            func_0038DBF8(self->model, level * self->alpha, 0);
            func_0038DE20(self->model, 0.2f, 0.2f, 0.2f);
            func_0038E17C(self->model, 0, 1);
        } else {
            func_0038DBF8(self->model, level < zero ? zero : level, 0);
            func_0038DE20(self->model, 1.0f, 1.0f, 1.0f);
            func_0038E17C(self->model, 0, 0);
        }
    }
    if (self->scale > 1.0f) {
        self->scale = self->scale - self->step;
    } else if (self->scale < 1.0f) {
        self->scale = self->scale + self->step;
    }
    if (self->alpha > 0.0f) {
        self->falling = 0;
        self->alpha = self->alpha - self->step;
    } else if (self->alpha < 0.0f) {
        self->falling = 1;
        self->alpha = self->alpha + self->step;
    }
    {
        u8 falling = self->falling;
        self->step = self->step * 0.86f;
        if (self->wasFalling != falling) {
            self->step = self->step * 0.48f;
        }
        self->wasFalling = falling;
    }
}

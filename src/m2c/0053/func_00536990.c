#include "common.h"

typedef struct {
    void *model;
    f32 width;
    f32 level;
    u8 on;
    u8 wasOn;
    f32 target;
    f32 step;
    u8 falling;
    u8 wasFalling;
} Gauge;

void func_0038D9CC(void *model, s32 flags);
void func_0038F10C(void *model, f32 value);
void func_0038EBB8(void *model, f32 a, f32 b);

/* Gauge update: the level eases towards the target, the step shrinks each frame. Two copies of one inline. */
static inline __attribute__((always_inline)) void Update(Gauge *self, u8 on) {
    self->on = on;
    if (self->wasOn != on) {
        if (on) {
            self->target = 1.0f;
            self->step = 0.16f;
        } else {
            self->target = 0.0f;
            self->step = 0.2f;
        }
    }
    self->wasOn = self->on;
    func_0038D9CC(self->model, 8);
    func_0038F10C(self->model, self->width);
    func_0038EBB8(self->model, 0.0f, (1.0f - self->level) * 0.2f);
    if (self->target < self->level) {
        self->falling = 0;
        self->level = self->level - self->step;
    } else if (self->level < self->target) {
        self->falling = 1;
        self->level = self->level + self->step;
    }
    {
        u8 falling;
        s32 on2 = self->on;
        if (on2) {
            self->step = self->step * 0.92f;
        } else {
            self->step = self->step * 0.94f;
        }
        falling = self->falling;
        if (self->wasFalling != falling) {
            __asm__("" : "+r"(on2)); /* matching device: barrier (the flag is re-truncated, andi 0xff) */
            if ((u8)on2) {
                self->step = self->step * 0.92f;
            } else {
                self->step = self->step * 0.94f;
            }
        }
        self->wasFalling = falling;
    }
}

void func_00536990(Gauge *self, u8 on) {
    Update(self, on);
}

void func_00536AF0(Gauge *self, u8 on) {
    Update(self, on);
}

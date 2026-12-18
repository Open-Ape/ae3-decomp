#include "common.h"

typedef struct {
    u8 on;
    u8 wasOn;
    f32 target;
    f32 step;
    u8 falling;
    u8 wasFalling;
    u8 pad1A[2];
    s32 handles[2];
    s32 index;
} GaugeState;

typedef struct {
    void *model;
    f32 width;
    f32 level;
    GaugeState state;
} Gauge;

void func_0038D9CC(void *model, s32 flags);
void func_0038F10C(void *model, f32 value);
void func_0038EBB8(void *model, f32 a, f32 b);

/* matching device: inline the gauge update before checking the active handle. */
static inline __attribute__((always_inline)) void Update(Gauge *self, u8 on)
{
    self->state.on = on;
    if (self->state.wasOn != on) {
        if (on) {
            self->state.target = 1.0f;
            self->state.step = 0.16f;
        } else {
            self->state.target = 0.0f;
            self->state.step = 0.2f;
        }
    }
    self->state.wasOn = self->state.on;
    func_0038D9CC(self->model, 8);
    func_0038F10C(self->model, self->width);
    func_0038EBB8(self->model, 0.0f, (1.0f - self->level) * 0.5f);
    if (self->state.target < self->level) {
        self->state.falling = 0;
        self->level = self->level - self->state.step;
    } else if (self->level < self->state.target) {
        self->state.falling = 1;
        self->level = self->level + self->state.step;
    }
    {
        u8 falling;
        s32 on2 = self->state.on;
        if (on2) {
            self->state.step = self->state.step * 0.92f;
        } else {
            self->state.step = self->state.step * 0.94f;
        }
        falling = self->state.falling;
        if (self->state.wasFalling != falling) {
            __asm__("" : "+r"(on2)); /* matching device: preserve the second byte truncation. */
            if ((u8)on2) {
                self->state.step = self->state.step * 0.92f;
            } else {
                self->state.step = self->state.step * 0.94f;
            }
        }
        self->state.wasFalling = falling;
    }
}

extern void *D_006A5B08;
void *_Znwj(u32);
void func_0038ADB4(void *);
void func_0038B048(void *, s32);

void func_00536F1C(Gauge *self, u8 on)
{
    Update(self, on);
    /* matching device: base the indexed handle lookup at the flag block. */
    GaugeState *state = &self->state;
    /* matching device: reload on after the inlined update. */
    __asm__("" : "+m"(self->state.on));
    if (!self->state.on && (s32)(self->state.target * 100.0f) == (s32)(self->level * 100.0f) &&
        state->handles[self->state.index] != -1) {
        if (!D_006A5B08) {
            void *p = _Znwj(0x1000);
            func_0038ADB4(p);
            D_006A5B08 = p;
        }
        func_0038B048(D_006A5B08, state->handles[self->state.index]);
        state->handles[self->state.index] = -1;
    }
}

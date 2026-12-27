#include "common.h"
#include "m2c_macros.h"
#include "game/entity/CounterSwitchEntity.h"
void Animator_setFirstTime(s32, f32);
f32 Animator_getLength(s32, s32);
M2C_UNK shortShake_getOffset(void *, f32, f32);
f32 Timer_get(void *);
void Timer_advance(void *, f32);
M2C_UNK PathMotion_update();
char *PathMotion_getMatrix();
char *PathMotion_getStep();
extern f32 game_pictureTime;

/* matching device: clamp the time with one floating-point minimum. */
static inline f32 EE_fminn(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

void CounterSwitchEntity_update(CounterSwitchEntity *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 time;
    s32 temp_a1;
    s32 state;
    s32 count;
    s32 remaining;
    s32 context;
    void *first;
    void *second;
    void *timer;
    void *self;
    self = arg0;
    timer = self + 0x234;
    time = 1.0f;
    context = *((s32 *)(((s8 *)(arg0->model)) + 0xFC));
    Timer_advance(&arg0->hitTime, time);
    Timer_advance(timer, time);
    shortShake_getOffset(self + 0x240, Timer_get(timer), time);
    state = M2C_FIELD(self, s32 *, 0x7C);
    M2C_FIELD(self, s32 *, 0x90) = (s32)((M2C_FIELD(self, s32 *, 0x90)) + 1);
    switch (state) {
    case 0:
        temp_f0 = (M2C_FIELD(self, f32 *, 0x80)) + game_pictureTime;
        M2C_FIELD(self, f32 *, 0x80) = temp_f0;
        if (time < temp_f0) {
            M2C_FIELD(self, f32 *, 0x8C) = 0.0f;
            M2C_FIELD(self, s32 *, 0x7C) = 2;
        }
        break;

    case 2:
        if ((M2C_FIELD(self, u8 *, 0x79)) != 0) {
            remaining = (M2C_FIELD(self, s32 *, 0x60)) - 1;

            if (remaining > 0) {
                M2C_FIELD(self, s32 *, 0x7C) = 1;
                M2C_FIELD(self, s32 *, 0x60) = remaining;
                M2C_FIELD(self, f32 *, 0x84) = 0.0f;

            } else {
                M2C_FIELD(self, s32 *, 0x7C) = 3;
                M2C_FIELD(self, s32 *, 0x60) = remaining;
            }
        } else {
            temp_f0_2 = (M2C_FIELD(self, f32 *, 0x8C)) + game_pictureTime;
            M2C_FIELD(self, f32 *, 0x8C) = temp_f0_2;
            if ((M2C_FIELD(self, f32 *, 0x1D4)) <= temp_f0_2) {
                count = M2C_FIELD(self, s32 *, 0x60);
                if (count < (M2C_FIELD(self, s32 *, 0x64))) {
                    M2C_FIELD(self, f32 *, 0x8C) = 0.0f;
                    M2C_FIELD(self, s32 *, 0x60) = (s32)(count + 1);
                }
            }
        }
        break;

    case 1:
        temp_f0_3 = (M2C_FIELD(self, f32 *, 0x84)) + game_pictureTime;
        M2C_FIELD(self, f32 *, 0x84) = temp_f0_3;
        if ((M2C_FIELD(self, f32 *, 0x1D8)) <= temp_f0_3) {
            M2C_FIELD(self, f32 *, 0x8C) = 0.0f;
            M2C_FIELD(self, s32 *, 0x7C) = 2;
        }
        break;
    }

    Animator_setFirstTime(context, M2C_FIELD(self, f32 *, 0x74));
    time = M2C_FIELD(self, f32 *, 0x74);
    time += game_pictureTime;
    time = EE_fminn(time, Animator_getLength(context, 0));
    M2C_FIELD(self, f32 *, 0x74) = time;
    temp_a1 = M2C_FIELD(self, s32 *, 0x2B0);
    if (temp_a1 != 0) {
        PathMotion_update(sp, temp_a1, self + 0x300);
        first = PathMotion_getStep(M2C_FIELD(self, s32 *, 0x2B0));
        M2C_FIELD(self, s128 *, 0x2C0) = (s128)(M2C_FIELD(first, s128 *, 0));
        M2C_FIELD(self, s128 *, 0x2D0) = (s128)(M2C_FIELD(first, s128 *, 0x10));
        M2C_FIELD(self, s128 *, 0x2E0) = (s128)(M2C_FIELD(first, s128 *, 0x20));
        M2C_FIELD(self, s128 *, 0x2F0) = (s128)(M2C_FIELD(first, s128 *, 0x30));
        second = PathMotion_getMatrix(M2C_FIELD(self, s32 *, 0x2B0));
        M2C_FIELD(self, s128 *, 0x300) = (s128)(M2C_FIELD(second, s128 *, 0));
        M2C_FIELD(self, s128 *, 0x310) = (s128)(M2C_FIELD(second, s128 *, 0x10));
        M2C_FIELD(self, s128 *, 0x320) = (s128)(M2C_FIELD(second, s128 *, 0x20));
        M2C_FIELD(self, s128 *, 0x330) = (s128)(M2C_FIELD(second, s128 *, 0x30));
    }
}

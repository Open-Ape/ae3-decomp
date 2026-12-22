/* matching device: -fno-optimize-sibling-calls keeps the common switch epilogue. */
#include "common.h"
#include "m2c_macros.h"

/* matching device: enable VU0 intrinsics with -mvu0-use-vf1-vf31. */
typedef float v4sf __attribute__((vector_size(16)));

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);
void **func_00107118(s32, void *, void *, s32, s32, s32);
void func_0010A73C(char *, s32);
void func_0010A744(char *, s32);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
_Bool func_0010E7F0(void *, const char *);
void func_0010EFE0(void *, const char *);
void func_00448BD0(void *);
void func_0044989C(void *);
extern char D_006B8418[], D_006B8608[];

/* State, direction, speed and position are inferred from the updates below. */
/* The controller starts at zero in Japan. The later parts also
 * lose 0x20 bytes before the extra models. */
#ifdef VERSION_SCPS_15096
#define PART(offset) (self + ((offset) < 0x210 ? (offset) - 0x10 : (offset) - 0x30))
#else
#define PART(offset) (self + (offset))
#endif
#define BOSS_FIELD(type, offset) M2C_FIELD(PART(offset), type, 0)

void func_0044647C(void *self)
{
    f32 nextSpeed;
    f32 speed;
    v4sf reversed;
    s32 state;
    void *first;
    void *timer;
    void *controller;
    void *track;

    state = -1;
    if ((BOSS_FIELD(u8 *, 0x88) == 0) && !(BOSS_FIELD(f32 *, 0x7C) > 0.0f)) {
        state = BOSS_FIELD(s32 *, 0x70);
    }
    switch (state) {
    case -1:
    case 5:
    case 6:
        break;
    case 0:
        timer = PART(0x17C0);
        func_0010CD9C(PART(0x1740));
        track = PART(0x1CE0);
        func_0010CD9C(timer);
        func_0010CD64(timer, 0.7f);
        func_00104470(PART(0x10), 1);
        func_0010EFE0(BOSS_FIELD(void **, 0xF0), D_006B8608);
        func_0010EFE0(BOSS_FIELD(void **, 0x210), D_006B8608);
        func_0010EFE0(BOSS_FIELD(void **, 0x214), D_006B8608);
        BOSS_FIELD(f32 *, 0x217C) = BOSS_FIELD(f32 *, 0x2140);
        func_0010CD14(func_00107118(0, PART(0x12C0), PART(0x1340), 0, 0, 0));
        func_0010CD14(PART(0x1B40));
        func_0010A744(track, 0);
        func_0010A73C(track, 0);
        break;
    case 1:
        controller = PART(0x10);
        speed = BOSS_FIELD(f32 *, 0x2140) -
            (BOSS_FIELD(f32 *, 0x217C) * BOSS_FIELD(f32 *, 0x130) * 1.6666665f);
        BOSS_FIELD(f32 *, 0x2140) = speed;
        if (speed <= 0.0f) {
            BOSS_FIELD(f32 *, 0x2140) = 0.0f;
        }
        {
            /* matching device: keep the position in vf2 and the scaled direction in vf1. */
            v4sf direction = BOSS_FIELD(v4sf *, 0x110);
            v4sf position = BOSS_FIELD(v4sf *, 0x160);
            register v4sf delta asm("vf1") = __builtin_mips5900_vmulf(15, direction, BOSS_FIELD(f32 *, 0x2140), direction);
            delta = __builtin_mips5900_vmulf(15, delta, BOSS_FIELD(f32 *, 0x130), delta);
            BOSS_FIELD(v4sf *, 0x160) = __builtin_mips5900_vadd(15, position, delta, delta);
        }
        if (func_001044B8(controller, 1) >= 0.6f) {
            func_00104470(controller, 1);
            BOSS_FIELD(f32 *, 0x7C) = 0.1f;
        }
        break;
    case 2:
        func_00448BD0(self);
        func_00104470(PART(0x10), 1);
        break;
    case 3: {
        void *control = PART(0x10);
        nextSpeed = BOSS_FIELD(f32 *, 0x2140) -
            (2.0f * BOSS_FIELD(f32 *, 0x217C) * BOSS_FIELD(f32 *, 0x130));
        BOSS_FIELD(f32 *, 0x2140) = nextSpeed;
        {
            v4sf direction = BOSS_FIELD(v4sf *, 0x110);
            v4sf position = BOSS_FIELD(v4sf *, 0x160);
            v4sf delta = __builtin_mips5900_vmulf(15, direction, nextSpeed, direction);
            delta = __builtin_mips5900_vmulf(15, delta, BOSS_FIELD(f32 *, 0x130), delta);
            BOSS_FIELD(v4sf *, 0x160) = __builtin_mips5900_vadd(15, position, delta, position);
        }
        if (func_0010E7F0(BOSS_FIELD(void **, 0xF0), 0) != 0) {
            v4sf direction = BOSS_FIELD(v4sf *, 0x110);
            reversed = __builtin_mips5900_vmulf(15, direction, -1.0f, direction);
            BOSS_FIELD(f32 *, 0x2140) = BOSS_FIELD(f32 *, 0x217C);
            BOSS_FIELD(v4sf *, 0x110) = reversed;
            s32 enabled = 1;
            func_0044989C(self);
            first = BOSS_FIELD(void **, 0xF0);
            M2C_FIELD(first, _Bool *, 0x121) = 0;
            M2C_FIELD(BOSS_FIELD(void **, 0x210), _Bool *, 0x121) = 0;
            M2C_FIELD(BOSS_FIELD(void **, 0x214), _Bool *, 0x121) = 0;
            func_0010EFE0(first, D_006B8418);
            func_0010EFE0(BOSS_FIELD(void **, 0x210), D_006B8418);
            func_0010EFE0(BOSS_FIELD(void **, 0x214), D_006B8418);
            M2C_FIELD(BOSS_FIELD(void **, 0xF0), _Bool *, 0x121) = enabled;
            M2C_FIELD(BOSS_FIELD(void **, 0x210), _Bool *, 0x121) = enabled;
            M2C_FIELD(BOSS_FIELD(void **, 0x214), _Bool *, 0x121) = enabled;
            func_001043E8(control, BOSS_FIELD(s32 *, 0x2180), 1);
        }
        break;
    }
    case 4:
        {
            v4sf position = BOSS_FIELD(v4sf *, 0x160);
            v4sf direction = BOSS_FIELD(v4sf *, 0x110);
            v4sf delta = __builtin_mips5900_vmulf(15, direction, BOSS_FIELD(f32 *, 0x2140), direction);
            delta = __builtin_mips5900_vmulf(15, delta, BOSS_FIELD(f32 *, 0x130), direction);
            BOSS_FIELD(v4sf *, 0x160) = __builtin_mips5900_vadd(15, position, delta, direction);
        }
        break;
    }
}

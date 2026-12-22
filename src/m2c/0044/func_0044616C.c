#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104434(void *, s32);
void func_00104470(void *, s32);
void func_0010A73C(char *, s32);
void func_0010A744(char *, s32);
void func_0010CD14(void **);
void func_0010CD9C(void *);
_Bool func_0010E7F0(void *, const char *);
void func_00277118(void *, u32, f32);
s32 func_0036F508(void *, s32, s32);
void func_0044809C(void *);
s32 func_00449280(void *);
extern s32 D_00698E48;

static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    /* matching device: use the EE scalar minimum for the upper bound. */
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* A field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes later
   in the others, and does not keep the last two positions (0x190, 0x1A0). The two grid cells after them (0x1B0, 0x1B8)
   are words there and follow the angle (0x180) directly, at 0x174. */
#ifdef VERSION_SCPS_15096
#define PART(offset) (self + ((offset) - ((offset) < 0x1B0 ? 0x10 : (offset) < 0x1C0 ? 0x3C : 0x30)))
#else
#define PART(offset) (self + (offset))
#endif
#define BOSS_FIELD(type, offset) M2C_FIELD(PART(offset), type, 0)

/* Has the grid cell (0x1B8) changed since the last step (0x1B0)? The later versions compare its two words at once. */
#ifdef VERSION_SCPS_15096
#define CELL_CHANGED \
    (BOSS_FIELD(s32 *, 0x1B0) != BOSS_FIELD(s32 *, 0x1B8) || BOSS_FIELD(s32 *, 0x1B4) != BOSS_FIELD(s32 *, 0x1BC))
#else
#define CELL_CHANGED (BOSS_FIELD(s64 *, 0x1B0) != BOSS_FIELD(s64 *, 0x1B8))
#endif

/* State, control and timer roles are inferred from the branch and call sites. */
void func_0044616C(void *self)
{
    f32 remaining;
    f32 scale;
    /* matching device: use s0 for the nested object across calls. */
    register void *control asm("s0");
    s32 state;
    s32 active;

    BOSS_FIELD(s8 *, 0x214C) = 0;
    state = -1;
    BOSS_FIELD(s8 *, 0x214D) = 0;
    if (BOSS_FIELD(u8 *, 0x88) == 0) {
        if (!(BOSS_FIELD(f32 *, 0x7C) > 0.0f)) {
            state = BOSS_FIELD(s32 *, 0x70);
        }
    }
    switch (state) {
    case 0:
        func_0010CD9C(PART(0x1740));
        func_0010CD14(PART(0x17C0));
        BOSS_FIELD(f32 *, 0x2144) = BOSS_FIELD(f32 *, 0x1D60);
        func_00104470(PART(0x10), 1);
        BOSS_FIELD(f32 *, 0x1BCC) = 0.0f;
        BOSS_FIELD(f32 *, 0x1BDC) = 4.0f;
        BOSS_FIELD(f32 *, 0x1BE0) = 1.0f;
        BOSS_FIELD(f32 *, 0x1BC8) = 0.5f;
        BOSS_FIELD(f32 *, 0x1BD0) = (-BOSS_FIELD(f32 *, 0x1BC4) / BOSS_FIELD(f32 *, 0x1BC8));
        BOSS_FIELD(f32 *, 0x1BE4) = ((1.0f - BOSS_FIELD(f32 *, 0x1BD8)) / BOSS_FIELD(f32 *, 0x1BDC));
        break;
    case -1:
        break;
    case 1:
        active = 0;
        if (!(BOSS_FIELD(f32 *, 0x2080) < 0.0f)) {
            active = 1;
        }
        if (!(active & 0xFF)) {
            func_00104434(PART(0x10), 2);
        } else {
            if (func_00449280(self) != 0) {
                BOSS_FIELD(s32 *, 0x2180) = BOSS_FIELD(s32 *, 0x68);
                func_001043E8(PART(0x10), 5, 1);
            }
            if (func_0010E7F0(BOSS_FIELD(void **, 0xF0), 0) != 0) {
                control = PART(0x1CE0);
                func_0010A744(control, 1);
                func_0010A73C(control, 1);
            }
        }
        break;
    case 2:
        if (CELL_CHANGED) {
            s32 a = BOSS_FIELD(s32 *, 0x1B8);
            if (a == 2 || BOSS_FIELD(s32 *, 0x1BC) == 2) {
                _Bool left = a & 1;
                _Bool right = BOSS_FIELD(s32 *, 0x1BC) & 1;
                if (!left && !right) {
                    control = PART(0x10);
                    func_00104470(control, 1);
                    if (func_0036F508(&D_00698E48, 0, 3) == 0)
                        func_001043E8(control, 3, 1);
                }
            }
        }
        break;
    case 3:
        scale = BOSS_FIELD(f32 *, 0x2140);
        control = PART(0x10);
        scale *= 0.0062499996f;
        scale += 0.2f;
        scale = minimum(scale, 1.0f);
        func_00277118(BOSS_FIELD(void **, 0xF0), 0, scale);
        func_00277118(BOSS_FIELD(void **, 0x210), 0, scale);
        func_00277118(BOSS_FIELD(void **, 0x214), 0, scale);
        BOSS_FIELD(f32 *, 0x2144) = 0;
        remaining = BOSS_FIELD(f32 *, 0x2140) - (BOSS_FIELD(f32 *, 0x130) * 10.0f);
        BOSS_FIELD(f32 *, 0x2140) = remaining;
        if (remaining <= 10.0f) {
            func_00277118(BOSS_FIELD(void **, 0xF0), 0, 1.0f);
            func_00277118(BOSS_FIELD(void **, 0x210), 0, 1.0f);
            func_00277118(BOSS_FIELD(void **, 0x214), 0, 1.0f);
            func_00104434(control, 4);
        }
        BOSS_FIELD(f32 *, 0x2148) = 1.0f;
        break;
    case 4:
        BOSS_FIELD(f32 *, 0x2140) = 0.0f;
        func_001043E8(PART(0x10), 2, 1);
        break;
    }
    func_0044809C(self);
}

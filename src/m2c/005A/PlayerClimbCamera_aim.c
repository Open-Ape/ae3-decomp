#include "common.h"
#include "m2c_macros.h"

static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    /* matching device: EE max.s */
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Madd(f32 acc, f32 a, f32 b)
{
    return acc + a * b;
}

/* Adjusts the follow camera with vertical stick input and progressively changes the view over the top 40 percent of
 * the bar. */
void PlayerClimbCamera_aim(void *self, void *out)
{
    f32 scaled;
    f32 start;
    f32 factor;
    f32 value;
    void *state;

    state = M2C_FIELD(self, void **, 0xC);
    value = M2C_FIELD(state, f32 *, 0x44);
    factor = Max((f32) (*M2C_FIELD(state, f32 **, 0x38) - 0.59999996f), 0.0f) * 2.4999998f;
    scaled = value * 25.0f;
    M2C_FIELD(out, f32 *, 0x208) = 0.4f;
    M2C_FIELD(out, f32 *, 0x20C) = 0.4f;
    start = Madd((f32) ((value * 10.0f) + 10.0f), factor, -20.0f);
    M2C_FIELD(out, f32 *, 0x214) = 0.4f;
    M2C_FIELD(out, f32 *, 0x218) = 0.4f;
    M2C_FIELD(out, s32 *, 0x21C) = (s32) (M2C_FIELD(out, s32 *, 0x21C) & ~0x40);
    M2C_FIELD(out, f32 *, 0x204) = start;
    M2C_FIELD(out, f32 *, 0x210) = Madd((f32) (10.0f - scaled), factor, 40.0f);
}

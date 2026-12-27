/* matching device: disable sibling calls to keep the final call before the epilogue. */
#include "common.h"
#include "m2c_macros.h"

typedef long long Pair __attribute__((vector_size(16)));
/* The call through the slot at +0xC returns a packed direction. */
typedef struct State State;
struct State { s128 (**vt)(State *); };

f32 catching_angleOfZX(f32, f32);
State *PlayerCameraTarget_get(s32 *);
void CatchAction_setCameraDistance(void *, void *);

static inline f32 lane(s128 v)
{
    f32 result;
    /* matching device: read the low vector lane through a general register. */
    __asm__("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 integral(f32 value)
{
    f32 tmp;
    /* matching device: convert to an integer and back without leaving the FPU. */
    __asm__("cvt.w.s %0,%1" : "=f"(tmp) : "f"(value));
    __asm__("cvt.s.w %0,%1" : "=f"(tmp) : "f"(tmp));
    return tmp;
}

/* Offsets the camera from the direction supplied by the player's camera target and adjusts for nearby walls during a
 * successful catch. */
void CatchAction_aimAround(void *self, void *out)
{
    f32 result;

    M2C_FIELD(out, f32 *, 0x208) = 0.1f;
    M2C_FIELD(out, f32 *, 0x214) = 0.1f;
    M2C_FIELD(out, f32 *, 0x20C) = 0.4f;
    M2C_FIELD(out, f32 *, 0x218) = 0.4f;
    M2C_FIELD(out, f32 *, 0x210) = M2C_FIELD(out, f32 *, 0x204) + M2C_FIELD(self, f32 *, 0x64);
    M2C_FIELD(out, f32 *, 0x228) = M2C_FIELD(self, f32 *, 0x5C);
    s32 *input = M2C_FIELD(self, s32 **, 0x20);
    M2C_FIELD(out, f32 *, 0x22C) = 0.5f;

    State *owner = PlayerCameraTarget_get(input);
    s128 direction = owner->vt[3](owner);
    /* matching device: hold the low lane in t6 while the upper pair is extracted. */
    register f32 raw asm("t6");
    asm("sll %0,%1,0" : "=r"(raw) : "r"(direction));
    s128 upper = (s128)__builtin_mips5900_pcpyud((Pair)direction, (Pair)(s128)0);
    f32 z = lane(upper);
    f32 angle = catching_angleOfZX(z, raw) + M2C_FIELD(self, f32 *, 0x54);
    if (angle < 0.0f) {
        f32 t = angle - 3.1415927f;
        result = (t - integral(t / 6.2831855f) * 6.2831855f) + 3.1415927f;
    } else {
        f32 t = angle + 3.1415927f;
        result = (t - integral(t / 6.2831855f) * 6.2831855f) - 3.1415927f;
    }
    M2C_FIELD(out, f32 *, 0x190) = result;
    M2C_FIELD(out, f32 *, 0x198) = result;
    M2C_FIELD(out, f32 *, 0x194) = result;
    M2C_FIELD(out, s32 *, 0x184) = 0;
    M2C_FIELD(out, s32 *, 0x180) = 0;
    CatchAction_setCameraDistance(self, out);
}

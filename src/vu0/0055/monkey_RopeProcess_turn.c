#include "common.h"
#include "m2c_macros.h"

f32 Puppet_getAngle(void *);
void Puppet_setAngle(void *, f32);
s32 monkeyProcess_update(void **, s32);
f32 angleOfDirection(u128);
f32 fastCos(f32);
extern f32 game_pictureTime;
extern u8 playerStatus[];
typedef struct { s32 first, second; } State;
extern const State D_00705378;
extern const State D_00705380;

typedef float v4sf __attribute__((vector_size(16)));
static inline f32 EE_maddd(f32 acc, f32 a, f32 b) { return acc + a * b; }
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
/* matching device: truncate entirely in floating point registers. */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

/* Turns the monkey on the rope within one second towards the next point, or lets it fall if it was hit or its partner
 * was caught. */
s32 monkey_RopeProcess_turn(void *self, s32 arg)
{
    State copy, next;
    f32 target;
    f32 difference;
    f32 elapsed;
    f32 t;
    f32 limit;
    f32 negative;
    f32 positive;
    f32 to;
    f32 from;
    /* matching device: reuse the delta register for the duration. */
    register f32 delta asm("$f1");
    s32 result;
    void *actor;

    u8 *flags = playerStatus;
    actor = M2C_FIELD(M2C_FIELD(self, void **, 4), void **, 0x14);
    if ((M2C_FIELD(self, u8 *, 0x2C) != 0) || ((M2C_FIELD(self, u8 *, 0x18) != 0) && ((M2C_FIELD((M2C_FIELD(self, s32 *, 0x1C) + flags), u8 *, 0xCC) ^ 1) == 0))) {
        /* matching device: keep both state copies in the dispatch path. */
        copy = D_00705378;
        M2C_FIELD(self, State *, 8) = copy;
        next.first = copy.first;
        next.second = copy.second;
        return monkeyProcess_update((void **)self, arg);
    }
    if (M2C_FIELD(self, f32 *, 0x64) == 0.0f) {
        f32 *start = self + 0x30;
        *start = Puppet_getAngle(actor);
        f32 *end = self + 0x34;
        target = angleOfDirection(EE_qmfc2_ni(EE_vsub_xyzw((s128) M2C_FIELD(M2C_FIELD(self, void **, 0x28), s128 *, 0x20), (s128) M2C_FIELD(actor, s128 *, 0x40))));
        *end = target;
        difference = target - *start;
        if (difference < 0.0f) {
            negative = difference - 3.1415927f;
            delta = (negative - (Trunc(negative / 6.2831855f) * 6.2831855f)) + 3.1415927f;
        } else {
            positive = difference + 3.1415927f;
            delta = (positive - (Trunc(positive / 6.2831855f) * 6.2831855f)) - 3.1415927f;
        }
        f32 angle = *start + delta;
        /* matching device: reuse f1 after consuming the delta in the sum. */
        register f32 duration asm("$f1") = 1.0f;
        *end = angle;
        M2C_FIELD(self, f32 *, 0x60) = duration;
    }
    limit = M2C_FIELD(self, f32 *, 0x60);
    elapsed = M2C_FIELD(self, f32 *, 0x64) + game_pictureTime;
    M2C_FIELD(self, f32 *, 0x64) = elapsed;
    if (elapsed < limit) {
        from = M2C_FIELD(self, f32 *, 0x30);
        to = M2C_FIELD(self, f32 *, 0x34);
        t = (1.0f - fastCos((elapsed / limit) * 3.1415927f)) * 0.5f;
        Puppet_setAngle(actor, EE_maddd((f32) (from * (1.0f - t)), to, t));
        result = 0;
    } else {
        Puppet_setAngle(actor, M2C_FIELD(self, f32 *, 0x34));
        M2C_FIELD(self, f32 *, 0x64) = 0.0f;
        /* matching device: copy each component separately in the completion path. */
        copy = D_00705380;
        M2C_FIELD(self, State *, 8).first = copy.first;
        next.first = copy.first;
        M2C_FIELD(self, State *, 8).second = copy.second;
        next.second = copy.second;
        result = monkeyProcess_update((void **)self, arg);
    }
    return result;
}

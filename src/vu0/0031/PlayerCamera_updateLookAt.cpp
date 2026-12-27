#include "common.h"

/* matching device: enable VU0 registers for vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* The track layouts are inferred from the interpolation and update calls. */
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    Vec value, start, end;
};

struct ScalarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

static inline Vec WithY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

struct Position {
    VectorTrack path;
    ScalarTrack height;
};

struct Parameter {
    f32 time, duration;
    s32 curve;
    f32 pad, value, start, end;
};

struct Target {
    Vec (**methods)(Target *);
};

/* Inferred from the paired point and height updates and the two trace calls. */
struct Camera {
    u8 pad0[0x30];
    Vec eye, aim;
    u8 pad50[0x10];
    Vec eyeOffset, aimOffset;
    u8 pad80[0xC];
    Target *target;
    u8 pad90[0x10];
    Position origin, offset, focus;
    u8 pad1C0[0x23C - 0x1C0];
    Parameter angle;
    u8 pad258[0x274 - 0x258];
    ScalarTrack range;
    u8 pad28C[0x2AC - 0x28C];
    f32 delay;
    u8 pad2B0[12];
    u32 flags;
    f32 rangeEnd, rangeTime;
    u8 pad2C8[12];
    f32 limit;
    u8 pad2D8[0x2F0 - 0x2D8];
    f32 scale, threshold, ahead, depth;
    f32 angleEnd, distance, duration;
    u8 pad30C[0x3F0 - 0x30C];
    f32 turn, input;
    u8 pad3F8[8];
    f32 elapsed, height;
    u8 pad408[0x18];
    u8 locked;
    u8 pad421[15];
    Parameter first, second;
    u8 pad468[0x30];
    ScalarTrack side, forward;
    u8 blocked;
    u8 pad4C9[3];
    f32 lower, upper;
    s32 field4D4;
    u8 field4D8, hold;
    u8 pad4DA[2];
    u32 state;
    s32 field4E0;
    f32 field4E4;
    s32 count;
    s32 field4EC;
    f32 test, lift;
};

static inline f32 Low(Vec v)
{
    f32 value;
    /* matching device: extract the low word after lane selection. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline f32 GetY(Vec v)
{
    return Low((Vec)__builtin_mips5900_prot3w((Words)v));
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the lane pairs for ppacw. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Scale(Vec v, f32 t)
{
    return __builtin_mips5900_vmulf(15, v, t, v);
}

static inline Vec Squared(Vec v)
{
    /* matching device: reuse vf3 for the dot product and normalized direction. */
    register Vec d asm("vf3") = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec Normalize(Vec v)
{
    /* matching device: vf0 supplies the constant W lane for the reciprocal root. */
    register Vec unit asm("vf0");
    Vec d = Squared(v);
    return Scale(v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)));
}

static inline Vec Read(Target *target, s32 slot)
{
    return target->methods[slot](target);
}

extern "C" {
f32 easeLinear(f32);
void VectorTween_start(VectorTrack *, Vec, s32, f32);
Vec VectorTween_update(VectorTrack *);
f32 Tween_update(f32 *);
}

static inline f32 Min(f32 a, f32 b)
{
    f32 result;
    /* matching device: keep the min.s clamp for constant durations. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

struct Mode {
    s32 (**methods)(Mode *);
};

struct Registry {
    Mode *(**methods)(Registry *, Vec);
};

extern "C" {
extern Registry *currentPlayer;
extern Vec D_00709420; /* "player" */
f32 Tween_getPart(void *, f32);
}

static inline bool Active(Parameter &track)
{
    f32 t = Tween_getPart(&track, track.time);
    return t > 0.0f && t < 1.0f;
}

/* Offsets the look-at point along and across the view according to target movement and turn state, smoothing its
 * height independently. */
extern "C" void PlayerCamera_updateLookAt(Camera *self)
{
    Vec base = Read(self->target, 2);
    Mode *mode = currentPlayer->methods[2](currentPlayer, D_00709420);
    s32 slow = mode->methods[0](mode) == 0x22;

    if (!Active(self->first) && !self->hold) {
        if (Active(self->second)) {
            f32 zero = 0.0f;
            self->side.time = zero;
            self->side.start = self->side.value;
            self->side.end = zero;
            self->side.duration = 0.35f;
            self->side.time = Min(zero, 0.35f);
            self->side.curve = (s32)easeLinear;
            self->forward.start = self->forward.value;
            self->forward.end = zero;
            self->forward.duration = 0.35f;
            self->forward.time = Min(zero, 0.35f);
            self->forward.curve = (s32)easeLinear;
        } else {
            s32 move = self->height <= 0.0f || self->height >= self->limit;
            if (move) {
                f32 elapsed = self->elapsed;
                f32 scale = self->scale;
                f32 input;
                /* matching device: clamp the two bounds in the order used by the side update. */
                asm("max.s %0,%1,%2" : "=f"(input) : "f"(self->input), "f"(-1.0f));
                input = Min(input, 1.0f);
                f32 amount = 0.0f;
                if (elapsed > 0.4f)
                    amount = scale * input;
                f32 turn;
                /* matching device: schedule the magnitude after the two constant loads. */
                asm("abs.s %0,%1" : "=f"(turn) : "f"(self->turn));
                f32 time = 1.5f - turn * 0.5f;
                f32 zero = 0.0f;
                self->side.time = zero;
                self->side.start = self->side.value;
                self->side.end = amount;
                self->side.duration = time;
                self->side.time = Min(zero, time);
                self->side.curve = (s32)easeLinear;
            } else {
                self->side.start = self->side.end = self->side.value;
                /* matching device: use integer zero stores when holding the track. */
                __builtin_memset(&self->side.duration, 0, sizeof(f32));
                __builtin_memset(&self->side.time, 0, sizeof(f32));
            }
            if (move) {
                if (self->blocked || Active(self->second)) {
                    f32 zero = 0.0f;
                    self->forward.time = zero;
                    self->forward.end = 4.5f;
                    self->forward.start = self->forward.value;
                    self->forward.time = Min(zero, 0.2f);
                    self->forward.curve = (s32)easeLinear;
                    self->forward.duration = 0.2f;
                } else {
                    f32 end;
                    if (self->height <= 0.0f)
                        end = self->turn >= 0.0f ? -5.0f : -15.0f;
                    else
                        end = 4.5f;
                    f32 zero = 0.0f;
                    self->forward.time = zero;
                    self->forward.end = end;
                    self->forward.start = self->forward.value;
                    self->forward.time = Min(zero, 1.5f);
                    self->forward.curve = (s32)easeLinear;
                    self->forward.duration = 1.5f;
                }
            } else {
                self->forward.start = self->forward.end = self->forward.value;
                /* matching device: use integer zero stores when holding the track. */
                __builtin_memset(&self->forward.duration, 0, sizeof(f32));
                __builtin_memset(&self->forward.time, 0, sizeof(f32));
            }
        }
    }

    f32 zero = 0.0f;
    f32 duration;
    /* matching device: keep the subtraction separate from the clamped duration. */
    asm("max.s %0,%1,%2" : "=f"(duration) : "f"(self->delay - self->lower - self->upper), "f"(zero));
    if (slow)
        duration *= 3.0f;

    Vec target = Read(self->target, 2);
    Vec eye = WithY(self->origin.path.value, self->origin.height.value);
    /* matching device: retain the horizontal direction in vf3 through the forward multiply. */
    register Vec dir asm("vf3") = Normalize(WithY(Sub(target, eye), zero));
    Vec lanes;
    /* matching device: copy the same four lanes to the integer unit for the perpendicular. */
    asm("" : "=r"(lanes) : "0"(dir));
    /* matching device: load the forward and side weights into t5 and t6 for their VU transfers. */
    register f32 forwardAmount asm("t5") = self->forward.value;
    register f32 sideAmount asm("t6") = self->side.value;

    /* matching device: finish the direction copy before transferring the forward weight. */
    asm("" : "+r"(lanes), "+j"(forwardAmount));
    Vec high;
    /* matching device: extract Z from the high half before negation. */
    asm("pcpyud %0,%1,$0" : "=r"(high) : "r"(lanes));
    f32 z = Low(high);
    f32 x = -z;
    /* matching device: keep the forward product in vf1 until the sum. */
    register Vec forward asm("vf1") = Scale(dir, forwardAmount);
    asm("" : "+j"(forward));
    Vec side = Pack(x, zero, Low((Vec)lanes), zero);
    /* matching device: keep the perpendicular product in vf2 for the first addition. */
    register Vec sideways asm("vf2") = Scale(side, sideAmount);
    asm("" : "+j"(sideways));
    /* matching device: transfer the sum twice from vf1 for the point and the height. */
    register Vec sum asm("vf1") = Add(base, Add(forward, sideways));
    asm("" : "+j"(sum));
    Vec next = sum;

    VectorTrack *path = &self->focus.path;
    ScalarTrack *height = &self->focus.height;
    s32 curve = (s32)easeLinear;
    VectorTween_start(path, next, curve, zero);
    self->focus.height.time = zero;
    self->focus.height.start = self->focus.height.value;
    self->focus.height.end = GetY(next);
    self->focus.height.duration = duration;
    self->focus.height.time = Min(zero, duration);
    self->focus.height.curve = curve;
    VectorTween_update(path);
    Tween_update(&height->time);
    self->aim = WithY(self->focus.path.value, self->focus.height.value);
}

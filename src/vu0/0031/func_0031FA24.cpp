#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: enable VU0 registers for vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

/* The track layouts are inferred from the interpolation and update calls. */
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    s128 value, start, end;
};

struct ScalarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

static inline s128 WithY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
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
    s128 (**methods)(Target *);
};

/* Inferred from the paired point and height updates and the two trace calls. */
struct Camera {
    u8 pad0[0x30];
    s128 eye, aim;
    u8 pad50[0x10];
    s128 eyeOffset, aimOffset;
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

static inline f32 GetX(s128 v)
{
    f32 value;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline f32 GetY(s128 v) { return GetX(m2c_ee_prot3w(v)); }

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 Raw(Vec v) { return (s128)v; }
static inline s128 Add(s128 a, s128 b) { return Raw(__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a)); }
static inline s128 Sub(s128 a, s128 b) { return Raw(__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a)); }
static inline s128 Scale(s128 v, f32 t) { return Raw(__builtin_mips5900_vmulf(15, (Vec)v, t, (Vec)v)); }

static inline Vec Squared(s128 v)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* matching device: vf0 supplies the constant W lane for the reciprocal root. */
register Vec unit asm("vf0");

static inline Vec Normalize(s128 v)
{
    /* The squared length and the unit vector are one variable, so the result takes the length register. */
    Vec d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, (Vec)v, scale, d);
    return d;
}

static inline s128 Read(Target *target, s32 slot)
{
    return target->methods[slot](target);
}

extern "C" {
f32 func_0057F63C(f32);
s128 func_00331AA8(VectorTrack *);
f32 func_00331948(f32 *);
}

struct Hit {
    s128 point;
    u8 pad[0x1C];
    u8 hit;
};

extern "C" void func_0029023C(Hit *, s128, s128, s32, s32, s32);

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

typedef f32 (*Callback)(f32);

extern "C" {
extern f32 D_0074193C;
extern f32 D_00635488;
f32 func_0057F64C(f32);
f32 func_003317FC(f32);
f32 func_0044C3A8(s128);
/* matching device: only the low byte of the s32 result is used here. */
u8 func_00320260(Camera *, s128, s128 *);
u8 func_0031D33C(void *, s128 *, s128 *, s128, s128);
void func_0031EE30(Camera *);
s128 func_0031F900(void *);
void func_0031F880(Camera *, Parameter *, s128, Callback, f32);
void func_0031CFA0(Camera *, bool);
s32 func_0020A128();
void func_00247A9C(DbgDraw *, s128, s128, s128, s128) throw();
}

static inline s128 WithW(s128 v, f32 w)
{
    s128 high;
    /* matching device: insert W with a packed word and a rotation. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_prot3w(high), v);
}

static inline f32 Min(f32 a, f32 b)
{
    f32 result;
    /* matching device: keep the timer clamp for constant durations. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

static inline f32 Length(s128 v)
{
    return __builtin_sqrtf(GetX(Raw(Squared(v))));
}

static inline s128 TraceColor()
{
    return Pack(0.1f, 0.5f, 0.3f, 0.7f);
}

extern "C" void func_0031FA24(Camera *self)
{
    Hit ground, wall;
    s128 delta;
    s128 point, normal;
    s128 eye = WithW(WithY(self->origin.path.value, self->origin.height.value), 1.0f);
    s128 offset = WithY(self->offset.path.value, self->offset.height.value);
    s128 start = WithW(Add(eye, offset), 1.0f);
    ScalarTrack *height = &self->origin.height;

    s128 step = func_00331AA8(&self->origin.path);
    f32 rise = func_00331948(&height->time);
    f32 zero = 0.0f;
    s128 *motion = &delta;
    delta = WithW(WithY(step, rise), zero);

    u8 blocked = func_00320260(self, start, motion);
    s128 updated = Add(eye, delta);
    self->blocked = blocked;
    self->origin.path.time = self->origin.path.duration = zero;
    s128 flat = WithY(updated, zero);
    self->origin.path.start = self->origin.path.end = self->origin.path.value = flat;
    f32 y = func_0044C3A8(updated);
    self->origin.height.start = self->origin.height.end = self->origin.height.value = y;
    self->origin.height.time = self->origin.height.duration = zero;

    if (!blocked && (self->flags & 0x100)) {
        self->range.time = zero;
        self->range.end = self->rangeEnd;
        self->range.start = self->range.value;
        self->range.time = Min(zero, self->rangeTime);
        self->range.curve = (s32)func_0057F64C;
        self->range.duration = self->rangeTime;
    }

    if (self->test < 15.0f) {
        self->count = 0;
        self->second.start = self->second.end = self->second.value = 0.0f;
        self->second.time = self->second.duration = 0.0f;
    } else {
        s32 falling = GetY(Read(self->target, 4)) < -1.5f;
        s32 active = 0;
        if ((self->flags & 0x10) && (self->elapsed > 0.0f || falling)) {
            s128 pos = Read(self->target, 2);
            s128 from = Add(pos, WithW(self->aimOffset, 0.0f));
            s128 origin = WithY(self->origin.path.value, self->origin.height.value);
            s128 to = Add(origin, WithW(self->eyeOffset, 0.0f));
            s128 velocity = WithY(Read(self->target, 4), 0.0f);
            s128 focus = WithY(self->focus.path.value, self->focus.height.value);
            s128 flat = WithY(Sub(focus, Read(self->target, 2)), 0.0f);
            s128 dir = Raw(Normalize(flat));
            s128 shift = Add(Scale(velocity, 20.0f), Scale(Scale(dir, Length(velocity)), 5.0f));
            /* matching device: naming both outputs first loads their addresses before the first argument. */
            s128 *pointOut = &point, *normalOut = &normal;
            if (!func_0031D33C(self, pointOut, normalOut, Add(from, shift), to)) {
                self->field4D4 = 0;
            } else {
                if (falling) {
                    self->range.time = 0.0f;
                    self->range.start = self->range.value;
                    self->range.end = 10.0f;
                    self->range.duration = 0.3f;
                    self->range.time = Min(0.0f, 0.3f);
                    self->range.curve = (s32)func_0057F64C;
                    self->angle.start = self->angle.value;
                    self->angle.end = 1.3089967f;
                    self->angle.duration = 0.3f;
                    self->angle.time = Min(0.0f, 0.3f);
                    self->angle.curve = (s32)func_0057F64C;
                    self->field4E4 = 1.0f;
                    func_0031EE30(self);
                    self->forward.time = self->forward.duration = 0.0f;
                    self->forward.start = self->forward.end = self->forward.value = 4.5f;
                }
                if (self->turn >= D_0074193C && D_00635488 * 3.0f < self->elapsed) {
                    f32 duration;
                    /* matching device: clamp the scaled distance before the callback. */
                    asm("max.s %0,%1,%2" : "=f"(duration) : "f"(Length(shift) * 0.02f), "f"(0.2f));
                    duration = Min(duration, 1.0f);
                    func_0031F880(self, &self->second, func_0031F900(self), func_0057F63C, duration);
                    self->count = 8;
                    active = 1;
                }
            }
        }
        if (!active && --self->count <= 0) {
            self->second.start = self->second.end = self->second.value;
            /* matching device: use integer zero stores for a stopped parameter. */
            __builtin_memset(&self->second.duration, 0, sizeof(f32));
            __builtin_memset(&self->second.time, 0, sizeof(f32));
        }
    }

    u32 skip = self->state & 1;
    if (!skip && (self->flags & 0x40)) {
        s128 pos = Read(self->target, 2);
        s128 dir = Read(self->target, 3);
        if (self->threshold > 0.0f && self->height >= self->threshold &&
            !self->locked && GetY(Read(self->target, 4)) == 0.0f) {
            f32 lift = 10.0f;
            s128 down = Pack(0.0f, -self->depth - lift, 0.0f, 0.0f);
            s128 top = Add(Add(pos, Scale(dir, self->ahead)), Pack(0.0f, lift, 0.0f, 0.0f));
            s128 bottom = Add(top, down);
            if (func_0020A128()) {
                s128 color = TraceColor();
                DbgDraw &draw = GetD_0072C6E0();
                func_00247A9C(&draw, top, color, bottom, color);
            }

            func_0029023C(&ground, top, bottom, 0, 4, 0);
            if (!ground.hit) {
                s128 near = WithY(pos, GetY(top));
                s128 far = Add(near, Scale(dir, 10.0f));
                func_0029023C(&wall, near, far, 0, 4, 0);
                if (func_0020A128()) {
                    DbgDraw &draw = GetD_0072C6E0();
                    s128 color = TraceColor();
                    func_00247A9C(&draw, near, color, far, color);
                }
                if (!wall.hit) {
                    f32 angle = self->angleEnd * 0.017453291f;
                    f32 zero = 0.0f;
                    f32 duration = self->duration;
                    f32 distance = self->distance;
                    self->range.time = zero;
                    self->range.start = self->range.value;
                    self->range.end = distance;
                    self->range.duration = duration;
                    self->range.time = Min(zero, duration);
                    self->range.curve = (s32)func_003317FC;
                    self->angle.start = self->angle.value;
                    self->angle.end = angle;
                    self->angle.duration = duration;
                    self->angle.time = Min(zero, duration);
                    self->angle.curve = (s32)func_003317FC;
                    func_0031CFA0(self, true);
                }
            }
        }
    }

    s128 origin = WithY(self->origin.path.value, self->origin.height.value);
    self->eye = Add(origin, Pack(0.0f, self->lift, 0.0f, 0.0f));
}

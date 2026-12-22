/* Limits the camera's step: pulls it in front of walls, slides it along contacts and keeps it away from its target. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

static inline s128 WithY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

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

static inline s128 WithW(s128 v, f32 w)
{
    s128 high;
    /* matching device: insert W with a packed word and a rotation. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_prot3w(high), v);
}

static inline f32 Length(s128 v) { return __builtin_sqrtf(GetX(Raw(Squared(v)))); }

static inline f32 LengthOf(const Vec &v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX(Raw(d)));
}

/* Layout inferred from the query results, contact stride and vector updates. */
struct Hit {
    s128 point, normal;
    s32 fields[2], index;
    u8 hit;
};

struct Contact {
    u8 pad[0x30];
    s128 normal;
    u8 pad40[0x10];
};

struct Contacts {
    Contact *items;
    s32 count;
};

struct Name {
    s128 a, b;
};

struct Track {
    f32 time;
    u8 pad[0x18];
};

/* Camera fields inferred from the traces and neighboring track updates. */
struct Camera {
    u8 pad[0x40];
    s128 target;
    u8 pad50[0x1D0 - 0x50];
    s128 offset;
    u8 pad1E0[0x20C - 0x1E0];
    f32 height;
    u8 pad210[0x2BC - 0x210];
    u32 flags;
    u8 pad2C0[0x3B0 - 0x2C0];
    s128 origin;
    u8 pad3C0[0x30];
    f32 turn;
    u8 pad3F4[12];
    f32 elapsed;
    u8 pad404[0x1C];
    bool locked, water;
    u8 pad422[14];
    Track first, second;
    u8 pad468[0x4E0 - 0x468];
    f32 distance, factor;
    s32 state;
    bool corrected;
    u8 pad4ED[3];
    f32 horizontal;
    u8 pad4F4[12];
    s128 normal;
};

typedef f32 (*Callback)(f32);
extern "C" {
extern const Name D_00709500;
extern const f32 D_0070965C, D_00709660;
extern f32 D_00635488;
u8 func_0031D33C(void *, s128 *, s128 *, s128, s128);
f32 func_004748AC(s128, s128);
s128 func_0031F900(void *);
void func_0031F880(void *, void *, s128, Callback, f32);
f32 func_0057F63C(f32);
f32 func_003318A0(void *, f32);
void func_002903B8(Hit *, s128, s128, s32, s32, s32, f32);
void func_0029045C(Contacts *, s128, s32, s32, s32, f32);
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
void *func_002907FC(s32);
void *func_0020BA94();
void func_00168838(f32, f32);
}

static inline s32 Equal(s128 a, s128 b)
{
    s128 same = m2c_ee_pceqw(a, b);
    s32 flag;
    /* matching device: reduce all four word comparisons to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(same));
    return flag;
}

static inline bool operator==(const Name &a, const Name &b) { return Equal(a.a, b.a) && Equal(a.b, b.b); }

static inline s128 Neg(s128 v) { return Raw(__builtin_mips5900_vsub(15, __builtin_mips5900_vsub(15, unit, unit, unit), (Vec)v, unit)); }
static inline f32 Dot(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return GetX(Raw(__builtin_mips5900_vaddbc(15, d, d, 4, d)));
}

static inline f32 Min(f32 a, f32 b) { return a <? b; }
static inline bool IsLonger(const Vec &v, f32 limit) { return LengthOf(v) > limit; }

static inline bool IsActive(Track &track)
{
    f32 t = func_003318A0(&track, track.time);
    return t > 0.0f && t < 1.0f;
}

extern "C" s32 func_00320260(Camera *self, s128 start, s128 *delta)
{
    if ((self->flags & 1) == 0)
        return 0;

    s32 adjusted = 0;
    Hit check;
    Name water;
    Contacts contacts;
    Hit probe;
    s128 center = Add(WithW(self->target, 1.0f), WithY(self->offset, self->height));
    s128 desired = Add(start, *delta);
    s128 ray = Sub(start, center);
    f32 desiredLen = Length(Sub(desired, center));
    s128 dir = Raw(Normalize(ray));
    s128 point = start;
    s32 hit = func_0031D33C(self, &point, &self->normal, center, Add(desired, Scale(dir, 35.0f)));
    s128 close = Sub(point, Scale(dir, 1.5f));
    s128 diff = Sub(close, center);
    f32 dist = __builtin_sqrtf(func_004748AC(diff, diff));
    if (hit && dist < desiredLen) {
        *delta = Sub(close, start);
        if (self->turn < 0.0f && self->elapsed > D_00635488 * 10.0f) {
            func_0031F880(self, &self->second, func_0031F900(self), func_0057F63C, 1.0f);
            self->factor = 1.0f;
            self->state = 3;
        }
        adjusted = 1;
    }

    if (hit && dist < self->distance && !IsActive(self->first) && !IsActive(self->second) && !self->locked) {
        self->factor *= 0.925f;
        /* matching device: keep the decay store separate from the recovery store and the return flag in use. */
        asm("" :: "m"(self->factor), "r"(adjusted));
    } else
        self->factor = (self->factor + 0.05f) <? 1.0f;
    if (self->water || self->corrected)
        self->factor = 1.0f;
    s32 blocked = 0;
    s32 passes;
    /* matching device: copy the initial zero from the block flag and leave s1 to the loop's 1.0f. */
    asm("" : "=r"(passes) : "0"(blocked), "r"(blocked) : "s1");
    self->distance = dist;
    self->water = false;
    *delta = Scale(*delta, self->factor);

    do {
        func_002903B8(&check, start, Add(start, Scale(Raw(Normalize(*delta)), 1.0f)), 0, 4, 0, 1.0f);
        if (check.hit) {
            Name *surface = (Name *)func_002907FC(check.index);
            water = D_00709500;
            if (*surface == water)
                self->water = true;
            func_0029045C(&contacts, Add(check.point, Scale(check.normal, 0.01f)), 0, 4, 0, 1.0f);
            for (s32 i = 0; i < contacts.count; i++) {
                s128 n = contacts.items[i].normal;
                f32 depth = Dot(Neg(*delta), n);
                s128 push = Scale(n, depth);
                if (depth >= 0.0f) {
                    *delta = Add(*delta, push);
                    blocked = 1;
                }
            }
            delete[] contacts.items;
        }
    } while (--passes >= 0);

    if (blocked && !self->water) {
        func_0029023C(&probe, center, start, 0, 4, 0);
        if (probe.hit) {
            s128 corrected = Sub(probe.point, Scale(dir, 1.5f));
            s128 step = Sub(corrected, start);
            if (Length(Sub(center, corrected)) >= 15.0f) {
                *delta = step;
                self->corrected = true;
                if (Length(step) >= 5.0f && self == func_0020BA94())
                    func_00168838(0.1f, 0.8f);
            }
        }
        adjusted = 1;
    }

    s32 flatGround = GetY(self->normal) >= 0.9396929741f;
    if (!self->corrected) {
        s32 wall = adjusted ? !flatGround : 0;
        f32 limit = 5.0f;
        if (IsActive(self->first) || self->locked)
            limit = wall ? D_00709660 : D_0070965C;
        else if (!adjusted && IsActive(self->second))
            limit = 3.0f;
        else if (wall)
            limit = 1.0f;
        s128 step = *delta;
        if (IsLonger(*(Vec *)&step, limit))
            *delta = Scale(Raw(Normalize(step)), limit);
    }

    self->corrected = false;
    s128 origin = self->origin;
    f32 minDist = self->water ? 10.0f : 4.5f;
    s128 old = *delta;
    s128 flat = WithY(Sub(Add(start, old), origin), 0.0f);
    self->horizontal = LengthOf(*(Vec *)&flat);
    if (self->horizontal < minDist) {
        f32 y = GetY(old);
        *delta = WithY(Sub(Add(origin, Scale(Raw(Normalize(flat)), minDist)), start), y);
    }
    return adjusted;
}

#include "common.h"
#include "m2c_ee_packed.h"

/* -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Motion {
    f32 x, y;
    u8 pad[8];
    s128 position, previous, next;
    f32 time, duration;
    void (*callback)();
    f32 height, oldHeight, nextHeight;
};
struct Pitch {
    f32 time, duration;
    void (*callback)();
    u8 pad[4];
    f32 current, previous, target;
};
struct Target { u8 pad[0x20]; Vec position; };
struct Group {
    u8 pad[4];
    Target **items;
    s32 count;
    u8 padC[0x10];
    s32 index;
};
struct Body {
    u8 pad[0x10];
    Motion main, lift;
    u8 padD0[0x10];
    Vec forward;
    u8 padF0[0x70];
    Pitch pitch;
    u8 pad17C[0x84];
    Motion offset;
    s128 impulse;
    u8 pad270[0x160];
    u8 sound[0x3C];
    Group *group;
};
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[12];
    Vec origin;
    u8 pad40[0x10];
    s32 phase;
    u8 pad54[0x144];
    s32 count;
    bool active;
    u8 pad19D[3];
    s32 timer;
    f32 elapsed;
    u8 pad1A8[4];
    s32 remaining;
    u8 pad1B0[0x10];
    Vec direction;
};
struct Matrix { s128 row[4]; };
struct Descriptor { Name name; f32 a, b, c; };
struct Control { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Control *control; };

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 atLeast(f32 a, f32 b)
{
    f32 r;
    /* matching device: the plain maximum, as one instruction. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 atMost(f32 a, f32 b)
{
    f32 r;
    /* matching device: the plain minimum, as one instruction. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec sumXYZ(Vec p)
{
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    return __builtin_mips5900_vaddbc(15, p, p, 4, p);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0 supplies the constant numerator. */
    register Vec unit asm("vf0");
    Vec sq = sumXYZ(__builtin_mips5900_vmul(15, v, v, v));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, sq);
}

static inline Vec reverseAfter(Vec dir, const s128 &before)
{
    /* matching device: use vf0 for a zero vector in all four lanes. */
    register Vec unit asm("vf0");
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    Vec r = __builtin_mips5900_vsub(15, zero, dir, zero);
    /* matching device: empty; the unused memory operand keeps the first row store ahead of the zero vector. */
    asm("" : "+j"(r) : "m"(before));
    return r;
}

static inline Vec reverse(Vec dir)
{
    /* matching device: use vf0 for a zero vector in all four lanes. */
    register Vec unit asm("vf0");
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return __builtin_mips5900_vsub(15, zero, dir, zero);
}

#ifdef VERSION_SCPS_15096
/* The Japanese version draws most of its random numbers inline. */
static inline f32 randomBetween(f32 low, f32 high)
{
    /* matching device: vf0 supplies the one to subtract. */
    register Vec unit asm("vf0");
    Vec v;
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    return getX((s128)v) * (high - low) + low;
}
#endif

}

extern "C" {
extern u32 D_00698E48;
extern f32 D_00635484, D_00635488;
extern const char D_0070AEA8[], D_0070AEB8[], D_0070AED0[], D_0070AEE8[], D_0070A580[];
void *func_00165494(void *, s128 *, s128, s128, s128);
void *func_001652F0(u16 *);
void *func_00165518(void *, s128 *, s128, s128);
void func_00168838(f32, f32);
/* matching device: the definition takes no arguments; the call passes two. */
void func_00168888(f32, f32);
void func_00168968(f32, f32, f32);
void func_00168A3C();
void func_0020C0F8(f32, f32, f32, f32);
Node *func_0031AF8C(void *, Descriptor *, s32, f32);
void *func_00344DA0(Body *);
/* matching device: the definition takes the curve function as a plain word and the direction as a float vector. */
void func_003452F8(Body *, s128, void (*)(), f32, f32);
void func_00345570(Body *, f32);
void func_0034869C(void *, f32);
void func_00349B2C(void *, const char *);
void func_00349EC8(void *, s32, f32);
/* matching device: the definition takes both addresses as plain words and returns a word. */
void func_00350FA8(Descriptor *, const char *);
void func_00351358(Action *);
/* matching device: the definition returns an address; the call only tests it. */
s32 func_00352868(Target *);
void func_003555C4(Motion *);
void func_0035AB88(Name *, const char *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s32 func_0036F508(void *, s32, s32);
f32 func_0036F548(void *, f32, f32);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: a quadword integer here; the definition takes a float vector. */
f32 func_0044C3A8(s128);
u128 func_0047DACC(u128, f32);
void func_0057F64C();
/* matching device: only its address is used; the definition takes and returns a float. */
void func_0057F658();

/* matching device: keep the three lift updates inline with their callers. */
static inline __attribute__((always_inline)) void setLiftTo(Body *body, s128 p, s128 flat)
{
    body->lift.x = body->lift.y = 0.0f;
    body->lift.position = flat;
    body->lift.next = flat;
    body->lift.previous = flat;
    f32 h = func_0044C3A8(p);
    body->lift.height = h;
    body->lift.nextHeight = h;
    body->lift.oldHeight = h;
    body->lift.time = body->lift.duration = 0.0f;
}

static inline __attribute__((always_inline)) void setLift(Body *body, s128 p) { setLiftTo(body, p, setY(p, 0.0f)); }

/* matching device: inline the rotation to keep the two matrix copies in the action frame. */
static inline __attribute__((always_inline)) Vec rotate(Body *body, f32 angle)
{
    Matrix m, local;
    func_00441F40(&local);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 xy = m2c_ee_ppacw_bits(0.0f, c);
    s128 zw = m2c_ee_ppacw_bits(0.0f, -s);
    s128 x = m2c_ee_ppacw(zw, xy);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    local.row[0] = x;
    local.row[1] = y;
    local.row[2] = z;
    local.row[3] = w;
    m = local;
    Vec v = reverseAfter(body->forward, local.row[0]);
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)w, v, 8, v);
}

s32 func_00589BFC(Action *self)
{
    Descriptor desc;
    Handle handle;
    Name name;
    s32 done = 0;
    Body *body = self->body;
    Group *group = body->group;
    s32 count = group->count;
    if (!self->active) {
        Target *target = group->items[group->index];
        if (target && func_00352868(target)) {
            Vec pos = (Vec)setY(body->main.position, body->main.height);
            Vec delta = __builtin_mips5900_vsub(15, self->origin, pos, self->origin);
            Vec normal = normalize(delta);
            body->pitch.duration = 0.0f;
            body->pitch.time = body->pitch.duration;
            f32 angle = getX(m2c_ee_prot3w((s128)normal)) * -1.91986191f;
            body->pitch.current = angle;
            body->pitch.target = angle;
            body->pitch.previous = angle;
            s128 rise = m2c_ee_vec4_bits(0.0f, 3.0f, 0.0f, 0.0f);
            setLift(body, rise);
            Vec sq = sumXYZ(__builtin_mips5900_vmul(15, delta, delta, delta));
            if (__builtin_sqrtf(getX((s128)sq)) < 5.0f) {
                f32 used = self->count * 0.2f;
                f32 total = D_00635484 * 27.499998f;
                f32 duration = atLeast(0.45f - used, 0.1f);
                f32 time = duration * D_00635484;
                self->active = 1;
                self->remaining = (s32)(total * 0.016666666f);
                self->timer = (s32)time;
                func_00350FA8(&desc, D_0070AEA8);
                Node *node = func_0031AF8C(func_00344DA0(body), &desc, 4, 1.1f - duration);
                Vec source = (Vec)setY(body->main.position, body->main.height);
                Vec down = (Vec)m2c_ee_vec4_bits(0.0f, -10.0f, 0.0f, 0.0f);
                Vec start = __builtin_mips5900_vadd(15, source, down, start);
                Vec diff = __builtin_mips5900_vsub(15, target->position, start, start);
                node->control->enabled = 1;
                setLift(body, (s128)diff);
                func_0035AB88(&name, D_0070AEB8);
                Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 8.0f, 0.0f, 0.0f);
                Vec point = __builtin_mips5900_vadd(15, self->origin, up, self->origin);
                s128 low = m2c_ee_ppacw_bits(1.5f, 1.5f);
                s128 high = m2c_ee_ppacw_bits(0.0f, 1.5f);
                func_00165518(&handle, &name.lo, (s128)point, m2c_ee_ppacw(high, low));
                ((u8 *)func_001652F0(&handle.id))[1] = 1;
                func_00349B2C(body->sound, D_0070AED0);
                func_00349B2C(body->sound, D_0070AEE8);
                func_00168A3C();
                func_0020C0F8(0.3f, 2.0f, 0.4f, 0.0f);
                func_00168838(0.3f, 0.3f);
                func_00168888(1.1f, 1.2f);
                func_00168968(0.3f, 6.0f, -4.0f);
                func_00349EC8(self->body->sound, 14, 0.55f);
                ++self->count;
            }
        }
        self->elapsed += D_00635488;
        if (self->elapsed >= 0.42f) {
            func_00351358(self);
            return self->count == 0 ? 1 : 2;
        }
    } else {
        f32 speed = 0.5f;
        if (--self->timer >= 0) {
            speed = -0.05f;
            Motion *main = &body->main;
            s128 none = 0;
            s128 low, flat;
            /* matching device: a second zero of its own; the clobber keeps the argument zero of the setter later. */
            asm("por %0,$0,$0" : "=r"(low) : : "a0");
            /* matching device: replace the Y word without converting the float; none stays in its register. */
            asm("pextlw %0,%2,%3" : "=r"(flat), "+r"(none) : "r"(0.0f), "r"(low));
            flat = m2c_ee_pcpyld(m2c_ee_pcpyud(none, none), flat);
            setLiftTo(body, 0, flat);
            if (self->timer == 0) {
                func_003555C4(main);
                ++self->phase;
#ifdef VERSION_SCPS_15096
                f32 height = randomBetween(40.0f, 60.0f);
                /* matching device: load the shortest time before the branch, outside the block of the draw. */
                f32 shortest = 0.4f;
#else
                f32 height = func_0036F548(&D_00698E48, 40.0f, 60.0f);
#endif
                if (self->count >= count) {
#ifdef VERSION_SCPS_15096
                    f32 length = randomBetween(shortest, 0.45f);
#else
                    f32 length = func_0036F548(&D_00698E48, 0.4f, 0.45f);
#endif
                    f32 delay = length - 0.05f;
                    body->pitch.previous = body->pitch.current;
                    body->pitch.target = 3.05432582f;
                    body->pitch.duration = delay;
                    body->pitch.time = 0.0f;
                    body->pitch.callback = func_0057F658;
                    body->pitch.time = atMost(0.0f, delay);
                    body->lift.time = 0.0f;
                    body->lift.duration = length;
                    body->lift.time = atMost(0.0f, length);
                    body->impulse = m2c_ee_vec4_bits(0, 5.0f, 0, 0);
                    body->lift.nextHeight = height;
                    body->lift.callback = func_0057F658;
                    body->lift.oldHeight = body->lift.height = 0;
                    func_0034869C(body->sound, 1.0f);
                    f32 angle = func_0036F548(&D_00698E48, -1.04719734f, 1.04719734f);
                    Vec rotation = rotate(body, angle);
                    s128 v = (s128)rotation;
                    s128 flat = func_0047DACC(0, 0.0f);
                    body->offset.position = flat;
                    body->offset.next = flat;
                    body->offset.previous = flat;
                    body->offset.x = body->offset.y = 0;
                    f32 h = func_0044C3A8(0);
                    body->offset.height = h;
                    body->offset.nextHeight = h;
                    body->offset.oldHeight = h;
                    body->offset.time = body->offset.duration = 0;
                    func_003452F8(body, v, func_0057F64C, 30.0f, 1.0f);
                    f32 x = getX(v);
                    /* matching device: empty; keeps the zero in its register for the next pack, after the rotation. */
                    asm("" : "+r"(none) : "r"(v));
                    f32 z = getX(m2c_ee_pcpyud(v, none));
                    s128 side = m2c_ee_vec4_bits(z, 0, x, 0);
                    for (s32 i = 0; i < 2; ++i) {
                        s128 dir = side;
                        if (i) {
                            Vec back = reverse((Vec)side);
                            dir = (s128)back;
                        }
                        Handle *out = &handle;
                        func_0035AB88(&name, D_0070A580);
                        s128 pos = setY(body->main.position, body->main.height);
                        s128 size = m2c_ee_vec4_bits(2.0f, 2.0f, 2.0f, 0.0f);
                        func_00165494(out, &name.lo, pos, size, dir);
                    }
                    Vec &direction = self->direction;
                    direction = func_0036F508(&D_00698E48, 0, 2) ? (Vec)side : reverse((Vec)side);
                    func_0020C0F8(0.4f, 2.0f, 0.4f, 0);
                    func_00168838(0.4f, 0.5f);
                } else {
#ifdef VERSION_SCPS_15096
                    f32 length = randomBetween(0.1f, 0.4f);
#else
                    f32 length = func_0036F548(&D_00698E48, 0.1f, 0.4f);
#endif
                    body->lift.oldHeight = body->lift.height = 0;
                    body->lift.duration = length;
                    body->lift.time = 0;
                    body->lift.time = atMost(body->lift.time, body->lift.duration);
                    body->lift.callback = func_0057F658;
                    body->lift.nextHeight = height * 0.6f;
                    return 2;
                }
            }
        }
        func_00345570(body, speed);
        done = --self->remaining == 0;
    }
    if (done) {
        func_00351358(self);
        return 2;
    }
    return 0;
}
}

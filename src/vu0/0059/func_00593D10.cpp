#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. Vectors travel as 128-bit integers and only
   become float vectors inside an operation. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; s32 curve, pad; s128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Position { VectorTrack path; ScalarTrack height; };
struct AngleTrack { f32 time, duration; f32 (*curve)(f32); s32 unkC; f32 value, start, end; };

struct Actor {
    u8 pad0[0x10];
    Position position;
    u8 pad70[0xE0 - 0x70];
    s128 facing;
    u8 padF0[0x160 - 0xF0];
    AngleTrack turn, lean;
    u8 pad198[0x260 - 0x198];
    s128 offset;
    u8 pad270[0x3D0 - 0x270];
    u8 voice[0x464 - 0x3D0];
    f32 speed;
    u8 pad468[0x48C - 0x468];
    s32 state;
    u8 pad490[0x7C8 - 0x490];
    s32 unk7C8;
    u8 pad7CC[0x840 - 0x7CC];
    s32 mode;
};

struct Link { u8 pad0[0x70]; s128 position, direction; };

struct Action;
typedef s32 (Action::*Handler)();

struct Action {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Link *link;
    Handler next;
#ifdef VERSION_SCPS_15096
    u8 pad38[0x50 - 0x38];
    f32 side;
    s32 framesLeft;
    f32 rate, tilt, unk6C;
#else
    u8 pad38[0x60 - 0x38];
    f32 side, rate, tilt, unk6C;
#endif
    s32 frames, delay;
};

struct Clip { s128 data[3]; };
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Control { u8 pad0[0x40]; s32 enabled; };
struct Node { u8 pad0[0x140]; Control *control; };
struct Random;

extern "C" {
extern Random D_00698E48;
extern f32 D_00635484, D_00635488;
extern const char D_0070D080[], D_0070D250[], D_0070D260[], D_0070D270[];
extern const Handler D_0070D248;
void func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
s128 func_003451A0(Actor *);
void func_00355A50(s128 *, s128, f32);
f32 func_0036F548(Random *, f32, f32);
f32 func_0057F658(f32);
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
void func_00349B50(void *, const char *);
Name func_0035AB88(const char *);
void func_00165494(Handle *, const Name *, s128, s128, s128);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00351218(Action *);
}

#ifdef VERSION_SCPS_15096
/* A random number from 0 up to 1, drawn from the VU0 generator. */
static inline f32 random_unit()
{
    typedef float Lanes __attribute__((vector_size(16)));
    /* matching device: vf0 supplies the constant 1. */
    register Lanes one asm("vf0");
    Lanes drawn;
    f32 value;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. The number is read as
       well as written, which keeps its register free of the values before it. */
    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(drawn));
    return value;
}

static inline f32 random_between(f32 low, f32 high)
{
    f32 unit = random_unit();
    return low + (high - low) * unit;
}

/* Converts a count of 60 Hz frames to the current rate, rounded. */
static inline s32 Frames(s32 count)
{
    return (s32)(((f32)count + 0.499999f) * D_00635484 * 0.016666666f);
}
#endif

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: read the low word of the vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 WithY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline s128 Scale(s128 v, f32 f) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline s128 Cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline s128 Up()
{
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    return (s128)__builtin_mips5900_vaddbc(2, unit, unit, 8, up);
}

static inline f32 Dot(s128 a, s128 b)
{
    Vec v;
    v = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return GetX((s128)v);
}

static inline s128 Normalize(s128 v)
{
    /* The squared length and the result share one variable. */
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, t);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return (s128)r;
}

static inline void SetPosition(Actor *p, s128 v)
{
    s128 flat = func_0047DACC(v, 0.0f);
    p->position.path.value = flat;
    p->position.path.end = flat;
    p->position.path.start = flat;
    p->position.path.time = p->position.path.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    p->position.height.value = y;
    p->position.height.end = y;
    p->position.height.start = y;
    p->position.height.time = p->position.height.duration = 0.0f;
}

static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    /* matching device: single min.s instruction with the start time as the first operand. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline void SetLean(Actor *a, f32 v)
{
    a->lean.value = v;
    a->lean.end = v;
    a->lean.start = v;
    a->lean.duration = 0.0f;
    a->lean.time = 0.0f;
}

static inline void TurnTo(Actor *a, f32 target, f32 (*curve)(f32), f32 duration)
{
    a->turn.time = a->turn.duration = 0.0f;
    a->turn.start = a->turn.value;
    a->turn.end = target;
    a->turn.duration = duration;
    a->turn.time = Min(a->turn.time, duration);
    a->turn.curve = curve;
}

static inline void SetSide(f32 &side, f32 v)
{
    side = v < 0.0f ? -1.0f : 1.0f;
}

extern "C" void func_00593D10(Action *self)
{
    Actor *actor = self->actor;
    actor->state = 0x5042;
    actor->mode = 0x13;
    {
        Clip clip;
        func_00350FA8(&clip, D_0070D250);
        func_0031AF8C(func_00344DA0(actor), &clip, 4, 3.0f)->control->enabled = 1;
    }
#ifdef VERSION_SCPS_15096
    self->rate = 2.5f;
#else
    self->rate = 150.0f / actor->speed;
#endif
    s128 velocity = func_003451A0(actor);
    s128 across = Normalize(WithY(Cross(self->link->direction, Up()), 0.0f));
#ifdef VERSION_SCPS_15096
    /* matching device: the side is stored through a reference after the frame count is computed. */
    f32 &side = self->side;
    f32 direction = Dot(velocity, across) < 0.0f ? -1.0f : 1.0f;
    self->framesLeft = Frames((s32)(200.0f / self->rate));
    side = direction;
    func_00355A50(&actor->facing, Scale(across, self->side), 10.471973f);
    self->tilt = random_between(-0.6981316f, 0.6981316f) * self->side;
#else
    SetSide(self->side, Dot(velocity, across));
    func_00355A50(&actor->facing, Scale(across, self->side), 10.471973f);
    self->tilt = func_0036F548(&D_00698E48, -0.6981316f, 0.6981316f) * self->side;
#endif
    actor->unk7C8 = 0;
    SetLean(actor, self->side * -0.8726645f);
    actor->offset = Pack(0.0f, 4.0f, 0.0f, 0.0f);
#ifdef VERSION_SCPS_15096
    f32 angle = random_between(0.43633226f, 0.78539807f);
    f32 duration = random_between(D_00635488 * 30.0f, D_00635488 * 90.0f);
    TurnTo(actor, angle, func_0057F658, duration);
#else
    f32 angle = func_0036F548(&D_00698E48, 0.43633226f, 0.78539807f);
    TurnTo(actor, angle, func_0057F658,
           func_0036F548(&D_00698E48, D_00635488 * 30.0f, D_00635488 * 90.0f));
#endif
    self->frames = (s32)(D_00635484 * 20.499998f * 0.016666666f);
    SetPosition(actor, self->link->position);
    self->unk6C = 0.0f;
    self->delay = (s32)(D_00635484 * 10.499998f * 0.016666666f);
    func_00349B50(actor->voice, D_0070D260);
    func_00349B50(actor->voice, D_0070D270);
    {
        Handle handle;
        Name name = func_0035AB88(D_0070D080);
        func_00165494(&handle, &name, self->link->position, Pack(1.0f, 1.0f, 1.0f, 0.0f), self->link->direction);
    }
    func_0020C0F8(0.4f, 4.0f, 2.0f, 0.0f);
    self->next = D_0070D248;
    func_00351218(self);
}

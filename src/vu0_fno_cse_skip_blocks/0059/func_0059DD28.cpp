/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations, and -fno-cse-skip-blocks loads the constants
   again after each branch. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Curve)(f32);

/* The layouts follow func_0059DF70, which updates the state started here. */
struct Track {
    f32 time, duration;
    Curve curve;
    f32 value, current, start, end;
};
struct Item {
    u8 pad[0x78];
    s32 state;
};
struct List {
    u8 pad[4];
    Item **items;
    u8 pad8[0x10];
    u32 kind;
    s32 index;
};
struct Actor {
    u8 pad[0x40C];
    List *list;
    u8 pad410[0x7C];
    s32 flags;
};
struct Settings {
    u8 pad[0x30];
    f32 height, speed;
    u8 pad38[0xC];
    f32 time;
};
struct Target {
    u8 pad[0x30];
    Vec position;
};
struct Camera {
    u8 pad[0x180];
    Vec position;
};
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0xC];
    Settings settings;
    u8 pad78[0x14C - 0x78];
    Target *target;
    u8 pad150[0x50];
    Vec direction;
    u8 pad1B0[4];
    Track push;
    s8 thrown, pad1D1, fallen;
};
struct Random;

/* matching device: use the unit lane of vf0 for the reciprocal length. */
register Vec unit asm("vf0");

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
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
#endif

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    /* matching device: keep the EE minimum for constant durations. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

extern "C" {
extern f32 D_00635488;
extern Random D_00698E48;
extern Camera *D_00697208;
void func_0034D024(Self *);
f32 func_0036F548(Random *, f32, f32);
/* matching device: the third argument is passed as a word by the definition; here it is the easing curve. */
void func_003452F8(Actor *, Vec, Curve, f32, f32);
f32 func_003317FC(f32);
f32 func_0057F63C(f32);
s32 func_00350970();
void func_0059F1E8(Camera *, s32);

void func_0059DD28(Self *self)
{
    Settings *settings = &self->settings;
    self->settings.time = 0.0f;
    Actor *actor = self->actor;
    func_0034D024(self);

#ifdef VERSION_SCPS_15096
    f32 lift = random_between(-5.0f, -3.0f);
#else
    Random *random = &D_00698E48;
    f32 lift = func_0036F548(random, -5.0f, -3.0f);
#endif
    if (actor->list->kind - 2 < 2)
        lift *= 0.5f;

    Vec away = __builtin_mips5900_vsub(15, self->target->position, D_00697208->position, self->target->position);
    self->direction = normalize((Vec)setY((s128)away, 0.0f));
#ifdef VERSION_SCPS_15096
    f32 time = func_0036F548(&D_00698E48, 0.3f, 0.6f);
#else
    f32 time = func_0036F548(random, 0.3f, 0.6f);
#endif
    func_003452F8(actor, self->direction, func_003317FC, lift, time);

    s32 slowed = func_00350970();
    f32 start = 3.0f;
    if (slowed)
        start = 2.0f;

    f32 duration = D_00635488 * 16.0f;
    f32 zero = 0.0f;
    self->push.time = self->push.duration = zero;
    self->push.current = self->push.start = self->push.value = zero;
    self->push.start = start;
    self->push.duration = duration;
    self->push.time = minimum(self->push.time, duration);
    self->push.curve = func_0057F63C;

#ifdef VERSION_SCPS_15096
    settings->height = random_between(40.0f, 65.0f);
#else
    Random *second = &D_00698E48;
    settings->height = func_0036F548(second, 40.0f, 65.0f);
#endif
    self->fallen = 0;
    if (!self->thrown) {
        actor->flags &= ~0x20;
#ifdef VERSION_SCPS_15096
        self->settings.speed = random_between(-5.0f, 21.0f);
#else
        self->settings.speed = func_0036F548(second, -5.0f, 21.0f);
#endif
    } else {
#ifdef VERSION_SCPS_15096
        self->settings.speed = random_between(-15.0f, 24.0f);
#else
        self->settings.speed = func_0036F548(second, -15.0f, 24.0f);
#endif
    }

    List *list = actor->list;
    list->items[list->index]->state = 0;
    func_0059F1E8(D_00697208, 2);
    /* matching device: keep the last call an ordinary call followed by the epilogue. */
    asm("");
}
}

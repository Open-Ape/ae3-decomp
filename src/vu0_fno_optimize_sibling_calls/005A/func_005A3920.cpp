/* matching device: -fno-optimize-sibling-calls keeps the last calls before the shared epilogue. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Track {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 pad;
    f32 current, start, end;
};
struct Control {
    u8 pad[0x40];
    s32 active;
};
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xD0 - 0x60];
    s128 offset;
    u8 padE0[0x160 - 0xE0];
    Track roll;
    u8 pad17C[0x300 - 0x17C];
    Control control;
    u8 pad344[0x3D0 - 0x344];
    u8 sound[0x47D - 0x3D0];
    bool invulnerable;
    u8 pad47E[0x838 - 0x47E];
    s32 f838;
    u8 pad83C[4];
    s32 mode;
};
struct Vehicle {
    u8 pad[4];
    Actor *driver;
    u8 pad8[0x38 - 8];
    f32 charge;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Vehicle *vehicle;
    u8 pad30[0x3E - 0x30];
    bool leaning;
    u8 pad3F[0x48 - 0x3F];
    s32 charging, refresh;
    u8 pad50[8];
    f32 angle;
    u8 pad5C[0x68 - 0x5C];
    f32 rate;
    s32 sway;
    u8 pad70[4];
    s32 delay, period;
    u8 pad7C[0xB8 - 0x7C];
    s32 phase;
};
struct Random;
struct State;

extern "C" {
extern f32 D_00635484, D_00635488;
extern Random D_00698E48;
void func_00344798(Actor *);
s32 func_00350754(Control *);
void func_00330E9C(Vehicle *);
State *func_0033E804(Actor *, s32, f32, f32);
f32 func_0036F548(Random *, f32, f32);
void func_00349DF4(void *, s128, s32);
void *func_0052565C(s32);
void func_002B1238(void *, f32);
State *func_00339DEC(Actor *);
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

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline f32 Clamp(f32 v, f32 low, f32 high)
{
    /* matching device: each bound as one instruction, in place. */
    asm("max.s %0,%0,%1" : "+f"(v) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(v) : "f"(high));
    return v;
}

static inline void Show(f32 charge)
{
    func_002B1238(func_0052565C(0), charge);
}

/* Changes the charge within 0 and the limit; true once it is used up. */
static inline bool Charge(Action *self, f32 step, f32 limit)
{
    Vehicle *vehicle = self->vehicle;
#ifndef VERSION_SCPS_15096
    if (vehicle->driver->invulnerable)
        return false;
#endif
    f32 charge = Clamp(vehicle->charge + step, 0.0f, limit);
    vehicle->charge = charge;
    Show(charge);
    return self->vehicle->charge <= 0.0f;
}

static inline s32 Turning(Action *self)
{
    return (u32)(self->phase - 2) < 2;
}

/* Sways the vehicle, drains or fills its charge and refreshes the charge display. */
extern "C" State *func_005A3920(Action *self)
{
    Actor *actor = self->actor;
    func_00344798(actor);
    actor->f838 = 0;
    /* matching device: form the control pointer before the direct test of its flag. */
    Control *control = &actor->control;
    if (!actor->control.active || !func_00350754(control)) {
        func_00330E9C(self->vehicle);
        return func_0033E804(self->actor, 2, 0.0f, 0.0f);
    }
    actor->offset = m2c_ee_vec4_bits(0.0f, 6.0f, 0.0f, 0.0f);
    if (--self->sway <= 0) {
#ifdef VERSION_SCPS_15096
        self->rate = random_between(-5.0f, 5.0f);
#else
        self->rate = func_0036F548(&D_00698E48, -5.0f, 5.0f);
#endif
        s32 longest = 100;
        if (Turning(self)) {
            self->rate *= 2.0f;
            longest = 30;
        }
#ifdef VERSION_SCPS_15096
        f32 limit = longest;
        self->sway = (s32)(random_unit() * limit) + 20;
#else
        self->sway = (s32)func_0036F548(&D_00698E48, 0.0f, (f32)longest) + 20;
#endif
    }
    self->angle += self->rate * D_00635488;
    self->rate = (self->rate + self->angle * -0.5f) * 0.98f;
    if (self->leaning && Turning(self)) {
        f32 roll = self->angle * -0.0872664526f;
        actor->roll.current = roll;
        actor->roll.end = roll;
        actor->roll.start = roll;
        actor->roll.duration = 0.0f;
        actor->roll.time = 0.0f;
    }
    func_00349DF4(actor->sound, SetY(actor->position, actor->height), 0);

    bool boosting = actor->mode == 11 || actor->mode == 31;
    if (self->charging > 0) {
        Charge(self, D_00635488 * 1.5000149f, 1.0f);
        self->charging--;
    } else if (!boosting || self->vehicle->charge < 1.0f) {
        self->refresh = (s32)(D_00635484 * 45.4999962f * 0.016666666f);
        f32 time = 1.0f;
        if (!boosting)
            time = -15.0f;
        if (Charge(self, D_00635488 / time, 1.0f))
            return func_00339DEC(actor);
    }
    if (--self->refresh > 0)
        Show(self->vehicle->charge);
    self->delay--;
    self->period--;
    return 0;
}

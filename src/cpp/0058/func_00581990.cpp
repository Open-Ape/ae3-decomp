#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* Layouts are inferred from the calls and the field accesses. */
struct Name { s128 key[2]; };
struct State { void *handler, *adjustment; };
typedef f32 (*Curve)(f32);
struct Actor { u8 pad[4]; void *model; u8 pad8[0xC8]; s128 velocity; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State state;
    s32 step;
    s32 target;
    u8 pad3C[0x14];
    f32 time, duration;
    Curve curve;
    f32 from, to, depth;
    u8 pad68[9];
    u8 done;
};
}

extern "C" {
extern const Name D_00709EA0;
extern const State D_00709EC0, D_00709E40;
void func_00581FEC(Action *);
s32 func_00323F70(void *);
s32 func_002716BC(void);
s32 func_003713F8(s32, Name *);
void func_001656F4(s32);
s32 func_00351218(Action *);
s32 func_00292DDC(void);
void func_00168D1C(f32);
s32 func_00292DE8(void);
f32 func_0057F644(f32);
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    /* matching device: the EE minimum in this form keeps its register order. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

/* matching device: load both words before storing them. */
static inline void setState(Action *self, const State &s)
{
    void *handler = s.handler, *adjustment = s.adjustment;
    self->state.handler = handler;
    self->state.adjustment = adjustment;
}

/* Starts the action: finds its target and either waits, plays the timed approach or continues at once. */
extern "C" s32 func_00581990(Action *self)
{
    Actor *actor = self->actor;
    f32 zero = 0.0f;
    actor->velocity = pack(zero, 5.0f, zero, zero);
    func_00581FEC(self);
    if (func_00323F70(actor->model)) {
        s32 stage = func_002716BC();
        Name name = D_00709EA0;
        self->target = func_003713F8(stage, &name);
        func_001656F4(0);
        self->step = 0;
        setState(self, D_00709EC0);
        return func_00351218(self);
    } else {
        if (func_00292DDC()) {
            func_00168D1C(0.75f);
            return 0;
        }
        self->target = func_00292DE8();
        self->done = 0;
        func_001656F4(0);
        f32 duration = 0.2f;
        if (!self->target) {
            self->to = zero;
            self->time = minimum(zero, duration);
            self->from = zero;
            setState(self, D_00709E40);
            self->step = 2;
            self->depth = -50.0f;
            self->curve = func_0057F644;
            self->duration = duration;
        } else {
            self->step = 0;
            setState(self, D_00709EC0);
        }
        return func_00351218(self);
    }
}

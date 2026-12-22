#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the wall origin, the step countdown and the height update. */
struct Player;
struct Voice;
struct Clip {
    s128 name[2];
    f32 low, high, rate;
    s32 key;
};
struct Wall {
    u8 pad[0x70];
    s128 origin;
};

struct Runner {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x370];
    u8 *voiceOwner;

    f32 worldY() const
    {
        s128 low;
        /* matching device: insert the actor height in the second lane. */
        asm("pextlw %0,%1,%2" : "=r"(low) : "r"(height), "r"(position));
        s128 point = m2c_ee_pcpyld(m2c_ee_pcpyud(position, position), low);
        f32 y;
        /* matching device: extract the rotated low word as float bits. */
        asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(point)));
        /* matching device: keep the extracted lane in a separate float temporary. */
        f32 current = y;
        asm("" : "+f"(current));
        return current;
    }
};

typedef f32 (*Curve)(f32);

/* matching device: preserve the order of the minimum operands. */
static inline f32 least(f32 a, f32 b)
{
    /* matching device: binding this input keeps the duration live across the frame conversion. */
    register f32 arg asm("$f0") = a;
    f32 result;
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(arg), "f"(b));
    return result;
}

struct Rise {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};

struct WallRun {
    typedef s32 (WallRun::*State)();
    u8 pad[0x20];
    Runner *runner;
    u8 pad24[8];
    Wall *wall;
    State state;
#ifdef VERSION_SCPS_15096
    u8 pad38[0x34];
#else
    u8 pad38[8];
    s128 origin;
    u8 pad50[0x28];
#endif
    s32 stepDelay;
    u8 pad7C[4];
    Rise rise;
    f32 timer;

    /* matching device: bind the member pointer to the existing update routine. */
    s32 update() asm("func_005942BC");
};

extern "C" {
extern f32 D_00635484, D_00635488;
s32 func_00350FA8(s32, s32);
void *func_00344DA0(void *);
Player *func_0031AF8C(Player *, const Clip *, s32, f32);
void func_003497A8(Voice *, s32);
void func_0034869C(u8 **, f32);
f32 func_0057F64C(f32);
/* matching device: use the derived action type for the base state dispatcher. */
s32 func_00351218(WallRun *);

s32 func_00594140(WallRun *self)
{
    Runner *runner = self->runner;
    u8 **voice = &runner->voiceOwner;
#ifndef VERSION_SCPS_15096
    self->origin = self->wall->origin;
#endif
    Clip clip;
    func_00350FA8((s32)&clip, (s32)"run_s_02");
    func_0031AF8C((Player *)func_00344DA0(runner), &clip, 10, 1.0f);

    f32 y = runner->worldY();
    self->stepDelay = (s32)(D_00635484 * 12.499998f * 0.016666666f);

    self->rise.duration = 0.0f;
    self->rise.to = y;
    self->rise.value = y;
    /* matching device: reload the cleared duration without reusing it for the time reset. */
    f32 elapsed = static_cast<const volatile f32 &>(self->rise.duration);
    self->rise.time = 0.0f;
    f32 length = D_00635488 * 8.0f;
    self->rise.duration = length;
    self->rise.to = y + 5.0f;
    self->rise.from = y;
    self->rise.time = least(elapsed, length);
    self->rise.curve = func_0057F64C;
    self->timer = D_00635488 * 60.0f;

#ifdef VERSION_SCPS_15096
    func_003497A8((Voice *)voice, 44);
#else
    func_003497A8((Voice *)voice, 45);
#endif
    func_0034869C(voice, 0.1f);
    self->state = &WallRun::update;
    return func_00351218(self);
}
}

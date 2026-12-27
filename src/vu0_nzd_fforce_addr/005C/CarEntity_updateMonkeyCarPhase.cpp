/* matching device: -mvu0-use-vf1-vf31 for the particle offset, -mno-check-zero-division for the timer
 * remainder and -fforce-addr for the scalar constants. */
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name {
    s128 a, b;
    bool empty() const { return emptyName(a) && emptyName(b); }
};
struct Effect { u8 pad[0x40]; s128 scale; };
struct Callback { void (**vt)(Callback *, s32); };
struct Object {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0x1C];
    Callback callback;
    bool disabled;
    u8 pad61[0x150 - 0x61];
    Name spawn;
    u8 pad170[0x24];
    f32 rate;
    s32 remaining;
    u8 pad19C[0x2B0 - 0x19C];
    f32 time, phase;
    u8 pad2B8[0x18];
    f32 angle;
    u8 pad2D4[0x20];
    s32 state;
    f32 speed, step, goal;
    s32 ticks;
    f32 targetStep;
    u8 pad30C[4];
    bool boost;
    u8 pad311[0xB];
    f32 flash;
    s32 delay;
    bool done;
    u8 pad325[3];
    f32 height;
    bool reset;
    u8 pad32D[0x3A0 - 0x32D];
    void *child;
    u8 pad3A4[0xC];
    u8 status;
};

extern "C" {
extern char D_00717198[], D_00717248[];
extern u8 gameRandom[];
void Timer_advance(f32 *, f32);
s32 CarEntity_getRunawaySpeed(Object *, f32 *);
f32 Random_float(void *, f32, f32);
f32 Random_nextFloat(void *);
f32 fastCos(f32);
f32 fastSin(f32);
void Octaword_fromText(Name *, const char *);
Vec randomDirectionInSpace();
void effects_playAt(u16 *, const Name *, Vec);
Effect *EffectHandle_placement(u16 *);
void *MonkeyEntity_create(const Name *, Vec, s128, s32, s32, s32, s32);
void InfTransmitter_turnOff(u8 *);
}

/* Runs the phases of the monkey car: slowing to a stop, fleeing from the player, exploding when it has no hit points
 * left, and setting its monkey free. */
extern "C" void CarEntity_updateMonkeyCarPhase(Object *p)
{
    u16 handle[2];
    Name name;
    if (p->reset) {
        p->reset = false;
        Timer_advance(&p->time, 1.4f);
    } else {
        Timer_advance(&p->time, p->speed);
    }
    if (p->boost && p->remaining > 0)
        p->speed *= 4.0f;
    if (!p->reset)
        Timer_advance(&p->phase, p->step);

    switch (p->state) {
    case 0:
        p->step = 0;
        p->speed -= p->speed * 0.0333333313f;
        if (CarEntity_getRunawaySpeed(p, &p->goal)) {
            p->state = 1;
            p->ticks = 0;
            p->targetStep = 5.0f;
        } else if (p->remaining <= 0) {
            p->state = 2;
            p->delay = 0;
        }
        break;
    case 1:
        p->ticks++;
        p->step += (p->targetStep - p->step) * 0.333333313f;
        if (p->ticks % 60 == 0)
            p->targetStep = Random_float(gameRandom, -3.0f, 3.0f);
        p->speed += p->rate * (p->goal - p->speed) * 0.099999994f;
        if (Random_nextFloat(gameRandom) < 0.01f)
            p->flash = 0.3f;
        if (p->height > 2.0f && !(p->ticks & 127)) {
            Octaword_fromText(&name, D_00717248);
            effects_playAt(handle, &name, p->position);
            EffectHandle_placement(handle)->scale = m2c_ee_vec4_bits(5, 5, 5, 1);
        }
        if (p->remaining <= 0) {
            p->state = 2;
            p->delay = 0;
        }
        break;
    case 2:
        p->delay++;
        if (p->delay > 30 && p->delay < 200 && !(p->delay & 15)) {
            Octaword_fromText(&name, D_00717198);
            /* Keep the position packed across the random offset call. */
            s128 point = (s128)p->position;
            Vec offset = randomDirectionInSpace();
            Vec pos = (Vec)point;
            offset = __builtin_mips5900_vmul(15, offset, (Vec)m2c_ee_vec4_bits(15, 15, 13, 0), offset);
            Vec sum = __builtin_mips5900_vadd(15, pos, offset, offset);
            effects_playAt(handle, &name, sum);
            EffectHandle_placement(handle)->scale = m2c_ee_vec4_bits(2, 2, 2, 1);
        }
        if (p->delay == 230) {
            Octaword_fromText(&name, D_00717198);
            effects_playAt(handle, &name, p->position);
            EffectHandle_placement(handle)->scale = m2c_ee_vec4_bits(5, 5, 5, 1);
            p->state = 3;
        }
        break;
    case 3:
        if (!p->child && !p->spawn.empty()) {
            f32 y = 0.0f;
            f32 x = fastCos(p->angle);
            f32 z = fastSin(p->angle);
            p->child = MonkeyEntity_create(&p->spawn, p->position, m2c_ee_vec4_bits(x, y, z, 1), 0, 0, 0, 0);
            InfTransmitter_turnOff(&p->status);
        }
        Callback *callback = &p->callback;
        if (!p->disabled)
            callback->vt[0](callback, 1);
        p->done = true;
        break;
    }
}

#include "common.h"
#include "m2c_ee_packed.h"
#include "random_range.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations, and -fno-strict-aliasing orders the reads
   of the body and the owner before the stores of the name copy. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the field accesses below. */
struct Name {
    s128 lo, hi;
    /* matching device: read the upper half first and store it through a plain pointer, which sets the order of
       the two loads and the two stores. */
    Name(const Name &o)
    {
        s128 upper = o.hi, lower = o.lo;
        lo = lower;
        ((s128 *)this)[1] = upper;
    }
};
struct Item {
    u8 pad[0x70];
    s32 type;
};
struct Group {
    u8 pad[4];
    Item **items;
    s32 count;
    u8 padC[0x10];
    s32 index;
};
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x3AC];
    Group *group;
};
struct State { void *handler, *arg; };
struct Action;
struct Methods { u8 pad[0x30]; void (*begin)(Action *); };
struct Action {
    Methods *vt;
    u8 pad4[0x1C];
    Body *body;
    u8 pad24[0x2C];
    s32 level;
    u8 pad54[0xEC];
    State state;
    u8 pad148[0x28];
    s32 next, delay, timer;
    u8 last, effect;
};

}

extern "C" {
extern f32 game_pictureRate;
extern s32 currentPlayer;
extern const Name D_00712F40;
extern const char D_00712F60[];
extern const State CatchAction_Step_UpdateRelease;
void cameraPunch_start(f32, f32, f32);
void cameras_shake(f32, f32, f32, f32);
void Exploade_create(Name *, const char *, s128, s128, s32);
s32 PlayerState_updateAll(Action *);

/* Starts the release: sets the first delay, shakes the camera and plays the start effect. */
s32 CatchAction_stepBeginRelease(Action *self)
{
    /* matching device: vf0 supplies zero and the unit W lane. */
    register Vec unit asm("vf0");
    self->next = 0;
    self->delay = -1;
    self->last = self->level == 0;
    Body *body = self->body;
    Group *group = body->group;
    s32 count = group->count;
    if (group->items[group->index]->type == 19) {
        f32 low = 0.1f - (count - 1) * 0.2f;
#ifdef VERSION_SCPS_15096
        /* matching device: an empty statement keeps the 0.05 load before the subtraction. */
        asm("" : "+f"(low));
#endif
        self->timer = (s32)(randomRange(low >? 0.05f, 0.1f) * game_pictureRate);
    } else {
        self->timer = 999999;
    }
    f32 a = Random_float(&gameRandom, 0.2f, 0.7f);
    f32 b = Random_float(&gameRandom, -5.0f, 12.0f);
    cameraPunch_start(a, b, Random_float(&gameRandom, -15.0f, 4.0f));
    f32 c = Random_float(&gameRandom, 0.3f, 2.0f);
    f32 d = Random_float(&gameRandom, 0.5f, 1.5f);
    cameras_shake(c, d, Random_float(&gameRandom, 0.3f, 0.7f), 0.0f);
    self->vt->begin(self);
    if (self->effect) {
        Vec up;
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        /* The position with its Y word replaced by the height. */
        s128 low, point = body->position;
        f32 height = body->height;
        /* matching device: the point is also an output, so its upper half is taken after this instruction. */
        asm("pextlw %0,%2,%1" : "=r"(low), "+r"(point) : "r"(height));
        Name name = D_00712F40;
        point = m2c_ee_pcpyud(point, point);
        Exploade_create(&name, D_00712F60, m2c_ee_pcpyld(point, low), (s128)up, currentPlayer);
    }
    __builtin_memcpy(&self->state, &CatchAction_Step_UpdateRelease, sizeof(State));
    return PlayerState_updateAll(self);
}
}

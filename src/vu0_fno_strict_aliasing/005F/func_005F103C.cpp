/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Sound names are 32-byte buffers filled in place. */
struct Name { char text[32]; } __attribute__((aligned(16)));
/* matching device: retail holds this name twice; a type of its own gives the second use its own constant. */
struct NameAgain { char text[32]; } __attribute__((aligned(16)));
struct Talk { u8 pad[5]; bool busy; };

/* Layout shared with PersonalPhoneEntity_onHit. Names inferred from the phone animation and sound calls. */
struct Self {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0x10];
    bool done;
    u8 pad51[0x9B];
    void *animation;
    u8 padF0[0x70];
    s32 state;
    u8 pad164[4];
    bool active;
    u8 pad169[0x297];
    u8 effect[0x90];
    Talk *talk;
    u8 pad494[0x30];
    f32 fall;
    u8 pad4C8[0x2C];
    f32 power;
    u8 pad4F8[0x20];
    s32 hits;
    f32 delay;
    u8 pad520[0xC];
    f32 timer;
    u8 pad530[0x10];
    Vec home;
};

extern "C" {
extern const f32 D_00635488, D_006999E0, D_006999E4;
f32 func_0037EFCC(void *);
f32 func_0037F008(void *);
s32 func_0037F044(void *);
void func_0037F0C0(void *, f32, f32);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_00207F90(void *);
Vec func_0037A948();
f32 func_004748AC(Vec, Vec);
}

static inline f32 distance(const Self *self)
{
    Vec eye = func_0037A948();
    Vec d = __builtin_mips5900_vsub(15, eye, self->home, eye);
    return __builtin_sqrtf(func_004748AC(d, d));
}

extern "C" void func_005F103C(Self *self)
{
    switch (self->state) {
    case 1: {
        self->active = false;
        f32 now = func_0037EFCC(self->animation);
        f32 last = func_0037F008(self->animation) - 0.5333333f;
        if (now >= last) {
            func_0037F0C0(self->animation, last, 0.0f);
            self->state = 3;
        }
        break;
    }
    case 3:
        if (distance(self) < D_006999E4) {
            self->state = 17;
            Name name = {"COM3_NSYS_Keitai_Kaihei"};
            self->active = false;
            func_0036252C(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
            func_0037F0C0(self->animation, func_0037EFCC(self->animation), 1.0f);
        }
        break;
    case 2:
        if (distance(self) >= D_006999E4) {
            self->state = 8;
        } else if (self->active) {
            /* matching device: read the frame time as a variable, so the reset stays behind it. */
            self->fall = *(f32 *)&D_00635488 * self->power * -55.0f;
            self->state = 5;
            self->delay = 0.0f;
        }
        break;
    case 5:
        self->timer = 0.0f;
        self->state = 6;
        break;
    case 6:
        self->active = false;
        self->timer += D_00635488;
        if (self->timer > D_006999E0) {
            Name name = {"COM3_NSYS_Call2"};
            func_0036252C(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
            func_00207F90(self->effect);
            while (0) {} /* matching device: an empty statement keeps the stores apart from the call in scheduling. */
            self->state = 7;
            self->done = true;
        }
        break;
    case 7:
        if (!self->talk->busy) {
            self->active = false;
            self->state = 2;
        }
        break;
    case 8:
        func_0037F0C0(self->animation, func_0037EFCC(self->animation), -1.0f);
        self->state = 9;
        break;
    case 9: {
        f32 last = func_0037F008(self->animation) - 0.5333333f;
        if (func_0037EFCC(self->animation) <= last) {
            NameAgain name = {"COM3_NSYS_Keitai_Kaihei"};
            func_0036252C((const Name *)&name, self->position, 64, 64, 0, 0, 0, 1.0f);
            func_0037F0C0(self->animation, last, 0.0f);
            self->active = false;
            self->state = 3;
        }
        break;
    }
    case 17:
        if (func_0037F044(self->animation)) {
            self->hits = 0;
            self->state = 2;
        }
        break;
    }
}

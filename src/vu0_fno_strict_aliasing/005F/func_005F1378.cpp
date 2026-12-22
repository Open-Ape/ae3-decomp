#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Sound names are 32-byte buffers filled in place. */
struct Name { char text[32]; } __attribute__((aligned(16)));
struct Component { virtual s32 value() = 0; };
struct Actor {
    virtual void a() = 0;
    virtual void b() = 0;
    virtual Component *find(s128 name) = 0;
};
struct Pad { u8 pad0[0x20]; Vec left; u8 pad30[0x60]; Vec right; };
struct Speaker { u8 pad[5]; u8 busy; };
/* matching device: retail holds this name twice; a type of its own gives the second use its own constant. */
struct NameAgain { char text[32]; } __attribute__((aligned(16)));
struct Self {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x10];
    bool called;
    u8 pad51[0xF];
    u8 message[0x8C];
    void *model;
    u8 padF0[0x70];
    s32 state;           /* 1 opening, 3 closed, 5-7 calling, 8-9 closing, 14-16 open */
    u8 pad164[4];
    bool pressed;
    u8 pad169[0x297];
    u8 path[0x90];
    Speaker *speaker;
    u8 pad494[0x30];
    f32 turn;
    u8 pad4C8[0x2C];
    f32 turnRate;
    f32 openTime;
    f32 idleTime;
    Vec lastPlayer;
    bool calling;
    bool watching;
    u8 pad512[0xA];
    f32 turnTime;
    u8 pad520[0xC];
    f32 callTime;
    s32 stillFrames;
    u8 pad534[0xC];
    Vec home;
};

extern "C" {
extern const f32 D_00635488, D_006999E0, D_006999E4, D_006999E8;
extern s32 D_006496F8;
extern Pad D_00649730;
extern s128 D_0071A2D0, D_0071A610;
f32 func_0037EFCC(void *);
f32 func_0037F008(void *);
s32 func_0037F044(void *);
void func_0037F0C0(void *, f32, f32);
Vec func_0037A948();
f32 func_004748AC(Vec, Vec);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void *func_002716BC();
void func_00371424(void *, void *, s32);
void func_005F193C(Self *);
void func_00207F90(void *);
Actor *func_00221644();
s32 func_0020BA94();
s32 func_0032176C();
f32 func_0020BDBC();
}

static inline f32 distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    return __builtin_sqrtf(func_004748AC(d, d));
}
static inline bool held(s32 mask) { return (D_006496F8 & mask) != 0; }
/* matching device: returning the flag in a structure keeps the final byte mask. */
struct Flag { bool on; };
static inline Flag anyInput()
{
    Flag f;
    f.on = false;
    if (0.04f < func_004748AC(D_00649730.left, D_00649730.left)
        || 0.04f < func_004748AC(D_00649730.right, D_00649730.right)
        || held(0x200) || held(0x100) || held(0x40) || held(0x80))
        f.on = true;
    return f;
}
static inline s32 playerActive(Actor *actor)
{
    if (actor) {
        static const char key[16] __attribute__((aligned(16))) = "main_player";
        Component *part = actor->find(*(const s128 *)key);
        if (part)
            return (u8)part->value();
    }
    return 0;
}

extern "C" void func_005F1378(Self *self)
{
    switch (self->state) {
    case 1: {
        self->pressed = false;
        f32 now = func_0037EFCC(self->model);
        f32 end = func_0037F008(self->model) - 0.5333333015f;
        if (now >= end) {
            f32 zero = 0.0f;
            func_0037F0C0(self->model, end, zero);
            self->openTime = zero;
            self->state = 3;
        }
        break;
    }
    case 3:
        if (distance(func_0037A948(), self->home) < D_006999E4) {
            self->state = 14;
            Name name = {"COM3_NSYS_Keitai_Kaihei"};
            self->pressed = false;
            func_0036252C(&name, self->pos, 64, 64, 0, 0, 0, 1.0f);
            func_0037F0C0(self->model, func_0037EFCC(self->model), 1.0f);
        }
        break;
    case 14:
        self->watching = true;
        if (func_0037F044(self->model))
            self->state = 15;
        break;
    case 15:
        self->state = 16;
        self->idleTime = 0;
        self->lastPlayer = func_0037A948();
        self->stillFrames = 0;
    case 16: {
        self->watching = true;
        s32 idle = 1;
        Actor *player = func_00221644();
        if (player) {
            Component *part = player->find(D_0071A2D0);
            if (part)
                idle = part->value() == 14;
            if (func_0020BA94() == func_0032176C())
                idle = 0;
            if (func_0020BDBC() != 0.0f)
                idle = 0;
            if (anyInput().on)
                idle = 0;
            if (playerActive(func_00221644()))
                idle = 0;
        } else {
            idle = 0;
        }
        if (idle == 1)
            self->stillFrames++;
        else
            self->stillFrames = 0;
        s32 still = 0;
        if (distance(func_0037A948(), self->lastPlayer) < 0.1f)
            still = 1;
        self->lastPlayer = func_0037A948();
        if (idle) {
            if (still && !self->calling)
                self->idleTime += D_00635488;
            else
                self->idleTime = 0;
        } else {
            self->idleTime = 0;
        }
        if ((self->idleTime > D_006999E8 && self->stillFrames >= 16) || self->pressed) {
            if (self->pressed) {
                /* matching device: read the frame time as a variable, so the reset stays behind it. */
                self->turn = *(f32 *)&D_00635488 * self->turnRate * -55.0f;
                self->turnTime = 0;
            }
            self->state = 5;
        } else if (distance(func_0037A948(), self->home) > D_006999E4) {
            self->state = 8;
        }
        break;
    }
    case 8:
        func_0037F0C0(self->model, func_0037EFCC(self->model), -1.0f);
        self->state = 9;
    case 9: {
        f32 end = func_0037F008(self->model) - 0.5333333015f;
        if (func_0037EFCC(self->model) <= end) {
            NameAgain name = {"COM3_NSYS_Keitai_Kaihei"};
            func_0036252C((const Name *)&name, self->pos, 64, 64, 0, 0, 0, 1.0f);
            func_0037F0C0(self->model, end, 0.0f);
            self->state = 3;
        }
        break;
    }
    case 5:
        self->pressed = false;
        self->callTime = 0;
        self->calling = true;
        self->state = 6;
        break;
    case 6:
        self->pressed = false;
        self->callTime += D_00635488;
        if (self->callTime > D_006999E0) {
            Name name = {"COM3_NSYS_Call2"};
            func_0036252C(&name, self->pos, 64, 64, 0, 0, 0, 1.0f);
            self->state = 7;
            func_00371424(func_002716BC(), self->message, 1);
            func_005F193C(self);
            func_00207F90(self->path);
            self->called = true;
        }
        break;
    case 7:
        if (!self->speaker->busy)
            self->state = 15;
        break;
    }
}

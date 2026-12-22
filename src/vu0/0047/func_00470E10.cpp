/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, (v4sf)v); }

/* Inferred from paired position, time, target and velocity stores. */
struct Motion {
    u128 pos;
    f32 time;
    u128 target;
    u128 velocity;
};

/* The attack record built by func_00105998. */
struct Attack { u128 q[5]; };

struct Trail {
    u8 pad00[4];
    bool hit;
    u8 pad05[0x89B];
};

/* Effect parts of the model; the names are their offsets. */
struct Effects {
    u8 pad000[0x540];
    u8 e540[0xE0], e620[0x1C0], e7E0[0xA80], e1260[0x250], e14B0[0x80], e1530[0x80], e15B0[0x80], e1630[0x80],
        e16B0[0xE00], e24B0[0x80], e2530[0x80], e25B0[0x180], e2730[0x80];
};

/* Layout inferred from the state dispatch, the dash motion and the attack records. */
struct Actor {
    u8 pad00[0x60];
    s32 step;
    u8 pad64[8];
    f32 timer;
    u8 pad70[4];
    s32 field74;
    bool disabled;
    u8 pad79[3];
    f32 field7C;
    u8 pad80[0x60];
    void *model;
    u8 padE4[0xC];
    u128 position, direction;
    u8 pad110[0x91];
    bool vulnerable;
    u8 pad1A2[0x3D6];
    f32 dashLength;
    u8 pad57C[8];
    s32 field584;
    u8 pad588[5];
    bool field58D;
    u8 pad58E[0x62];
    Effects *effects;
    u8 pad5F4[0x15C];
    Motion motion;
    u8 pad790[0x54];
    f32 fadeValue, fadeTime, fadeTarget, fadeRate;
    u8 pad7F4[0x2EC];
    Trail trail;
    u8 part[0x24];
    bool field13A4, field13A5;
    u8 pad13A6[0x5A];
    bool hitShown;
    s32 combo, hits;
    s64 serial;
    char animation[32];

    s32 activeStep() const
    {
        s32 value = -1;
        if (!disabled && !(timer > 0.0f))
            value = step;
        return value;
    }
    void fadeTo(f32 target, f32 time)
    {
        fadeTarget = target;
        fadeTime = time;
        fadeRate = (target - fadeValue) / time;
    }
    void fadeOut(f32 time)
    {
        fadeTarget = 0.0f;
        fadeTime = time;
        fadeRate = -fadeValue / time;
    }
};

struct Player {
    u8 pad00[0x30];
    u128 position;
};

extern "C" {
extern s64 D_006A2F28;
extern const char D_006BE6B8[], D_006BE6E0[], D_006BE7C0[], D_006BE7E8[], D_006BF400[], D_006BF410[], D_006BF418[],
    D_006BF428[];
int sprintf(char *, const char *, ...);
void func_001043E8(Actor *, s32, s32);
void func_00104434(Actor *, s32);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
Attack func_00105998(const char *, u128, u128, s64);
u128 func_001063BC(u128);
u128 func_0010694C(u128, u128, f32);
void *func_00107118(s32, void *, void *, void *, s32, s32);
void func_00108C44(Trail *, u128, Actor *, Attack, f32);
void func_0010A16C(const char *, s32, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010D080(void *, u128);
bool func_0010E7F0(void *, s32);
void func_0010EFE0(void *, const char *);
void func_00112CC4();
Player *func_00221644();
s32 func_0047439C(Actor *, s32);
}

static inline s64 nextSerial() { return D_006A2F28++; }

/* matching device: an inline with parameters sets the zero arguments in the original order. */
static inline void startFaded(s32 id, void *first, void *second, void *third, f32 time)
{
    func_0010CD64(func_00107118(id, first, second, third, 0, 0), time);
}

extern "C" void func_00470E10(Actor *p)
{
    switch (p->activeStep()) {
    case 0:
        p->field58D = true;
        p->field584 = 0;
        p->hitShown = false;
        func_0010EFE0(p->model, D_006BE6E0);
        func_00104470(p, 1);
        p->disabled = true;
        p->field74 = 0;
        p->combo = 0;
        p->hitShown = false;
        p->hits = 0;
        func_0010CD14(p->effects->e540);
        func_0010CD14(p->effects->e620);
        p->fadeTo(4.0f, 2.0f);
        func_0010A16C(D_006BF400, 1, 0.4f);
        func_0010CD64(p->effects->e2730, 0.7f);
        p->field7C = 1.0f;
        p->serial = nextSerial();
        func_0010A73C(p->part, 0);
        func_0010A744(p->part, 0);
        p->field13A4 = false;
        p->field13A5 = false;
        break;
    case 1: {
        sprintf(p->animation, D_006BF410, p->combo + 2);
        p->hits++;
        p->combo++;
        if (p->combo == 6)
            p->combo = 0;
        func_0010EFE0(p->model, p->animation);
        p->motion.pos = p->position;
        p->motion.time = 0.1f;
        u128 target = Add(p->position, Scale(p->direction, p->dashLength));
        p->motion.target = target;
        p->motion.velocity = Scale(Sub(target, p->motion.pos), 1.0f / 0.1f);
        func_00104470(p, 1);
        func_0010CD14(p->effects->e24B0);
        startFaded(0, p->effects->e14B0, p->effects->e1530, p->effects->e15B0, 1.0f);
        break;
    }
    case 2: {
        p->position = p->motion.pos;
        if (func_001044B8(p, 1) >= 0.1f)
            func_00104470(p, 1);
        if (p->trail.hit && !p->hitShown) {
            p->hitShown = true;
            func_0010D080(p->effects->e7E0, Add(func_00221644()->position, Pack(0.0f, 15.0f, 0.0f, 0.0f)));
            func_0010CD14(p->effects->e7E0);
            func_0010CD14(p->effects->e1260);
        }
        u128 at = Add(Add(p->position, Pack(0.0f, 15.0f, 0.0f, 0.0f)), Scale(p->direction, 5.0f));
        Attack attack = func_00105998(D_006BF418, p->direction, p->position, p->serial);
        func_00108C44(&p->trail, at, p, attack, 15.0f);
        break;
    }
    case 3:
        p->direction = func_0010694C(p->direction, func_001063BC(p->position), 0.05f);
        if (func_0010E7F0(p->model, 0)) {
            func_00104470(p, 1);
            if (p->hits >= 6)
                func_00104434(p, 5);
        }
        if (p->trail.hit)
            p->hitShown = true;
        break;
    case 4:
        func_00104434(p, 1);
        break;
    case 5: {
        func_0010A73C(p->part, 1);
        func_0010A744(p->part, 1);
        p->field13A4 = false;
        p->field13A5 = false;
        func_0010CD14(p->effects->e1630);
        func_0010CD64(p->effects->e2530, 0.2f);
        bool odd = p->combo & 1;
        func_0010EFE0(p->model, odd ? D_006BE7C0 : D_006BE7E8);
        func_00104470(p, 1);
        p->timer = 0.2f;
        break;
    }
    case 6: {
        u128 offset = Pack(0.0f, 15.0f, 0.0f, 0.0f);
        u128 at = Add(p->position, offset);
        Attack attack = func_00105998(D_006BF428, p->direction, p->position, p->serial);
        func_00108C44(&p->trail, at, p, attack, 20.0f);
        if (func_001044B8(p, 1) >= 1.5f)
            p->vulnerable = true;
        if (func_001044B8(p, 1) > 2.0f) {
            func_0010CD9C(p->effects->e540);
            func_0010CD9C(p->effects->e620);
            p->fadeOut(2.0f);
            func_00104470(p, 1);
        }
        if (p->trail.hit && !p->hitShown) {
            p->hitShown = true;
            func_0010D080(p->effects->e7E0, Add(func_00221644()->position, offset));
            func_0010CD14(p->effects->e7E0);
        }
        break;
    }
    case 7:
        if (func_0010E7F0(p->model, 0)) {
            p->field584 = 0;
            func_00104470(p, 1);
        }
        break;
    case 8:
        func_0010CD14(p->effects->e16B0);
        func_0010CD14(p->effects->e25B0);
        p->vulnerable = true;
        func_0010EFE0(p->model, D_006BE6B8);
        func_00104470(p, 1);
        p->disabled = true;
        p->field74 = 0;
        break;
    case 9:
        p->vulnerable = false;
        func_00104470(p, 1);
        break;
    case 10:
        func_00112CC4();
        func_001043E8(p, func_0047439C(p, 0), 1);
        break;
    }
}

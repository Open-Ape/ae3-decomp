/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack two scalar lanes. */
static inline u128 pair(f32 hi, f32 lo)
{
    u128 t;
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(hi), "r"(lo));
    return t;
}
static inline u128 vec(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = pair(y, x);
    u128 zw = pair(w, z);
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}
static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 mul(u128 a, f32 s) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)a, s, (v4sf)a); }

/* Layout and field names inferred from the accesses and calls below. */
struct Effect { u8 bytes[0x50] __attribute__((aligned(16))); };
struct Node { u8 pad[0x30]; u128 position; };
struct Model { u8 bytes[0x3000]; };
struct Emitter { u8 pad0[4]; u8 active; };
struct Blend {
    f32 value, duration, target, rate;
};
struct Self {
    u8 pad00[0x58];
    s32 state;
    u8 pad5C[4];
    s32 phase;
    u8 pad64[8];
    f32 delay;
    u8 pad70[4];
    const char *next;
    u8 done;
    u8 pad79[0x67];
    void *anim;
    u8 padE4[12];
    u128 position;
    u128 forward;
    u8 pad110[16];
    f32 dt;
    u8 pad124[0x458];
    f32 speed;
    u8 pad580[13];
    u8 flag58D;
    u8 pad58E[0x62];
    Model *model;
    u8 pad5F4[0x15C];
    u128 start;
    f32 duration;
    u8 pad764[12];
    u128 target;
    u128 velocity;
    u8 pad790[0x54];
    Blend blend;
    u8 pad7F4[0x2EC];
    Emitter emitter;
    u8 padAE5[0x89B];
    u8 trail[0x24];
    u8 on;
    u8 visible;
    u8 pad13A6[0x5A];
    u8 fired;
    u8 pad1401[15];
    s64 owner;
};
extern "C" {
/* matching device: the last argument is a full word here; the definition takes a byte. */
void func_001043E8(Self *, s32, s32);
void func_00104434(Self *, s32);
void func_00104470(Self *, s32);
f32 func_001044B8(Self *, s32);
Effect *func_00105998(Effect *, const char *, u128, u128, s64);
u128 func_001063BC(u128);
u128 func_0010694C(u128, u128, f32);
void *func_00107118(s32, void *, void *, void *, s32, s32);
/* matching device: the effect record is passed by address here; the definition takes it by value. */
void func_00108C44(Emitter *, u128, Self *, Effect *, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010D080(void *, u128);
/* matching device: null is passed as a word here; the definition takes a name and returns a bool. */
s32 func_0010E7F0(void *, s32);
void func_0010EFE0(void *, const char *);
s32 func_00112CC4();
Node *func_00221644();
/* matching device: null is passed as a word here; the definition takes a name. */
s32 func_0047439C(Self *, s32);
extern const char D_006BE938[], D_006BE958[], D_006BE978[], D_006BF418[];
extern s8 D_0072C6F8, D_0072C700;
extern u128 D_007714A0, D_007714B0;
void func_004719DC(Self *self);
}

static inline void emit(Self *self, u128 where, f32 radius)
{
    Effect effect;
    func_00105998(&effect, D_006BF418, self->forward, self->position, self->owner);
    func_00108C44(&self->emitter, where, self, &effect, radius);
}
static inline void flash(Self *self)
{
    if (self->emitter.active) {
        if (!self->fired) {
            self->fired = 1;
            func_0010D080(self->model->bytes + 0x7E0, add(func_00221644()->position, vec(0.0f, 15.0f, 0.0f, 0.0f)));
            func_0010CD14(self->model->bytes + 0x7E0);
        }
    }
}
static inline void choose(Self *self)
{
    s32 next;
    s32 i = 0;
    do {
        next = func_0047439C(self, 0);
        i++;
        if (next != self->state) break;
    } while (i < 5);
    self->on = 0;
    self->visible = 0;
    func_001043E8(self, next, 1);
}

void func_004719DC(Self *self)
{
    if (!D_0072C6F8) D_0072C6F8 = 1;
    if (!D_0072C700) D_0072C700 = 1;
    s32 phase = -1;
    if (!self->done && !(self->delay > 0.0f)) phase = self->phase;
    switch (phase) {
    case 0: {
        D_007714A0 = self->position;
        self->flag58D = 1;
        if (func_00112CC4() != 2) func_0010EFE0(self->anim, D_006BE938);
        else func_0010EFE0(self->anim, D_006BE978);
        func_00104470(self, 1);
        self->start = self->position;
        self->duration = 0.0f;
        self->delay = 0.4f;
        func_0010CD64(self->model->bytes + 0x540, 0.2f);
        func_0010CD64(self->model->bytes + 0x620, 0.2f);
        func_0010CD64(self->model->bytes + 0x2430, 0.4f);
        func_0010CD64(self->model->bytes + 0x2430, 1.4f);
        func_0010CD64(self->model->bytes + 0x24B0, 1.4f);
        Model *m = self->model;
        func_0010CD14(func_00107118(0, m->bytes + 0x12B0, m->bytes + 0x1330, m->bytes + 0x13B0, 0, 0));
        self->fired = 0;
        self->blend.target = 4.0f;
        self->blend.duration = 2.0f;
        self->blend.rate = (4.0f - self->blend.value) / self->blend.duration;
        func_0010A73C(self->trail, 0);
        func_0010A744(self->trail, 0);
        self->on = 0;
        self->visible = 1;
        break;
    }
    case 1:
        self->forward = func_0010694C(self->forward, func_001063BC(self->position), 0.05f);
        if (func_001044B8(self, 1) >= 1.0f) func_00104470(self, 1);
        break;
    case 2: {
        if (func_001044B8(self, 1) == 0.0f) {
            u128 target = add(self->position, mul(self->forward, self->speed));
            self->duration = 0.15f;
            self->target = target;
            self->velocity = mul(sub(target, self->start), 6.666666030883789f);
        }
        self->position = self->start;
        u128 up = vec(0.0f, 5.0f, 0.0f, 0.0f);
        emit(self, add(add(self->position, up), mul(self->forward, 20.0f)), 8.0f);
        emit(self, add(add(self->position, up), mul(self->forward, 30.0f)), 8.0f);
        if (func_001044B8(self, 1) >= 0.15f) func_00104470(self, 1);
        flash(self);
        break;
    }
    case 3: {
        /* matching device: the reach is set before the first call, which fixes its register. */
        f32 len = 20.0f;
        if (func_001044B8(self, 1) == 0.0f) {
            u128 target = add(self->position, mul(mul(self->forward, self->speed), 0.25f));
            self->position = self->start;
            self->duration = 0.15f;
            self->target = target;
            self->velocity = mul(sub(target, self->start), 6.666666030883789f);
        }
        u128 up = vec(0.0f, 5.0f, 0.0f, 0.0f);
        emit(self, add(add(self->position, up), mul(self->forward, len)), 8.0f);
        emit(self, add(add(self->position, up), mul(self->forward, 30.0f)), 8.0f);
        if (func_001044B8(self, 1) >= 0.15f) {
            if (func_00112CC4() != 2) {
                func_0010EFE0(self->anim, D_006BE958);
                func_00104470(self, 1);
            } else
                func_00104434(self, 6);
        }
        flash(self);
        break;
    }
    case 4:
        func_0010CD9C(self->model->bytes + 0x540);
        func_0010CD9C(self->model->bytes + 0x620);
        self->blend.target = 0.0f;
        self->blend.duration = 2.0f;
        self->blend.rate = -self->blend.value / self->blend.duration;
        func_00104470(self, 1);
        self->done = 1;
        self->next = D_006BE958;
        break;
    case 5:
        choose(self);
        break;
    case 6:
        func_0010CD9C(self->model->bytes + 0x540);
        func_0010CD9C(self->model->bytes + 0x620);
        self->blend.target = 0.0f;
        self->blend.duration = 2.0f;
        self->blend.rate = -self->blend.value / self->blend.duration;
        func_00104470(self, 1);
        D_007714B0 = mul(sub(D_007714A0, self->position), 3.0f);
        break;
    case 7:
        self->position = add(self->position, mul(D_007714B0, self->dt));
        if (func_0010E7F0(self->anim, 0)) choose(self);
        break;
    }
}

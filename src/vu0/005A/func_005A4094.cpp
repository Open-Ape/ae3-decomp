/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Curve)(f32);

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; Curve curve; s32 pad; s128 value, start, end; };
struct ScalarTrack { f32 time, duration; Curve curve; f32 value, start, end; };
struct Model { u8 pad0[8]; void *motion; };
struct Shape { u8 pad0[4]; Model *model; };
struct Actor {
    u8 pad0[4];
    void *owner;
    u8 pad8[0x20 - 8];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0x1A0 - 0x60];
    VectorTrack color;
    ScalarTrack scale;
    u8 pad1F8[0x2E4 - 0x1F8];
    Shape *shape;
    u8 pad2E8[0x3D0 - 0x2E8];
    u8 sound[0x470 - 0x3D0];
    s32 flags;
    u8 pad474[2];
    bool held, shown;
    u8 pad478[0x48C - 0x478];
    s32 state;
};
struct Self {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[0x38 - 0x24];
    s32 shake, effect, appear, finish;
};
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Name { s128 text[3]; };
struct Blend { f32 start, end, rate; };
struct Key { s128 text[2]; };

extern "C" {
extern const char D_0070FC98[], D_0070FCB0[], D_0070FCC8[], D_0070FCE0[], D_0070FCE8[];
extern u8 D_00698E48[];
void *func_00165518(void *, Key *, s128, s128);
void func_00168838(f32, f32);
void func_00168968(f32, f32, f32);
void func_00168AD8(f32, f32);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00246370();
void func_002464B0(void *, s32, f32, f32);
void func_0031ADC4(Blend *, f32, f32);
/* matching device: the definition names the result by its own class; only the pointer is used here. */
Node *func_0031AF8C(void *, Name *, s32, f32);
/* matching device: the definition takes a byte; the caller passes a word. */
void func_00323938(void *, s32);
f32 func_003317FC(f32);
/* matching device: the definition takes a vector and a word; the caller passes a quadword and the curve enum. */
void func_003319A4(VectorTrack *, s128, Curve, f32);
void func_0033A980(Model *, s32);
/* matching device: the definition returns a pointer and takes a byte; the result is only a word here. */
s32 func_0033E930(Actor *, s32, f32, f32);
void *func_00344DA0(Actor *);
void func_0034884C(void *, f32);
/* matching device: the definition returns nothing; this caller treats the result as a word. */
s32 func_003497A8(void *, s32);
void func_00349B2C(void *, const char *);
/* matching device: the definition uses plain words for the first two arguments. */
void func_00350F54(Name *, const char *, Blend *);
void Octaword_fromText(Key *, const char *);
s32 func_0036F508(void *, s32, s32);
}

static inline s128 WithY(s128 v, f32 y)
{
    s128 low;
    /* matching device: interleave the new Y with the original X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}
/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 Add(s128 a, s128 b)
{
    Vec r = __builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
    return (s128)r;
}
/* matching device: keep the scalar minimum of two constants. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline void StartScale(Actor *actor, f32 from, f32 to, f32 duration, Curve curve)
{
    actor->scale.value = from;
    actor->scale.time = 0.0f;
    actor->scale.end = to;
    actor->scale.duration = duration;
    actor->scale.start = actor->scale.value;
    actor->scale.time = least(actor->scale.time, duration);
    actor->scale.curve = curve;
}

extern "C" s32 func_005A4094(Self *self)
{
    Actor *actor = self->actor;
    if (--self->shake == 0) {
        func_00168AD8(1.0f, 0.7f);
        func_00349B2C(actor->sound, D_0070FC98);
        func_00168838(0.5f, 0.5f);
    }
    if (--self->effect == 0) {
        u16 handle[2];
        Key key;
        /* matching device: the unit value is loaded before the effect name is built. */
        f32 one = 1.0f;
        s128 position = WithY(actor->position, actor->height);
        Octaword_fromText(&key, D_0070FCB0);
        s128 offset = m2c_ee_vec4_bits(0.0f, 14.0f, 0.0f, 0.0f);
        s128 color = packLowFirst(one, one, one, 0.0f);
        s128 point = Add(position, offset);
        func_00165518(handle, &key, point, color);
        void *sound = actor->sound;
        func_00349B2C(sound, D_0070FCC8);
        func_0034884C(sound, 2.0f);
    }
    if (--self->appear == 0) {
        s32 on = 1;
        Model *model = actor->shape->model;
        func_0033A980(model, 11);
        void *motion = model->motion;
        func_002464B0(motion, func_00246370(), 1.0f, 1.0f);
        actor->shown = on;
        Name name;
        Blend blend;
        func_0031ADC4(&blend, 1.0f, 6.0f);
        func_00350F54(&name, D_0070FCE0, &blend);
        func_0031AF8C(func_00344DA0(actor), &name, 0, 0.5f)->part->enabled = on;
        actor->color.value = packLowFirst(0.05f, 1.0f, 0.05f, 0.0f);
        func_003319A4(&actor->color, packLowFirst(1.0f, 1.0f, 1.0f, 0.0f), func_003317FC, 0.27f);
        StartScale(actor, 4.0f, 1.0f, 0.4f, func_003317FC);
        func_00349B2C(actor->sound, D_0070FCE8);
        func_00323938(actor->owner, 1);
        func_00168968(0.4f, 3.0f, 3.0f);
    }
    if (--self->finish == 0) {
        actor->state &= ~0x20;
        func_00168838(0.5f, 0.2f);
        func_0020C0F8(0.7f, 1.0f, 0.9f, 0.0f);
        func_0033A980(actor->shape->model, -1);
        actor->held = false;
        if (!(actor->flags & 0x20))
            func_003497A8(actor->sound, func_0036F508(D_00698E48, 0, 10) >= 5);
        return func_0033E930(actor, 1, 0.0f, 24.0f);
    }
    return 0;
}

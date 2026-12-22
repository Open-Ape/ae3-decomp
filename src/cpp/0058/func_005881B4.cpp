#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* Inferred from the animation, spark and sound calls. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Animation { Name name; s128 extra; };
struct Settings { u8 pad[0x40]; s32 active; };
struct Track { u8 pad[0x140]; Settings *settings; };
struct Item { u8 pad[8]; void *target; };
struct Link { u8 pad[4]; Item *item; };
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x284];
    Link *link;
    u8 pad2E8[0xE8];
    Body *sound;
};
struct Event;
struct Methods { u8 pad[4]; void (*reset)(Event *); };
struct Event { Methods *vt; s32 value; };
struct Owner { u8 pad[0x50]; Event event; };
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[8];
    Owner *owner;
    u8 pad30[8];
    s32 count;
    u8 pad3C[6];
    Handle handle;
    u64 serial;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the second word without converting the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

#ifdef VERSION_SCPS_15096
typedef f32 Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* The Japanese version draws its random numbers inline; this one is between 0 and 1. */
static inline f32 randomUnit()
{
    /* matching device: name the vector register; this folder is built without the VU0 option. */
    register Vec v asm("vf1");
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 randomBetween(f32 low, f32 high) { return randomUnit() * (high - low) + low; }
#endif

}

extern "C" {
extern const char D_0070AD28[], D_0070AA28[], D_0070AD38[], D_0070AD50[], D_0070AA10[], D_0070AD68[];
extern u32 D_00698E48;
extern u64 D_006A2F28;
s32 func_00350FA8(s32, s32);
void *func_00344DA0(void *);
Track *func_0031AF8C(void *, Animation *, s32, f32);
f32 func_0036F548(void *, f32, f32);
Name func_0035AB88(const char *);
void *func_00165518(void *, s128 *, s128, s128);
void func_0020C0F8(f32, f32, f32, f32);
void func_00168968(f32, f32, f32);
void func_00168AD8(f32, f32);
void func_00168838(f32, f32);
void func_003497A8(Body **, s32);
void func_00349BDC(s32, s32, s32);
void func_00349B50(Body **, const char *);
s32 func_00327934();
void func_002464B0(void *, s32, f32, f32);

void func_005881B4(Action *self, u8 start)
{
    Body *body = self->body;
    Animation anim;
    if (start) {
        func_00350FA8((s32)&anim, (s32)D_0070AD28);
        func_0031AF8C(func_00344DA0(body), &anim, 0, 1.0f)->settings->active = 1;
    }
#ifdef VERSION_SCPS_15096
    f32 scale = self->count ? randomBetween(1.3f, 1.8f) : 1.75f;
#else
    f32 scale = self->count ? func_0036F548(&D_00698E48, 1.3f, 1.8f) : 1.75f;
#endif
    Handle handle;
    /* matching device: take the address of the handle before the name is built. */
    Handle *out = &handle;
    Name name = func_0035AB88(D_0070AA28);
    s128 pos = setY(body->position, body->height);
    s128 xy = m2c_ee_ppacw_bits(scale, scale);
    s128 zw = m2c_ee_ppacw_bits(0.0f, scale);
    s128 size = m2c_ee_ppacw(zw, xy);
    func_00165518(out, &name.lo, pos, size);
    self->handle = handle;

    f32 strength;
    if (self->count == 0) {
        func_0020C0F8(-0.5f, 3.0f, 1.0f, 0.0f);
        strength = 3.0f;
        func_00168968(0.4f, 15.0f, 10.0f);
        func_00168AD8(0.8f, 0.4f);
        func_00168838(1.0f, 0.7f);
#ifdef VERSION_SCPS_15096
        func_003497A8(&body->sound, 46);
#else
        func_003497A8(&body->sound, 47);
#endif
        func_00349BDC((s32)&body->sound, (s32)D_0070AD38, 0);
        func_00349B50(&body->sound, D_0070AD50);
    } else {
        strength = 1.0f;
        func_0020C0F8(0.2f, 3.0f, 0.7f, 0.0f);
        func_00168AD8(0.4f, 0.1f);
        func_00168838(0.75f, 0.5f);
#ifdef VERSION_SCPS_15096
        const char *sound = randomUnit() * 2.0f != 0.0f ? D_0070AA10 : D_0070AD68;
#else
        const char *sound = func_0036F548(&D_00698E48, 0.0f, 2.0f) != 0.0f ? D_0070AA10 : D_0070AD68;
#endif
        func_00349B50(&body->sound, sound);
    }
    void *target = body->link->item->target;
    func_002464B0(target, func_00327934(), 1.0f, strength);
    u64 id = D_006A2F28++;
    self->serial = id;
    Owner *owner = self->owner;
    owner->event.value = 0;
    owner->event.vt->reset(&owner->event);
}
}

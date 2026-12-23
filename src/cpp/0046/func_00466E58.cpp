#include "common.h"
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };
struct Handle { u8 id[4]; };

/* Inferred from the state checks, effect handle and four child slots. */
struct Child { u8 gap[0x70]; f32 time; };
struct Owner {
    u8 gap[0x124];
    Child *first, *second, *third, *fourth;
    u8 gap134[0x1C];
    u8 effect[0x10];
};
struct Actor {
    u8 gap[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked, gap79[2], active;
    f32 duration;
    u8 gap80[0x60];
    u8 *model;
    u8 gapE4[12];
    s128 position, direction;
    u8 gap110[0x20];
    s128 velocity;
    u8 gap140[4];
    u8 visible;
    u8 gap145[0x404-0x145];
    Owner *owner;
    u8 gap408[0xF4];
    Handle handle;
    u8 gap500[0x2A74-0x500];
    f32 scale;
    s32 count;
    u8 gap2A7C[0x2D64-0x2A7C];
    u8 panel[0x10];
};

extern "C" {
void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104470(Actor *, s32);
void func_00108990(const char *, f32);
s32 boss_Cutin_create(const char *, u8, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010EFE0(u8 *, const char *);
s32 func_001651E4(Handle *);
void func_0016525C(Handle *, s32);
void *func_00165518(Handle *, Name *, s128, s128);
Name Octaword_fromText(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_00468528(void *);
void boss_ThrowObject_006A4900_construct(void *, s128, Actor *);
extern const char D_006BCC08[], D_006BCDD8[], D_006BCE40[], D_006BD2F8[], D_006BDCE8[], D_006BDCF0[];

void func_00466E58(Actor *p)
{
    u8 *base = (u8 *)p;
    s128 start = m2c_ee_vec4_bits(0.0f, 13.0f, -250.0f, 1.0f);
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0: {
        func_0010A744(p->panel, 1);
        func_0010A73C(p->panel, 1);
        p->scale = 1.0f;
        p->count = 0;
        func_00104470(p, 1);
        p->position = start;
        /* matching device: pack XY first and reuse the zero pair for the velocity. */
        s128 xy = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 1.0f);
        p->direction = m2c_ee_ppacw(zw, xy);
        p->velocity = m2c_ee_ppacw(xy, xy);
        func_0010EFE0(p->model, D_006BCDD8);
        if (!func_001651E4(&p->handle)) {
            /* matching device: keep the four-byte result below the two aligned names. */
            Handle h;
            Name name;
            Name original = Octaword_fromText(D_006BCC08);
            name = original;
            func_00165518(&h, &name, p->position, func_0044BD3C(0.5f, 0.5f, 0.5f, 0.0f));
            p->handle = h;
            func_0010CD14(base + 0x20C0);
        }
        p->active = 0;
        p->visible = 1;
        func_0010CD14(base + 0x20C0);
        func_0010CD14(base + 0x6C0);
        func_00108990(D_006BDCE8, 1.0f);
        p->delay = 1.5f;
        break;
    }
    case 1: {
        /* matching device: keep a shared zero in f20 through all four child resets. */
        register f32 zero asm("$f20") = 0.0f;
        asm("" : "+f"(zero));
        p->duration = 3.0f;
        boss_Cutin_create(D_006BDCF0, 1, 1.5f);
        func_0010CD64(base + 0x17C0, 1.6f);
        Owner *owner = p->owner;
        func_0010CD14(owner->effect);
        owner->first->time = zero;
        func_001043E8(owner->first, 1, 1);
        owner->second->time = zero;
        func_001043E8(owner->second, 1, 1);
        owner->third->time = zero;
        func_001043E8(owner->third, 1, 1);
        owner->fourth->time = zero;
        func_001043E8(owner->fourth, 1, 1);
        func_00104470(p, 1);
        p->delay = 2.5f;
        break;
    }
    case 2: {
        func_0010CD9C(base + 0x6C0);
        func_0010CD14(base + 0x1740);
        void *a = _Znwj(0x760);
        boss_ThrowObject_006A4900_construct(a, m2c_ee_vec4_bits(-50.0f, 100.0f, -200.0f, 0.0f), p);
        void *b = _Znwj(0x760);
        boss_ThrowObject_006A4900_construct(b, m2c_ee_vec4_bits(-20.0f, 100.0f, -200.0f, 0.0f), p);
        void *c = _Znwj(0x760);
        boss_ThrowObject_006A4900_construct(c, m2c_ee_vec4_bits(20.0f, 100.0f, -200.0f, 0.0f), p);
        void *d = _Znwj(0x760);
        boss_ThrowObject_006A4900_construct(d, m2c_ee_vec4_bits(50.0f, 100.0f, -200.0f, 0.0f), p);
        func_00104470(p, 1);
        p->delay = 0.5f;
        break;
    }
    case 3:
        func_00104470(p, 1);
        p->pending = 0;
        p->blocked = 1;
        break;
    case 4:
        if (func_001651E4(&p->handle)) {
            func_0016525C(&p->handle, 1);
            func_0010CD14(base + 0x2140);
        }
        p->active = 1;
        p->visible = 0;
        func_0010EFE0(p->model, D_006BCE40);
        func_00104470(p, 1);
        func_001043E8(p->owner, 5, 1);
        p->delay = 5.0f;
        break;
    case 5:
        func_00108990(D_006BD2F8, 2.0f);
        func_001043E8(p, func_00468528(p), 1);
        break;
    }
}
}

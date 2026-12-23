#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector addition. */
typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 part[2]; };
struct Matrix {
    s128 x, y, z, w;
};

/* Inferred from the state dispatch, the two model calls and the effect arguments. */
struct Actor {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 timer;
    u8 gap70[4];
    const char *key;
    u8 limit;
    u8 gap79[0x67];
    void *model;
    u8 gapE4[0xC];
    s128 position, direction;
    u8 gap110[0x14];
    void *other;
    s32 count;
    u8 gap12C[0x1D4];
    u8 first[0x1C0], second[0x200], third[0x80];
};

extern "C" {
extern const char D_006BFD78[], D_006BFD88[], D_006C08C0[], D_006BFB70[];
void func_0010EFE0(void *, const char *);
void func_0010CD14(void *);
void func_00104470(Actor *, s32);
void func_00104434(Actor *, s32);
void func_001043E8(Actor *, s32, u8);
s128 func_0044BD3C(f32, f32, f32, f32);
void Octaword_fromText(Name *, const char *);
void *BulletEntity_006AEAB8_create(Name *, const char *, s128, s128, Actor *);
void func_00441F40(Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 func_00468E24(Matrix *, s128);
}

static inline void rotate(Matrix &result, Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = func_0044BD3C(c, 0, -s, 0);
    s128 y = func_0044BD3C(0, 1, 0, 0);
    s128 z = func_0044BD3C(s, 0, c, 0);
    s128 w = func_0044BD3C(0, 0, 0, 1);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    result.x = m.x;
    result.y = m.y;
    result.z = m.z;
    result.w = m.w;
}

static inline void spawn(Actor *p, Name &name, s128 pos, const s128 &dir)
{
    Octaword_fromText(&name, D_006C08C0);
    BulletEntity_006AEAB8_create(&name, D_006C08C0, pos, dir, p);
}

extern "C" void func_0048097C(Actor *p)
{
    /* matching device: preserve the separate name slots and the shared matrix scratch space. */
    Name space0, first;
    Matrix a, b;
    Name space1, second, space2, third;
    s32 state = -1;
    if (!p->limit && !(p->timer > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        func_0010EFE0(p->model, D_006BFD78);
        func_0010EFE0(p->other, D_006BFD78);
        func_0010CD14(p->first);
        func_0010CD14(p->second);
        func_00104470(p, 1);
        p->timer = 2.0f;
        break;
    case 1: {
        /* matching device: spill the dispatch value across the effect calls. */
        register s32 r6 asm("s6");
        register s32 r7 asm("s7");
        asm volatile("" : "=r"(r6), "=r"(r7));
        s128 origin = p->position;
        s128 up = func_0044BD3C(0, 10, 0, 0);
        s128 pos = (s128)__builtin_mips5900_vadd(15, (Vec)origin, (Vec)up, (Vec)up);
        spawn(p, first, pos, p->direction);
        rotate(a, b, 0.2f);
        s128 dir = func_00468E24(&a, p->direction);
        spawn(p, second, pos, dir);
        rotate(b, a, -0.2f);
        dir = func_00468E24(&b, p->direction);
        spawn(p, third, pos, dir);
        func_0010CD14(p->third);
        func_00104470(p, 1);
        p->key = D_006BFB70;
        p->limit = state;
        break;
    }
    case 2:
        if (--p->count > 0)
            func_00104434(p, 0);
        else {
            func_0010EFE0(p->model, D_006BFD88);
            func_0010EFE0(p->other, D_006BFD88);
            func_001043E8(p, 3, 1);
        }
        break;
    }
}

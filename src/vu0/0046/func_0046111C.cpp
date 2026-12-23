/* matching device: -mvu0-use-vf1-vf31 enables the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4sf MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 SetY(s128 v, f32 y)
{
    v4si low;
    /* matching device: interleave the new y with the low half. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)low);
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
    operator f32() const;
};

struct Vec4 {
    s128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

struct Name { s128 first, second; };

struct Part { u8 pad[0x30]; u8 active; };

/* Field names inferred from the update order. */
struct Obj {
    u8 pad0[0x60];
    s32 state;
    u8 pad64[8];
    f32 wait;
    u8 pad70[8];
    u8 done;
    u8 pad79[0x63];
    Part *part;
    u8 padE0[0x10];
    Vec4 pos;
    u8 pad100[0x20];
    f32 step;
    u8 pad124[0x3C];
    f32 scale;
    u8 pad164[0xC];
    s128 ground;
    u8 pad180[4];
    f32 speed, gravity;
    u8 pad18C[0x24];
    u8 fall[0x160];
    u8 start[0x80];
    u8 land[0xE0];

    s32 State() const
    {
        s32 s = -1;
        if (!done && !(wait > 0.0f))
            s = state;
        return s;
    }
};

extern "C" {
extern const char D_006BC460[], D_006BC9D0[];
s128 func_0044BD80(s128, s32, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0010CD14(void *);
void func_00104470(void *, s32);
void Entity_kill(Obj *);
Name Octaword_fromText(const char *);
void ExploadeEntity_create(const Name *, const char *, s128, s128, Obj *);
void func_0020C0F8(f32, f32, f32, f32);
}

inline ElemRef::operator f32() const
{
    s128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

static inline f32 Max(f32 a, f32 b) { return a >? b; }

extern "C" void func_0046111C(Obj *p)
{
    switch (p->State()) {
    case 0: {
        func_0010CD14(p->start);
        v4sf rise = MakeVec4(0.0f, 200.0f, 0.0f, 0.0f);
        p->pos.q = (s128)__builtin_mips5900_vadd(15, rise, (v4sf)p->pos.q, rise);
#ifndef VERSION_SCPS_15096
        p->part->active = 1;
#endif
        func_0010CD14(p->fall);
        p->gravity = p->speed = -120.0f;
        func_00104470(p, 1);
        p->ground = SetY(p->pos.q, 14.3f);
        break;
    }
    case 1:
        p->speed += p->gravity * p->step;
        p->pos[1] = p->pos[1] + p->speed * p->step;
        p->scale = Max(0.5f, p->scale - p->step * 0.5f);
        if (p->pos[1] <= 24.3f) {
            Entity_kill(p);
            s128 up = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
            v4sf rise = MakeVec4(0.0f, 10.0f, 0.0f, 0.0f);
            v4sf base = (v4sf)p->pos.q;
            s128 pos = (s128)__builtin_mips5900_vsub(15, base, rise, base);
            /* matching device: two unused vectors fill the frame below the name. */
            Vec4 unused[2];
            Name name = Octaword_fromText(D_006BC460);
            ExploadeEntity_create(&name, D_006BC9D0, pos, up, p);
            func_0020C0F8(0.5f, 5.0f, 0.5f, 0.0f);
            func_0010CD14(p->land);
        }
        break;
    case 2:
        break;
    }
}

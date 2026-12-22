/* matching device: -mvu0-use-vf1-vf31 enables the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* The same vector for a caller that needs the high pair finished first. */
static inline s128 MakeVec4Late(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: hold the last pack until the high pair is done. */
    __asm__("" : "+r"(zw));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Matrix { v4sf row[4]; };

extern "C" s64 D_006A2F28;
static inline s64 NextSerial() { return D_006A2F28++; }

/* The five quadwords are the by-value argument of func_00108CD8. */
struct Effect {
    s128 direction, position;
    f32 strength;
    s128 kind;
    s64 serial;
    Effect(s128 d, f32 s, s128 k, s64 n)
    {
        direction = d;
        position = 0;
        strength = s;
        kind = k;
        serial = n;
    }
};

struct Labels { const char *v[6]; };

/* Field names inferred from the state dispatch and the curve reads. */
struct Meter { u8 pad[0x24]; f32 value; };
struct Link { u8 pad[0x124]; Meter *meter; u8 pad128[0x28]; f32 low, high; };
struct Target { u8 pad[0x130]; f32 distance; };

struct Obj {
    u8 pad0[0x58];
    s32 phase, lastPhase, state;
    u8 pad64[8];
    f32 wait;
    u8 pad70[8];
    u8 done;
    u8 pad79[0x67];
    void *model;
    u8 padE4[0x4C];
    Target *target;
    Link *link;
    u8 pad138[0x28];
    u8 *screen;
    u8 pad164[0x70C];
    u8 soundA[0xE0], soundB[0xE0];
    u8 padA30[0x1FF0];
    u8 effects[0x410];
    bool cleared[3];

    s32 State() const
    {
        s32 s = -1;
        if (!done && !(wait > 0.0f))
            s = state;
        return s;
    }
};

extern "C" {
extern const Labels D_006BC648;
extern const s128 D_006BC660, D_006BC670;
extern const f32 D_006BC680;
extern const char D_006BBC48[], D_006BBC58[];
extern s32 D_0072DDA8;
f32 func_0010B0D4(s32, s32);
s32 func_0010F894(void *);
Matrix func_00105710(s32, const char *);
void func_00108CD8(void *, s128, s128, Obj *, f32, Effect);
void func_0010CD14(void *);
void func_00104470(void *, s32);
void func_001043E8(void *, s32, s32);
s32 func_001057F4(void);
void func_0010B2AC(void *, const char *);
}

static inline bool AtLeast(f32 v, f32 limit) { return v >= limit; }

static inline s128 Below(v4sf v)
{
    v4sf drop = (v4sf)MakeVec4(0.0f, 200.0f, 0.0f, 0.0f);
    return (s128)__builtin_mips5900_vsub(15, v, drop, v);
}

extern "C" void func_0045E950(Obj *p)
{
    f32 value = func_0010B0D4(0, 6) * (1.0f / 30.0f);
    f32 limit = func_0010B0D4(0, 7) * (1.0f / 30.0f);
    switch (p->State()) {
    case 0:
        if (p->phase - 1 != p->lastPhase) {
            p->link->meter->value = value;
            f32 low = func_0010B0D4(0, 6) * (1.0f / 30.0f);
            f32 high = func_0010B0D4(0, 7);
            p->link->low = low;
            p->link->high = (high - 1.0f) * (1.0f / 30.0f);
            func_0010CD14(p->soundA);
            func_0010CD14(p->soundB);
        }
        func_00104470(p, 1);
        p->cleared[0] = false;
        p->cleared[1] = false;
        p->cleared[2] = false;
        D_0072DDA8 = 4;
        break;
    case 1:
        if (AtLeast(p->target->distance, 50.0f)) {
            Labels labels = D_006BC648;
            p->link->high = p->link->low = D_006BC680;
            u8 *screen = p->screen;
            func_0010B2AC(screen + 0x12C, func_001057F4() ? labels.v[4] : labels.v[5]);
            func_00104470(p, 1);
        }
        break;
    case 2:
        if (p->link->meter->value >= limit)
            func_001043E8(p, 9, 1);
        break;
    }
    Matrix left = func_00105710(func_0010F894(p->model), D_006BBC48);
    Matrix right = func_00105710(func_0010F894(p->model), D_006BBC58);
    {
        s128 from = (s128)left.row[3];
        s128 to = Below((v4sf)from);
        func_00108CD8(p->effects, from, to, p, 20.0f, Effect(MakeVec4Late(0.0f, 1.0f, 0.0f, 0.0f), 20.0f, D_006BC660, NextSerial()));
    }
    {
        s128 from = (s128)right.row[3];
        s128 to = Below((v4sf)from);
        func_00108CD8(p->effects, from, to, p, 20.0f, Effect(MakeVec4Late(0.0f, 1.0f, 0.0f, 0.0f), 20.0f, D_006BC670, NextSerial()));
    }
}

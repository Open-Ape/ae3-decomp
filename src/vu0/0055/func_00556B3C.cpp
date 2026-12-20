#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { u128 lo, hi; };
struct Settings { u8 pad[0x20]; Name name; };
struct Model { u8 pad[0x40]; u128 pos; Vec dir; };
struct Owner {
    u8 pad[0x10];
    Settings *settings;
    Model *model;
    u8 pad18[0x18];
    void *map;
};
struct Action {
    void *vt;
    Owner *owner;
    u8 pad[8];
    Vec start, end;
    f32 elapsed, duration;
};
struct Result { Vec point; void *object; };

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec setY(Vec v, f32 y)
{
    Words low;
    /* matching device: pair Y with the original X without widening the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

extern "C" {
extern f32 D_00635488;
s32 func_003176AC(void *);
s32 func_00276B68(Model *, Name *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
void func_00277118(void *, u32, f32);
s128 func_004C1B3C(void *, s128, s128, void **);
u128 func_0047DACC(u128, f32);
Words func_00312E68(Result *, Words);
void func_00276234(void *, s128 *);

s32 func_00556B3C(Action *p, s32 flags)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    if (bool((flags >> 1) & 1))
        return 1;
    if (p->elapsed < 0.0f) {
        if (!func_003176AC(owner))
            return 2;
        if (func_00276B68(model, &owner->settings->name, 0, 0, 0.0f))
            func_002767F4(model);
        p->duration = func_002773D4(model, 0, 0) * 0.57142854f;
        func_00277118(model, 0, 1.75f);
        p->elapsed = 0.0f;
        p->start = (Vec)model->pos;
        void *map = owner->map;
        f32 distance = (p->duration * 0.5f) / D_00635488;
        Vec offset = __builtin_mips5900_vmulf(15, model->dir, distance, model->dir);
        p->end = __builtin_mips5900_vadd(15, p->start, offset, p->start);
        if (map) {
            p->end = (Vec)func_004C1B3C(map, (s128)p->start, (s128)p->end, 0);
            p->end = setY(p->end, getY(p->start));
        }
    }
    p->elapsed += D_00635488;
    f32 t = p->elapsed / p->duration;
    Vec v = blend(p->start, p->end, t * (2.0f - t));
    Result result;
    s128 point = (s128)func_00312E68(&result, (Words)func_0047DACC((u128)v, getY((Vec)model->pos)));
    func_00276234(model, &point);
    return p->elapsed >= p->duration ? 2 : 0;
}
}

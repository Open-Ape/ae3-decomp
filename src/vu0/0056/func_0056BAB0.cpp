#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { u128 lo, hi; };
struct Settings { u8 pad[0x20]; Name name; };
struct Model { u8 pad[0x40]; u128 pos; Vec dir; };

struct Owner {
    u8 pad[0x14];
    Model *model;
    u8 pad18[0x18];
    void *map;
};
struct Action {
    void *vt;
    Owner *owner;
    Settings *settings;
    Vec start, end;
    void *hit;
    f32 elapsed;
};
struct Result { Vec point; void *object; };
struct Work {
    s128 handle;
    Name effect, name;
    Result result;
    s128 point;
};

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* matching device: inline the first flag test to narrow only the shifted bit. */
static inline bool cancelled(s32 flags)
{
    return flags & 1;
}

extern "C" {
extern f32 D_00635488;
s32 func_00276B68(Model *, Name *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
s128 func_004C1B3C(void *, s128, s128, void **);
u128 func_0047DACC(u128, f32);
Words func_00312E68(Result *, Words);
void func_00276234(void *, s128 *);

extern const Name D_007072B0, D_007072D0;
void *func_0030FFD0(Owner *, void *);
Vec func_0056BEC8(Action *, f32);
void *func_00165518(s128 *, Name *, s128, s128);
s32 func_00362178(const Name &);
f32 func_0036DBF4(f32);
void func_00276598(void *, f32);

s32 func_0056BAB0(Action *p, s32 flags)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    Work work;
    if (cancelled(flags) || bool((flags >> 1) & 1)) {
        if (p->hit)
            func_0030FFD0(owner, p->hit);
        return 1;
    }
    if (p->elapsed == 0.0f) {
        if (func_00276B68(model, &p->settings->name, 0, 0, 0.0f))
            func_002767F4(model);
        func_002773D4(model, 0, 0);
        p->elapsed = 0.0f;
        p->start = (Vec)model->pos;
        void *map = owner->map;
        if (map) {
            Vec end = func_0056BEC8(p, 20.0f);
            p->end = (Vec)func_004C1B3C(map, (s128)p->start, (s128)end, &p->hit);
        } else {
            p->end = p->start;
        }
        work.name = D_007072B0;
        work.effect = work.name;
        s128 scale = m2c_ee_vec4_bits(2.0f, 2.0f, 2.0f, 1.0f);
        func_00165518(&work.handle, &work.effect, (s128)p->start, scale);
        work.name = D_007072D0;
        func_00362178(work.name);
    }
    p->elapsed += D_00635488;
    f32 t = -func_0036DBF4((p->elapsed * 3.333333f + 1.0f) * 1.5707964f);
    func_00276598(model, t * 6.2831855f);
    Vec v = blend(p->start, p->end, t);
    u128 adjusted = func_0047DACC((u128)v, getY((Vec)model->pos));
    work.point = (s128)func_00312E68(&work.result, (Words)adjusted);
    func_00276234(model, &work.point);
    if (p->elapsed >= 0.3f) {
        func_0030FFD0(owner, p->hit);
        return 2;
    }
    return 0;
}
}

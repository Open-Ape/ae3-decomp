#include "common.h"

/* matching device: -fno-gcse preserves the separate timer calculations for each movement path. */
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant zero and one lanes. */
register Vec unit asm("vf0");

/* Names inferred from animation selection, model updates and map queries. */
struct Name { s128 v[2]; };
struct Model {
    u8 pad[0x40];
    s128 pos, dir;
    u8 pad60[0xBD];
    bool active;
};
struct Param { u8 pad[0x40]; Name forward, reverse, shortForward, shortReverse; };
struct Actor { u8 pad[0x10]; Param *param; Model *model; u8 pad18[0x18]; void *map; };
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[8];
    s128 direction;
    s32 mode;
    bool special;
    f32 remaining;
    Timer timer;
    u8 state[0xC];
    s128 start, end;
    void *hit;
};
struct Result { s128 point; void *object; };

static inline s32 different(s128 a, s128 b)
{
    s128 eq = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce the four equality masks to one nonzero flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0" : "=r"(result) : "r"(eq));
    return result;
}

static inline Vec negate(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline f32 dot(s128 p, s128 q)
{
    Vec a = (Vec)p, b = (Vec)q;
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low lane after summing XYZ. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline s128 withHeight(Vec point, s128 pos)
{
    f32 y;
    s128 xy;
    /* matching device: rotate Y into the low word and interleave it with X. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(pos)));
    /* matching device: merge the new Y with the unmodified X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(point));
    return m2c_ee_pcpyld(m2c_ee_pcpyud((s128)point, (s128)point), xy);
}

extern "C" {
extern const Name D_00706C10;
extern s32 D_0064991C;
extern f32 D_00635488;
void *func_0030FFD0(Actor *, void *);
/* matching device: the timer return buffer is an explicit first argument; other callers declare a Timer result. */
void func_003138C4(Timer *, Model *, const Name *, f32);
void func_00317EB4(s128);
f32 func_00313B20(Timer *);
f32 func_00313B34(Timer *, s32);
void func_00312CA4(Result *, s128);
void func_00276234(Model *, s128 *);
void func_00313288(void *, Model *);
const Name *func_00567958(Action *);
void func_00276538(Model *, Vec);
Vec func_004C1B3C(void *, Vec, Vec, void **);
s32 func_00313A88(Timer *);

static inline bool isMode(s32 mode) { return D_0064991C == mode; }

s32 func_0056703C(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    if ((flags >> 1) & 1) {
        if (p->hit)
            func_0030FFD0(actor, p->hit);
        return 1;
    }

    Timer *timer = &p->timer;
    Timer t;
    Name name;
    if (!timer->model) {
        Param *param = actor->param;
        bool longStep = p->mode == 1;
        if (p->mode == 2) {
            name = D_00706C10;
            func_003138C4(&t, model, &name, 1.0f);
            *timer = t;
            p->start = p->end = model->pos;
            func_00317EB4(p->start);
        } else if (m2c_ee_eq128(p->direction, 0)) {
            func_003138C4(&t, model, longStep ? &param->reverse : &param->shortReverse, 1.0f);
            *timer = t;
            p->start = p->end = model->pos;
            func_00317EB4(p->start);
        } else {
            Vec dir, facing;
            /* matching device: an empty barrier lengthens the range of longStep, which gives the timer pointer s0. */
            asm("");
            f32 distance;
            if (p->special) {
                func_003138C4(&t, model, func_00567958(p), 1.0f);
                *timer = t;
                func_00276538(model, negate((Vec)p->direction));
                facing = (Vec)model->dir;
                dir = negate(facing);
                distance = isMode(5) ? 10.0f : 2.5f;
            } else if (dot(p->direction, model->dir) > 0.0f) {
                func_003138C4(&t, model, longStep ? &param->forward : &param->shortForward, 1.0f);
                *timer = t;
                func_00276538(model, (Vec)p->direction);
                facing = (Vec)model->dir;
                dir = __builtin_mips5900_vmulf(15, facing, 10.0f, facing);
                distance = longStep ? 0.75f : 0.1f;
            } else {
                func_003138C4(&t, model, longStep ? &param->reverse : &param->shortReverse, 1.0f);
                *timer = t;
                func_00276538(model, negate((Vec)p->direction));
                facing = (Vec)model->dir;
                Vec reverse = negate(facing);
                dir = __builtin_mips5900_vmulf(15, reverse, 10.0f, reverse);
                distance = longStep ? 1.0f : 0.25f;
            }
            Vec offset = __builtin_mips5900_vmulf(15, dir, distance, dir);
            Vec start = (Vec)model->pos;
            p->start = (s128)start;
            if (actor->map) {
                Vec end = __builtin_mips5900_vadd(15, start, offset, offset);
                p->end = (s128)end;
                Vec hit = func_004C1B3C(actor->map, start, end, &p->hit);
                Vec blended = blend((Vec)p->start, hit, 0.95f);
                p->end = (s128)blended;
            } else {
                p->end = (s128)start;
            }
            if (!p->special)
                func_00317EB4(p->start);
        }
    } else if (func_00313A88(timer)) {
        if (p->hit)
            func_0030FFD0(actor, p->hit);
        return 2;
    }

    if (different(p->start, p->end) && func_00313B20(timer) < func_00313B34(timer, 0)) {
        f32 t = func_00313B20(timer) / func_00313B34(timer, 0);
        t = 1.0f - t;
        t *= t;
        t = 1.0f - t;
        Vec point = blend((Vec)p->start, (Vec)p->end, t);
        Result result;
        func_00312CA4(&result, withHeight(point, model->pos));
        s128 adjusted = result.point;
        /* matching device: a named pointer forms the second argument before the first. */
        s128 *target = &adjusted;
        func_00276234(model, target);
    }
    if (p->mode == 1) {
        if (model->active) {
            p->remaining -= D_00635488;
            if (p->remaining <= 0.0f)
                model->active = false;
        } else if (p->remaining > 0.0f && func_00313B20(&p->timer) > func_00313B34(&p->timer, 1)) {
            model->active = true;
        }
        func_00313288(p->state, model);
    }
    return 0;
}
}

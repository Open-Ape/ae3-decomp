/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"
#include "mmi.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Point { u128 q; };
struct Name { u128 lo, hi; };

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline Vec lengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(Vec v)
{
    f32 square;
    /* matching device: extract the low word of the squared distance. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(lengthSquared(v)));
    return __builtin_sqrtf(square);
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Layouts inferred from the handle lookups, distance limits and virtual calls. */
struct Matrix { Vec x, y, z, pos; };
struct Body { u8 pad[0x40]; Point position; };
struct Entry { u8 pad[0x30]; Point position; };
struct Handle { Entry *ptr; s32 generation; };
struct Effect;
struct EffectOps {
    u8 pad[0x30];
    const Name *(*name)(Effect *);
    void (*stop)(Effect *);
};
struct Effect { EffectOps *ops; };
struct Object;
struct ObjectOps {
    void *unused[2];
    Effect *(*lookup)(Object *, s128);
};
struct Object { ObjectOps *ops; };
struct Sight;
struct SightOps {
    void *unused[3];
    s32 (*test)(Sight *, const Point *, const Point *);
};
struct Sight { SightOps *ops; };
struct State {
    u8 pad[0x1C];
    bool flag, active;
};
struct Actor {
    void *unused;
    Object *object;
    u8 pad8[8];
    Sight *sight;
    u8 pad14[8];
    Body *body;
    u8 pad20[0x10];
    Matrix matrix;
    u8 pad70[0x380 - 0x70];
    u8 trace[0x46A - 0x380];
    bool moving;
    u8 pad46B[0x628 - 0x46B];
    State state;
    u8 pad646[0x660 - 0x646];
    u8 heading[0x758 - 0x660];
    Handle origin, target;
    u8 pad768[8];
    Point goal;
    u8 pad780[0x7B0 - 0x780];
    Name name;
    u8 pad7D0[8];
    f32 away, delay;
    u8 pad7E0[4];
    f32 speed;
    u8 pad7E8[0x970 - 0x7E8];
    u8 effect[4];
};

extern "C" {
extern f32 D_00635488;
extern u8 D_006354E9, D_006354E0;
extern const s128 D_006D25E0;
extern const Name D_006D26F0;
Entry *func_0020B468(Handle *);
u128 func_0019D594(void *);
void func_00184520(State *, const Point *, const Point *, const Point *);
s32 func_0017C88C(void *, s32);
s32 func_001651E4(void *);
Matrix *func_00275FF8(Body *);
void func_0018BEDC(void *, const Name *, const Matrix *, s32);
void func_0018BFA4(void *, const Matrix *);
Object *func_00181598(Object *);
u128 func_00187254(void *, u128);
u128 func_0019A888(const Point *, f32);
}

static inline bool matches(const Name *name, Actor *self)
{
    return EQ128(name->lo, self->name.lo) && EQ128(name->hi, self->name.hi);
}

extern "C" s32 func_0019C1D8(Actor *self, void *task)
{
    State *state = &self->state;
    bool flag = false;
    if (D_006354E9)
        flag = !D_006354E0;
    self->state.flag = flag;
    self->state.active = true;
    Name key;
    struct { Point origin, position, heading; } frame;
    Handle *target = &self->target;
    frame.origin = func_0020B468(&self->origin)->position;
    frame.position = self->body->position;
    frame.heading.q = func_0019D594(self->heading);
    func_00184520(state, &frame.position, &frame.heading, &frame.origin);
    self->goal = func_0020B468(target)->position;

    f32 distance = length(withY(sub((Vec)func_0020B468(target)->position.q, (Vec)self->body->position.q), 0.0f));
    if (distance < 55.0f) {
        self->away = 0.0f;
        self->moving = false;
        self->speed = 60.0f;
    } else if (distance > 65.0f) {
        self->moving = false;
        self->speed = 0.0f;
        self->away += D_00635488;
        if (self->away > 3.0f)
            func_0017C88C(task, 6);
    } else {
        self->moving = true;
        self->away = 0.0f;
    }

    if (self->origin.ptr == self->target.ptr) {
        void *effect = self->effect;
        if (!func_001651E4(effect)) {
            key = D_006D26F0;
            func_0018BEDC(effect, &key, func_00275FF8(self->body), 3);
        }
        func_0018BFA4(effect, &self->matrix);
        Object *obj = 0;
        while ((obj = func_00181598(obj))) {
            if (obj == self->object)
                continue;
            Effect *found = obj->ops->lookup(obj, D_006D25E0);
            if (matches(found->ops->name(found), self))
                found->ops->stop(found);
        }
        self->delay -= D_00635488;
        if (self->sight && self->delay < 0.0f) {
            Point start; Vec dir;
            Point point;
            Vec flat = withY(sub((Vec)func_0020B468(target)->position.q, (Vec)self->body->position.q), 0.0f);
            /* matching device: keep the squared length and the result in one variable, so it stays in vf3. */
            dir = __builtin_mips5900_vmul(15, flat, flat, flat);
            dir = __builtin_mips5900_vaddbc(11, dir, dir, 2, dir);
            dir = __builtin_mips5900_vaddbc(15, dir, dir, 4, dir);
            f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dir, 1));
            dir = __builtin_mips5900_vmulf(15, flat, inv, dir);
            Vec aim = add((Vec)self->body->position.q, scale(dir, 20.0f));
            point.q = (u128)aim;
            if (EQ128(func_00187254(self->trace, point.q), point.q)) {
                Point *end = &point;
                end->q = func_0019A888(end, 100.0f);
                Point *from = &start;
                Vec st = add(add((Vec)self->body->position.q, pack(0.0f, 13.0f, 0.0f, 0.0f)), scale(dir, 10.0f));
                start.q = (u128)st;
                if ((u8)self->sight->ops->test(self->sight, from, end))
                    func_0017C88C(task, 5);
            }
        }
    }
    return 0;
}

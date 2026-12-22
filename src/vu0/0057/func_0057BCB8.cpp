#include "common.h"

/* Layout shared with func_0057BA98 and func_0057BAF8. */
typedef float Vec __attribute__((vector_size(16)));
struct State { s32 first, second; };
struct Body { u8 pad[0x40]; Vec pos, direction; };
struct Actor { u8 pad[0x14]; Body *body; u8 pad18[0x18]; s32 area; };
struct Route { s32 f0, area; };
struct Target { Route *routes; s32 count; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    void *task;
    s32 f14;
    Target *target;
    bool many;
    u8 mode;
    Vec pos;
    bool checked;
    Vec goal;
    s32 area;
    Vec middle;
};

extern "C" {
extern u8 D_00698E48[]; /* random number generator */
extern const State D_00708A10, D_00708A18;
f32 func_004748AC(Vec, Vec);
s32 func_00221104(Target *, s32);
s32 func_0021B444(s32, s32);
u128 func_0021B458(s32, s32);
Vec func_0021B854(s32, u128, Vec);
f32 func_0036F4D4(void *);
f32 func_0036F548(void *, f32, f32);
void func_0057C7CC(Action *, Vec);
void func_0057BCB8(Action *);
}

static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline f32 length(Vec v) { return __builtin_sqrtf(func_004748AC(v, v)); }
static inline f32 weight(f32 share) { return share * 0.8f + 0.06666666f; }

static inline bool arrived(Action *self)
{
    if (self->checked && length(sub(self->pos, self->actor->body->pos)) < 2.0f)
        return true;
    return false;
}

static inline bool pairedAreas(Action *self)
{
    if (self->many) {
        s32 area = self->actor->area;
        return func_0021B444(area, func_00221104(self->target, 0)) == 2;
    }
    return false;
}

/* Clears the next step on arrival, or picks the next goal and the step that walks to it. */
void func_0057BCB8(Action *self)
{
    if (arrived(self)) {
        State state = {0, 0}, copy;
        self->state = state;
        copy = state;
    } else if (pairedAreas(self)) {
        /* A random point inside the triangle of the area: three weights that add up to one. */
        s32 area = self->target->routes->area;
        self->area = area;
        u128 a = func_0021B458(area, 0);
        u128 b = func_0021B458(area, 1);
        u128 c = func_0021B458(area, 2);
        f32 first = func_0036F4D4(D_00698E48);
        f32 rest = 1.0f - first;
        f32 second = func_0036F548(D_00698E48, 0.0f, rest);
        f32 firstWeight = weight(first);
        f32 secondWeight = weight(second);
        Vec x = scale((Vec)a, firstWeight);
        Vec y = scale((Vec)b, secondWeight);
        f32 third = rest - second;
        third = third * 0.8f + 0.06666666f;
        Vec z = scale((Vec)c, third);
        self->goal = add(add(x, y), z);
        State state = D_00708A10, copy;
        self->state = state;
        copy = state;
    } else {
        Body *body = self->actor->body;
        u128 pos = (u128)body->pos;
        Vec hit = func_0021B854(self->actor->area, pos, add((Vec)pos, scale(body->direction, 25.0f)));
        Vec middle = scale(add((Vec)pos, hit), 0.5f);
        self->middle = middle;
        func_0057C7CC(self, middle);
        State state = D_00708A18, copy;
        self->state = state;
        copy = state;
    }
}

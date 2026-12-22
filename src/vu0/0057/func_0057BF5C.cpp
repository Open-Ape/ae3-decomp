/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "mmi.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant numerator of the reciprocal root. */
register Vec unit asm("vf0");

/* Layouts and names are inferred from the task calls, the curve call and the sibling state handlers. */
struct Entry;
/* A pointer to member function: the code address, then the adjustment. */
struct State {
    s32 code, adjust;
    State() {}
    State(const State &o) : code(o.code), adjust(o.adjust) {}
};
struct Matrix { s128 row[4]; };
struct Model { u8 pad[0x40]; u128 position; Vec direction; };
struct Owner { u8 pad[0x14]; Model *model; u8 pad18[0x18]; Entry *entry; };
struct Task { void (**vt)(Task *); };
struct Curve;
extern "C" {
void func_00441F40(Matrix *);
void func_0036F5F4(Curve *, u128, u128, u128, s32);
}
struct Curve {
    Matrix basis[2];
    s128 point, tangent;
    void *coeff;
    f32 t;
    s32 flags, closed;
    Curve(u128 start, u128 center, u128 end)
    {
        func_00441F40(&basis[0]);
        func_00441F40(&basis[1]);
        func_0036F5F4(this, start, center, end, 0);
    }
};
struct Action {
    void *vt;
    Owner *owner;
    State state;
    Task *task;
    s32 result;
    void *path;
    u8 routed, mode;
    u8 pad1E[2];
    u128 goal;
    u8 bounded;
    u8 pad31[0xF];
    Vec target;
    Entry *entry;
    u8 pad54[0xC];
    Vec corner;
};

extern bool D_006354E0, D_006354E7;
extern "C" {
extern const State D_00708A30, D_00708A38;
Vec func_0021B854(Entry *, Vec, Vec);
void func_0021DB64(Entry *, s128, s32);
Task *func_0030C57C(Owner *, Curve *, s32, u8);
s32 func_00316174(Action *, s32);
s32 func_003161B8(Task **, s32, u8, u8);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

/* matching device: take the low word of a vector as a float. */
static inline f32 lowWord(Vec v)
{
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline s128 withY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
static inline Vec flat(Vec v) { return (Vec)withY((s128)v, 0.0f); }

static inline Vec dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}
static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d); return d;
}

/* Each call keeps the new state and a second copy of it on the stack. */
static inline void setState(Action *self, const State &o)
{
    State next = o;
    self->state = next;
    State copy = next;
}

static inline bool near(Vec a, Vec b, f32 range)
{
    Vec d = flat(sub(a, b));
    if (__builtin_sqrtf(lowWord(dot(d, d))) < range) return true; return false;
}

static inline bool atGoal(Action *self)
{
    return !self->bounded || EQ128((u128)self->target, self->goal);
}

static inline bool debugShown() { return D_006354E7 && !D_006354E0; }

/* Walks round the corner to the target: turns first when it lies behind, stops when it is near, else follows a curve. */
extern "C" s32 func_0057BF5C(Action *self, s32 arg)
{
    Owner *owner = self->owner;
    Model *model = owner->model;
    Entry *entry = owner->entry;
    u128 position = model->position;
    if (!self->task) {
        Vec ahead = normalize(flat(sub((Vec)self->target, (Vec)self->corner)));
        if (lowWord(dot(ahead, model->direction)) < -0.707000017f) {
            setState(self, D_00708A30);
            return func_00316174(self, arg);
        }
        /* The point is a 128-bit integer, so it stays in a general register across the calls. */
        u128 next;
        if (self->routed) {
            Vec crossing = func_0021B854(entry, (Vec)self->corner, (Vec)self->target);
            next = (u128)crossing;
        } else {
            next = (u128)self->target;
        }
        if (near((Vec)next, (Vec)position, 2.0f)) {
            setState(self, D_00708A30);
            return func_00316174(self, arg);
        }
        Curve curve(position, (u128)self->corner, (u128)next);
        Task *task = func_0030C57C(owner, &curve, 1, self->mode);
        Task *old = self->task;
        if (old)
            old->vt[1](old);
        self->task = task;
    }
    if (func_003161B8(&self->task, arg, 0, 0)) {
        if (self->result == 2) {
            if (self->routed)
                setState(self, D_00708A38);
            else
                return atGoal(self) ? 2 : 1;
        } else {
            setState(self, D_00708A30);
        }
        return func_00316174(self, arg);
    }
    if (debugShown())
        func_0021DB64(owner->entry, m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.2f), 0);
    return 0;
}

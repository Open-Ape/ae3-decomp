/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

extern "C" void Timer_set(f32 *, f32);

struct Name { s128 lo, hi; };
struct Angle {
    f32 value;
    f32 get() const { return value; }
    Angle(f32 v) { Timer_set(&value, v); }
};
/* Names are inferred: the actor turns toward a point and reports when it faces it. */
struct Actor {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0xC4 - 0x40];
    f32 range;
    u8 padC8[0x460 - 0xC8];
    Angle wanted, heading;
    u8 pad468[0x484 - 0x468];
    bool waiting;
};
struct EntityState {
    const char *vt;
    u8 pad4[0x3C];
    Angle angle;
    s128 point;
};
struct AimingState {
    u8 pad0[0x14];
    Actor *actor;
    u8 pad18[0x28];
    s128 offset;
};

extern "C" {
extern const char D_00716F20[];
extern const char FireingState_vtable[];
s128 CannonEntity_getTargetPoint(Actor *);
void drawDebugSphere(s128, s128, f32);
f32 cannon_angleOfXZ(f32, f32);
f32 cannon_angleDifference(f32, f32);
f32 Vector_dot(s128, s128);
/* matching device: the definition returns the name by value; an explicit result pointer lets both calls share it. */
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name &);
void EntityState_changeTo(AimingState *, EntityState *);
}

static inline f32 reduce(f32 value, f32 period)
{
    f32 q = value / period;
    /* matching device: truncate with the FPU-only conversion pair. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}
static inline f32 wrap(f32 angle)
{
    if (angle < 0.0f)
        return reduce(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    return reduce(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline s128 raw(Vec v) { return (s128)v; }
static inline f32 getX(s128 v)
{
    f32 r;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}
static inline f32 getZ(s128 v)
{
    return getX(m2c_ee_pcpyud(v, 0));
}

static inline f32 difference(const Angle &a, const Angle &b) { return cannon_angleDifference(a.get(), b.get()); }
static inline f32 distance(s128 a, s128 b)
{
    s128 away = raw(Sub((Vec)a, (Vec)b));
    return __builtin_sqrtf(Vector_dot(away, away));
}
static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: keep the instruction where the expression is evaluated. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}
static inline void report(AimingState *self, s128 point, Name &name)
{
    EntityState *event = (EntityState *)::operator new(sizeof(EntityState));
    Octaword_fromText(&name, D_00716F20);
    EntityState_construct_base(event, name);
    event->vt = FireingState_vtable;
    Timer_set(&event->angle.value, 0.0f);
    event->point = point;
    EntityState_changeTo(self, event);
}
static inline bool isNear(AimingState *self, s128 point)
{
    return distance(self->actor->position, point) < self->actor->range;
}

extern "C" void AimingState_onUpdate(AimingState *self)
{
    Name name;
    Angle &heading = self->actor->heading;
    heading = Angle(wrap(heading.value));
    s128 point = CannonEntity_getTargetPoint(self->actor);
    drawDebugSphere(point, m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f), 10.0f);
    s128 target = raw(Add((Vec)point, (Vec)self->offset));
    Angle &wanted = self->actor->wanted;
    s128 delta = raw(Sub((Vec)target, (Vec)self->actor->position));
    wanted = Angle(wrap(cannon_angleOfXZ(getX(delta), getZ(delta))));
    f32 turn = difference(self->actor->heading, self->actor->wanted);
    if (0.0f < turn)
        self->actor->heading = Angle(self->actor->heading.value + 0.006283185f);
    else
        self->actor->heading = Angle(self->actor->heading.value - 0.006283185f);
    if (isNear(self, target)) {
        if (absolute(turn) < 0.01256637f)
            report(self, point, name);
    } else if (absolute(turn) < 0.01256637f && self->actor->waiting) {
        report(self, point, name);
    }
}

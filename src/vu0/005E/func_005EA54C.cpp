#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 row[4]; };
/* The user-written copy constructor keeps this type in memory, as the retail stack stores need. */
struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 v) : q(v) {}
    Vec4(const Vec4 &v) : q(v.q) {}
};
struct Key { s128 pos; f32 quat[4]; f32 scale[4]; };
struct Motion {
    virtual void a() = 0;
    virtual void b() = 0;
    virtual void c() = 0;
    virtual void d() = 0;
    virtual void e() = 0;
    virtual void f() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Key *, s32, f32) = 0;
};
struct Trigger { s32 id; bool on; };
struct Actor {
    virtual void a() = 0;
    virtual void b() = 0;
    virtual Trigger *find(s128 name) = 0;
};
struct Wheel { u8 bytes[0x210]; };
struct Self {
    u8 pad[0x30];
    s128 worldPos;
    u8 pad40[0x110];
    u8 target[0x50];
    void *first, *last;
    s32 end;
    f32 time;
    s32 field1B0;
    Motion **motion;
    s32 field1B8[2];
    u8 lights[0x80];
    Matrix transform;
    u8 pad280[0x10];
    s128 ground;
    s128 pos;
    s128 velocity;
    bool airborne;
    u8 pad2C1[0x2F];
    Wheel wheels[4];
    u8 padB30[0x78];
    s32 frame;
    u8 padBAC[0x58];
    bool active;
};
extern "C" {
extern s128 D_007199D0;
void func_005ECFA4(Self *);
void func_005EB374(Self *);
void func_005EBD88(Self *);
void func_005ECBDC(Self *);
void func_005DFC8C(void *, void *, s32);
void func_00377EE8(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00441F40(Matrix *);
Matrix *func_0047DAE4(Matrix *, s128);
Matrix *func_00359E74(Matrix *, s128);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_005EC224(Self *);
void func_005EC584(Self *);
void func_005ECA18(Self *);
void func_005EBC30(Wheel *);
void func_005EB838(Self *);
Actor *func_0020B130(void *);
}

static inline f32 wrap(f32 value, f32 period)
{
    f32 q = value / period;
    /* matching device: truncate the period count in the floating-point unit. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}
static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 getX(s128 v) { return low(v); }
static inline f32 getY(s128 v) { return low(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return low(m2c_ee_pcpyud(v, 0)); }
static inline bool less(f32 a, f32 b) { return a < b; }
static inline s128 setY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: put the new y beside x with the packed interleave. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(p, p), lo);
}
static inline s128 add(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
}
static inline void sample(Self *self, Key *key)
{
    f32 t = wrap(self->time, (*self->motion)->duration());
    (*self->motion)->sample(key, 0x111, t);
}
static inline Matrix translation(s128 p)
{
    Matrix tmp;
    func_00441F40(&tmp);
    return *func_0047DAE4(&tmp, p);
}
static inline Matrix rotation(s128 q)
{
    Matrix tmp;
    func_00441F40(&tmp);
    return *func_00359E74(&tmp, q);
}
static inline Matrix product(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_005EA54C(Self *self)
{
    Key key;
    self->frame++;
    func_005ECFA4(self);
    func_005EB374(self);
    if (self->active)
        func_005EBD88(self);
    else
        func_005ECBDC(self);
    func_005DFC8C(self->first, self->last, 0);
    func_00377EE8(self->lights);
    sample(self, &key);
    s128 p = key.pos;
    Vec4 start(p);
    s128 q = func_0044BD3C(key.quat[0], key.quat[1], key.quat[2], key.quat[3]);
    self->transform = product(translation(p), rotation(q));
    Vec4 landed, current;
    func_005EC224(self);
    func_005EC584(self);
    func_005ECA18(self);
    if (self->airborne) {
        self->velocity = add(self->velocity, m2c_ee_vec4_bits(0.0f, -0.15f, 0.0f, 0.0f));
        Actor *actor = func_0020B130(self->target);
        u8 on;
        if (actor) {
            Trigger *trigger = actor->find(D_007199D0);
            if (trigger) {
                __asm__ volatile(""); /* matching device: preserve the null-test branch direction. */
                on = trigger->on;
            } else {
                on = 0;
            }
        } else {
            on = 0;
        }
        if (on) {
            sample(self, &key);
            s128 pos = self->pos;
            self->velocity = (s128)unit;
            s128 p = key.pos;
            landed.q = p;
            self->pos = setY(pos, getY(pos) + (getY(p) - getY(pos)) * 0.1428571343f);
        } else {
            s128 v = self->velocity;
            s128 p = self->pos = add(self->pos, v);
            f32 floor = getY(self->ground);
            if (less(getY(p), floor)) {
                self->pos = setY(p, floor);
                self->velocity = setY(v, getY(v) * -0.5f);
            }
        }
    }
    sample(self, &key);
    {
        s128 p = key.pos;
        current.q = p;
        self->worldPos = self->pos = m2c_ee_vec4_bits(getX(p), getY(self->pos), getZ(p), 1.0f);
    }
    for (s32 i = 0; i < 4; i++)
        func_005EBC30(&self->wheels[i]);
    func_005EB838(self);
}

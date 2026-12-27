#include "game/entity/SaruCar2Entity.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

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
extern "C" {
extern s128 D_007199D0; /* "Trigger" */
void SaruCar2Entity_advanceOnPath(SaruCar2Entity *);
void SaruCar2Entity_findPlayerOnPath(SaruCar2Entity *);
void SaruCar2Entity_controlSpeed(SaruCar2Entity *);
void SaruCar2Entity_updateWreck(SaruCar2Entity *);
void EntityModels_update(void *, void *, s32);
void InfTransmitter_update(void *);
s128 simd_Vector_make(f32, f32, f32, f32);
void Matrix_construct(Matrix *);
Matrix *Matrix_makeTranslation(Matrix *, s128);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void SaruCar2Entity_updateDrift(SaruCar2Entity *);
void SaruCar2Entity_updateDamage(SaruCar2Entity *);
void SaruCar2Entity_updateEngineSound(SaruCar2Entity *);
void SaruCar2EntityWheel_update(SaruCar2EntityWheel *);
void SaruCar2Entity_startTailLamps(SaruCar2Entity *);
Entity *entities_find(void *);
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
static inline void sample(SaruCar2Entity *self, Key *key)
{
    f32 t = wrap(self->pathTime, (*(Motion **)self->path)->duration());
    (*(Motion **)self->path)->sample(key, 0x111, t);
}
static inline Matrix translation(s128 p)
{
    Matrix tmp;
    Matrix_construct(&tmp);
    return *Matrix_makeTranslation(&tmp, p);
}
static inline Matrix rotation(s128 q)
{
    Matrix tmp;
    Matrix_construct(&tmp);
    return *Matrix_fromQuaternion(&tmp, q);
}
static inline Matrix product(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

extern "C" void SaruCar2Entity_update(SaruCar2Entity *self)
{
    Key key;
    self->updates++;
    SaruCar2Entity_advanceOnPath(self);
    SaruCar2Entity_findPlayerOnPath(self);
    if (self->active)
        SaruCar2Entity_controlSpeed(self);
    else
        SaruCar2Entity_updateWreck(self);
    EntityModels_update(self->modelsBegin, self->modelsEnd, 0);
    InfTransmitter_update(self->transmitter);
    sample(self, &key);
    s128 p = key.pos;
    Vec4 start(p);
    s128 q = simd_Vector_make(key.quat[0], key.quat[1], key.quat[2], key.quat[3]);
    *(Matrix *)self->transform = product(translation(p), rotation(q));
    Vec4 landed, current;
    SaruCar2Entity_updateDrift(self);
    SaruCar2Entity_updateDamage(self);
    SaruCar2Entity_updateEngineSound(self);
    if (self->groundKnown) {
        self->velocity = add(self->velocity, m2c_ee_vec4_bits(0.0f, -0.15f, 0.0f, 0.0f));
        Entity *object = entities_find(&self->settings.jumpTrigger);
        u8 on;
        if (object) {
            TriggerPart *trigger = (TriggerPart *)object->query(D_007199D0);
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
            s128 pos = self->drawPosition;
            self->velocity = unit;
            s128 p = key.pos;
            landed.q = p;
            self->drawPosition = setY(pos, getY(pos) + (getY(p) - getY(pos)) * 0.1428571343f);
        } else {
            s128 v = self->velocity;
            s128 p = self->drawPosition = add(self->drawPosition, v);
            f32 floor = getY(self->ground);
            if (less(getY(p), floor)) {
                self->drawPosition = setY(p, floor);
                self->velocity = setY(v, getY(v) * -0.5f);
            }
        }
    }
    sample(self, &key);
    {
        s128 p = key.pos;
        current.q = p;
        self->position = self->drawPosition = m2c_ee_vec4_bits(getX(p), getY(self->drawPosition), getZ(p), 1.0f);
    }
    for (s32 i = 0; i < 4; i++)
        SaruCar2EntityWheel_update(&self->wheels[i]);
    SaruCar2Entity_startTailLamps(self);
}

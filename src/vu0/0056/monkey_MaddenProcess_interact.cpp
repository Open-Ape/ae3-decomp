/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// monkey_MaddenProcess_interact: the charge attack of an action. During the first half of the action it looks for hittable objects
// around the attack joint and sends each of them a hit pointing away from the joint. Draws the sphere in debug mode.
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the joint's origin. */
register Vec unit asm("vf0");

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* matching device: writing the stack copy through a union orders it after the owner's loads. */
union Half { char text[16]; s128 q; };
struct Name {
    s128 lo, hi;
    Name(const Name &o) { ((Half *)&lo)->q = o.lo; ((Half *)&hi)->q = o.hi; }
};
struct Matrix {
    s128 r[4];
};

struct Actor;
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(s128 direction, s128 position, f32 strength, s128 key, s64 serial)
        : direction(direction), position(position), strength(strength), key(key), serial(serial) {}
};
struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 OnHit(Actor *, s32, Message *) throw();
    u8 pad[0x2C];
    Vec position;
};

struct Hit {
    Target *target;
    s32 part;
};
extern "C" void EntityHitList_destruct(struct HitList *) throw();
struct HitList {
    Hit *data;
    s32 count;
    u8 active;
    ~HitList() { EntityHitList_destruct(this); }
};

struct Model;
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 pad8[0xC];
    Model *model;
};
struct Settings {
    u8 pad[0x60];
    Name joint;
    u8 pad80[8];
    f32 strength, radius;
};
struct Action {
    void *vt;
    Owner *owner;
    u8 pad8[8];
    Message message;
    f32 elapsed, length;
};

extern bool preference_hideAll;
extern bool preference_monkey_debug;
extern "C" {
extern s64 D_006A2F28;
extern const Name D_00707930;
Settings *monkeyAttack_find(Name) throw();
Matrix Puppet_markMatrixByName(Model *, const Name &) throw();
HitList FoundObjects_constructInSphere(Vec, f32, Actor *, s32) throw();
void DbgDraw_addSphere(DbgDraw *, Vec, s128, s32, f32) throw();
}

static inline Vec operator*(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], v, 2, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[3], v, 8, v);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: the packed pairs are built from the scalars' low words. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec jointCenter(Model *model, const Name &joint)
{
    Matrix m = Puppet_markMatrixByName(model, joint);
    return m * unit;
}

static inline s128 bits(Vec v) { return (s128)v; }

static inline bool debugShown()
{
    return preference_monkey_debug && !preference_hideAll;
}

extern "C" void monkey_MaddenProcess_interact(Action *self)
{
    if (0.0f <= self->elapsed && self->elapsed < self->length * 0.5f) {
        Owner *owner = self->owner;
        /* matching device: keep the model in s0, where the joint's position follows it. */
        register Model *model asm("s0") = owner->model;
        Actor *actor = owner->actor;
        Settings *settings = monkeyAttack_find(D_00707930);
        if (self->elapsed == 0.0f)
            self->message = Message(0, 0, settings->strength, 0, D_006A2F28++);
        Vec center = jointCenter(model, settings->joint);
        f32 radius = settings->radius;
        self->message.position = bits(center);
        HitList hits = FoundObjects_constructInSphere(center, radius, actor, 4);
        for (s32 i = 0; i < hits.count; i++) {
            Target *target = hits.data[i].target;
            self->message.direction = bits(normalized(sub(target->position, center)));
            target->OnHit(actor, hits.data[i].part, &self->message);
        }
        if (debugShown())
            DbgDraw_addSphere(&GetD_0072C6E0(), center, pack(1.0f, 0.0f, 0.0f, 1.0f), 0, settings->radius);
    }
}

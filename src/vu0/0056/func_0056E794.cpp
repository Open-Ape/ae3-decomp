/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// func_0056E794: the charge attack of an action. During the first half of the action it looks for hittable objects
// around the attack joint and sends each of them a hit pointing away from the joint. Draws the sphere in debug mode.
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the joint's origin. */
register Vec unit asm("vf0");

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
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
extern "C" void func_0044BE94(struct HitList *) throw();
struct HitList {
    Hit *data;
    s32 count;
    u8 active;
    ~HitList() { func_0044BE94(this); }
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

extern bool D_006354E0;
extern bool D_006354E7;
extern "C" {
extern s64 D_006A2F28;
extern const Name D_00707930;
Settings *func_003178C8(Name) throw();
Matrix func_00277E6C(Model *, const Name &) throw();
HitList func_0028552C(Vec, Actor *, s32, f32) throw();
void func_00247D3C(DbgDraw *, Vec, s128, s32, f32) throw();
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
    Matrix m = func_00277E6C(model, joint);
    return m * unit;
}

static inline s128 bits(Vec v) { return (s128)v; }

static inline bool debugShown()
{
    return D_006354E7 && !D_006354E0;
}

extern "C" void func_0056E794(Action *self)
{
    if (0.0f <= self->elapsed && self->elapsed < self->length * 0.5f) {
        Owner *owner = self->owner;
        /* matching device: keep the model in s0, where the joint's position follows it. */
        register Model *model asm("s0") = owner->model;
        Actor *actor = owner->actor;
        Settings *settings = func_003178C8(D_00707930);
        if (self->elapsed == 0.0f)
            self->message = Message(0, 0, settings->strength, 0, D_006A2F28++);
        Vec center = jointCenter(model, settings->joint);
        f32 radius = settings->radius;
        self->message.position = bits(center);
        HitList hits = func_0028552C(center, actor, 4, radius);
        for (s32 i = 0; i < hits.count; i++) {
            Target *target = hits.data[i].target;
            self->message.direction = bits(normalized(sub(target->position, center)));
            target->OnHit(actor, hits.data[i].part, &self->message);
        }
        if (debugShown())
            func_00247D3C(&GetD_0072C6E0(), center, pack(1.0f, 0.0f, 0.0f, 1.0f), 0, settings->radius);
    }
}

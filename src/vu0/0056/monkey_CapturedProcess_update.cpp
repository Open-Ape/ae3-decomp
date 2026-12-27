#include "common.h"

/* matching device: use VU0 with its constant vector for transformed points and directions. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Inferred from the transform, motion selection and scale animation. */
struct Name { s128 lo, hi; };
struct Matrix { s128 row[4]; };
struct Model {
    u8 pad[0x80];
    s128 scale;
    u8 gap[0x11];
    bool active;
    u8 gapA2[0xA];
    bool flag;
};
struct Stats { u8 pad[0x3B8]; s32 index; };
struct Owner {
    u8 pad[8];
    Stats *stats;
    u8 gap[8];
    Model *model;
    u8 gap18[0x1C];
    s32 link;
};
struct Action {
    void *vt;
    Owner *owner;
    Matrix transform;
    u32 mode;
    f32 time, heading;
};

static inline Vec Transform(const Action *m, Vec p)
{
    Vec acc, out;
    acc = __builtin_mips5900_vmulbc(15, (Vec)m->transform.row[0], p, 1, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m->transform.row[1], p, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m->transform.row[2], p, 4, acc);
    out = __builtin_mips5900_vmaddbc(15, acc, (Vec)m->transform.row[3], p, 8, out);
    return out;
}

static inline Vec Origin(const Action *m)
{
    /* matching device: the pinned second row settles the registers of all four rows. */
    s128 r0 = m->transform.row[0];
    register s128 r1 asm("vf3") = m->transform.row[1];
    s128 r2 = m->transform.row[2];
    s128 r3 = m->transform.row[3];
    Vec p = vz;
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)r0, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)r1, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)r2, p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (Vec)r3, p, 8, o);
    return o;
}

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pair the floating-point lanes before the final interleave. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
extern f32 game_pictureTime;
extern u8 playerStatus[];
extern const Name D_00707110, D_00707130, D_00707150, D_00707170, D_007071A0;
extern const s128 D_00707190;
void Puppet_setPosition(Model *, const Vec *);
/* matching device: the call passes the scale vector and the amount. */
void Puppet_setFog(Model *, s128, f32);
void Puppet_setContext(Model *, s32);
/* matching device: the vector is passed as floats here; the definition takes an integer quadword. */
void Puppet_setDirection(Model *, Vec);
f32 Puppet_getAngle(Model *);
void Puppet_setAngle(Model *, f32);
void Puppet_applyMotions(Model *);
s32 Puppet_setMotion(Model *, Name *, s32, s32, f32);
f32 Puppet_getMotionLength(Model *, s32, s32);
s32 monkeyBody_getHold(Owner *, s128, Matrix *);
void monkeyBody_turnJoint(Owner *, Name *, Matrix *);
void monkeyBody_throwGadget(Owner *);
void monkeyBody_endLamp(Owner *);
f32 fastSin(f32);
f32 fastCos(f32);
void Matrix_construct(Matrix *);

static inline void Start(Model *model, Name *name)
{
    if (Puppet_setMotion(model, name, 0, 0, 0.0f))
        Puppet_applyMotions(model);
}

s32 monkey_CapturedProcess_update(Action *p)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    Name name;
    Matrix m;
    Vec pos;
    if (p->time == 0.0f) {
        s32 first = 1;
        model->active = first;
        pos = Origin(p);
        Puppet_setPosition(model, &pos);
        Vec axis;
        axis = __builtin_mips5900_vsub(11, vz, vz, axis);
        axis = __builtin_mips5900_vaddbc(4, vz, vz, 8, axis);
        Puppet_setDirection(model, Transform(p, axis));
        model->flag = false;
        p->heading = Puppet_getAngle(model);
        if (p->mode == first) {
            name = D_00707110;
            Start(model, &name);
        } else if (p->mode == 2) {
            name = D_00707130;
            Start(model, &name);
        } else if (p->mode == 3) {
            name = D_00707150;
            Start(model, &name);
        } else {
            name = D_00707170;
            Start(model, &name);
        }
        Puppet_getMotionLength(model, 0, 0);
        playerStatus[owner->stats->index + 0xCC] = 1;
    } else {
        Matrix_construct(&m);
        if (monkeyBody_getHold(owner, D_00707190, &m)) {
            Puppet_setPosition(model, (Vec *)&m.row[3]);
            m.row[3] = (s128)vz;
            name = D_007071A0;
            monkeyBody_turnJoint(owner, &name, &m);
        }
    }
    f32 time = p->time + game_pictureTime;
    p->time = time;
    if (time < 0.3f) {
        f32 a = fastSin(time * 5.23598719f) * 6.2831855f;
        f32 x = 1.25f - fastCos(a) * 0.25f;
        f32 y = fastCos(a) * 0.25f + 0.75f;
        model->scale = Pack(x, y, x, 1.0f);
    } else if (time < 0.9f) {
        model->scale = Pack(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (time < 1.4f) {
        f32 a = (time - 0.9f) * 3.49065828f;
        /* matching device: keep the squared cosines in the return register. */
        register f32 c asm("$f0") = fastCos(a);
        c *= c;
        f32 x = c * 0.6f + 0.05f;
        c = fastCos(a);
        c *= c;
        f32 y = 9.0f - c * 8.3f;
        model->scale = Pack(x, y, x, 1.0f);
        if (p->mode < 2)
            Puppet_setAngle(model, p->heading + (1.0f - fastCos(a)) * 25.132742f);
        Puppet_setContext(model, 11);
        Puppet_setFog(model, Pack(1.0f, 1.0f, 1.0f, 0.0f), a * a);
        monkeyBody_endLamp(owner);
    } else {
        if (owner->link)
            monkeyBody_throwGadget(owner);
        return 2;
    }
    return 0;
}
}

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
extern f32 D_00635488;
extern u8 D_00649910[];
extern const Name D_00707110, D_00707130, D_00707150, D_00707170, D_007071A0;
extern const s128 D_00707190;
void func_00276234(Model *, const Vec *);
/* matching device: the call passes the scale vector and the amount. */
void func_00276274(Model *, s128, f32);
void func_002762BC(Model *, s32);
/* matching device: the vector is passed as floats here; the definition takes an integer quadword. */
void func_00276538(Model *, Vec);
f32 func_00276580(Model *);
void func_00276598(Model *, f32);
void func_002767F4(Model *);
s32 func_00276B68(Model *, Name *, s32, s32, f32);
f32 func_002773D4(Model *, s32, s32);
s32 func_0030FD54(Owner *, s128, Matrix *);
void func_0030FDCC(Owner *, Name *, Matrix *);
void func_003102D4(Owner *);
void func_003103F0(Owner *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00441F40(Matrix *);

static inline void Start(Model *model, Name *name)
{
    if (func_00276B68(model, name, 0, 0, 0.0f))
        func_002767F4(model);
}

s32 func_0056AF44(Action *p)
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
        func_00276234(model, &pos);
        Vec axis;
        axis = __builtin_mips5900_vsub(11, vz, vz, axis);
        axis = __builtin_mips5900_vaddbc(4, vz, vz, 8, axis);
        func_00276538(model, Transform(p, axis));
        model->flag = false;
        p->heading = func_00276580(model);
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
        func_002773D4(model, 0, 0);
        D_00649910[owner->stats->index + 0xCC] = 1;
    } else {
        func_00441F40(&m);
        if (func_0030FD54(owner, D_00707190, &m)) {
            func_00276234(model, (Vec *)&m.row[3]);
            m.row[3] = (s128)vz;
            name = D_007071A0;
            func_0030FDCC(owner, &name, &m);
        }
    }
    f32 time = p->time + D_00635488;
    p->time = time;
    if (time < 0.3f) {
        f32 a = func_0036DA14(time * 5.23598719f) * 6.2831855f;
        f32 x = 1.25f - func_0036DBF4(a) * 0.25f;
        f32 y = func_0036DBF4(a) * 0.25f + 0.75f;
        model->scale = Pack(x, y, x, 1.0f);
    } else if (time < 0.9f) {
        model->scale = Pack(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (time < 1.4f) {
        f32 a = (time - 0.9f) * 3.49065828f;
        /* matching device: keep the squared cosines in the return register. */
        register f32 c asm("$f0") = func_0036DBF4(a);
        c *= c;
        f32 x = c * 0.6f + 0.05f;
        c = func_0036DBF4(a);
        c *= c;
        f32 y = 9.0f - c * 8.3f;
        model->scale = Pack(x, y, x, 1.0f);
        if (p->mode < 2)
            func_00276598(model, p->heading + (1.0f - func_0036DBF4(a)) * 25.132742f);
        func_002762BC(model, 11);
        func_00276274(model, Pack(1.0f, 1.0f, 1.0f, 0.0f), a * a);
        func_003103F0(owner);
    } else {
        if (owner->link)
            func_003102D4(owner);
        return 2;
    }
    return 0;
}
}

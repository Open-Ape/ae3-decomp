#include "common.h"

/* matching device: VU0 transforms the constant origin into a world position. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Inferred from the motion calls, position copies and polling of the two timers. */
struct Name { s128 lo, hi; };
struct Mode { virtual s32 type(); };
struct Actor {
    virtual void first();
    virtual void second();
    virtual Mode *lookup(s128);
    u8 pad[0x2C];
    Vec pos;
};
struct Trigger { void (**vt)(Trigger *, s32); };
struct Model {
    u8 pad[0x40];
    s128 pos;
    u8 gap[0x30];
    s128 scale;
    u8 gap90[0x11];
    u8 active;
};
struct Object {
    u8 pad[0x30];
    s128 pos;
    u8 gap[0x28];
    u8 ending;
    Vec row[4];
    u8 update;
    u8 gapB1[0xF];
    Trigger trigger;
    u8 gapC4[0x4C];
    Model model;
    u8 gap1C0[0x360];
    u8 pending;
    f32 remaining, time;
};

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pair the floating-point lanes before the final interleave. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Origin(const Object *p)
{
    /* matching device: hold the transform rows in distinct VU0 registers. */
    register Vec r0 asm("vf2") = p->row[0];
    register Vec r1 asm("vf3") = p->row[1];
    register Vec r2 asm("vf5") = p->row[2];
    register Vec r3 asm("vf4") = p->row[3];
    Vec acc = __builtin_mips5900_vmulbc(15, r0, vz, 1, r0);
    acc = __builtin_mips5900_vmaddbc(15, acc, r1, vz, 2, r1);
    acc = __builtin_mips5900_vmaddbc(15, acc, r2, vz, 4, r2);
    return __builtin_mips5900_vmaddbc(15, acc, r3, vz, 8, r3);
}

extern "C" {
extern f32 D_00635488;
extern const Name D_00706DB0, D_00706DE0, D_00706E00, D_00706E20;
extern const s128 D_00706DD0;
void func_0020AF68(Object *);
Actor *func_00221644();
void func_00276234(Model *, const Vec *);
void func_002762BC(Model *, s32);
void func_0027651C(Model *, s32);
f32 func_00276580(Model *);
void func_00276598(Model *, f32);
void func_002767F4(Model *);
s32 func_00276B68(Model *, Name *, s32, s32, f32);
f32 func_002773D4(Model *, s32, s32);
void func_002782E0(Model *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_004748AC(Vec, Vec);
s32 func_0056854C(Object *);
s32 func_005685C8(Object *);
void func_00568720(Object *);

static inline f32 Play(Model *model, Name *name, s32 loop)
{
    if (func_00276B68(model, name, loop, 0, 0.0f))
        func_002767F4(model);
    return func_002773D4(model, 0, 0);
}

void func_0056805C(Object *p)
{
    f32 dt = D_00635488;
    Name name;
    if (p->ending) {
        if (p->time == 0.0f) {
            name = D_00706DB0;
            Play(&p->model, &name, 0);
            func_002762BC(&p->model, 13);
            p->model.active = 1;
        }
        f32 time = p->time + D_00635488;
        p->time = time;
        if (time < 0.3f) {
            f32 a = func_0036DA14(time * 5.23598719f) * 6.2831855f;
            f32 x = 1.25f - func_0036DBF4(a) * 0.25f;
            f32 y = func_0036DBF4(a) * 0.25f + 0.75f;
            p->model.scale = Pack(x, y, x, 1.0f);
        } else if (time < 0.9f) {
            p->model.scale = Pack(1.0f, 1.0f, 1.0f, 1.0f);
        } else if (time < 1.3f) {
            f32 a = (time - 0.9f) * 3.92699051f;
            /* matching device: keep the squared cosines in the return register. */
            register f32 c asm("$f0") = func_0036DBF4(a);
            c *= c;
            f32 x = c * 0.5f;
            c = func_0036DBF4(a);
            c *= c;
            f32 y = 4.0f - c * 3.0f;
            p->model.scale = Pack(x, y, x, 1.0f);
            f32 angle = func_00276580(&p->model);
            angle += func_0036DA14(a) * 25.132742f;
            func_00276598(&p->model, angle);
        } else {
            func_0027651C(&p->model, 0);
            func_0020AF68(p);
        }
    } else {
        /* matching device: share the flag between the type and distance checks. */
        register bool near asm("t6");
        if (p->pending || ({
            Actor *actor = func_00221644();
            Mode *mode = actor->lookup(D_00706DD0);
            if (mode->type() == 3 || mode->type() == 4) {
                Vec d = __builtin_mips5900_vsub(15, actor->pos, (Vec)p->pos, actor->pos);
                near = func_004748AC(d, d) < 10000.0f;
            } else {
                near = false;
            }
            near; })) {
            name = D_00706DE0;
            f32 duration = Play(&p->model, &name, 1);
            p->pending = 0;
            p->remaining = duration - dt;
        } else if (dt < p->remaining) {
            /* matching device: the flag stays live past its byte mask, so the mask gets its own register. */
            asm("" : : "r"(near));
            p->remaining -= dt;
        } else {
            p->remaining = 0.0f;
            if (func_0056854C(p)) {
                name = D_00706E00;
                Play(&p->model, &name, 0);
                p->trigger.vt[0](&p->trigger, 1);
            } else {
                name = D_00706E20;
                Play(&p->model, &name, 0);
            }
        }
        if (!func_005685C8(p))
            func_00568720(p);
    }
    if (p->update) {
        p->update = 0;
        Vec v = Origin(p);
        p->pos = (s128)v;
        Vec point = v;
        func_00276234(&p->model, &point);
    }
    p->pos = p->model.pos;
    func_002782E0(&p->model);
}
}

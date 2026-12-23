#include "game/entity/DummyMonkeyEntity.h"

/* matching device: VU0 transforms the constant origin into a world position. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Inferred from the motion calls, position copies and polling of the two timers. */
typedef simd::Octaword Name;
struct Mode { virtual s32 type(); };
struct Trigger { void (**vt)(Trigger *, s32); };

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pair the floating-point lanes before the final interleave. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Origin(const DummyMonkeyEntity *p)
{
    /* matching device: hold the transform rows in distinct VU0 registers. */
    register Vec r0 asm("vf2") = p->matrix[0];
    register Vec r1 asm("vf3") = p->matrix[1];
    register Vec r2 asm("vf5") = p->matrix[2];
    register Vec r3 asm("vf4") = p->matrix[3];
    Vec acc = __builtin_mips5900_vmulbc(15, r0, vz, 1, r0);
    acc = __builtin_mips5900_vmaddbc(15, acc, r1, vz, 2, r1);
    acc = __builtin_mips5900_vmaddbc(15, acc, r2, vz, 4, r2);
    return __builtin_mips5900_vmaddbc(15, acc, r3, vz, 8, r3);
}

extern "C" {
extern f32 D_00635488;
extern const Name D_00706DB0, D_00706DE0, D_00706E00, D_00706E20;
extern const s128 D_00706DD0;
void Entity_kill(Entity *);
Entity *getPlayer();
void func_00276234(DummyMonkeyModel *, const Vec *);
void func_002762BC(DummyMonkeyModel *, s32);
void func_0027651C(DummyMonkeyModel *, s32);
f32 func_00276580(DummyMonkeyModel *);
void func_00276598(DummyMonkeyModel *, f32);
void func_002767F4(DummyMonkeyModel *);
s32 func_00276B68(DummyMonkeyModel *, Name *, s32, s32, f32);
f32 func_002773D4(DummyMonkeyModel *, s32, s32);
void func_002782E0(DummyMonkeyModel *);
f32 fastSin(f32);
f32 fastCos(f32);
f32 func_004748AC(Vec, Vec);
s32 func_0056854C(DummyMonkeyEntity *);
s32 func_005685C8(DummyMonkeyEntity *);
void func_00568720(DummyMonkeyEntity *);

static inline f32 Play(DummyMonkeyModel *model, Name *name, s32 loop)
{
    if (func_00276B68(model, name, loop, 0, 0.0f))
        func_002767F4(model);
    return func_002773D4(model, 0, 0);
}

void DummyMonkeyEntity_update(DummyMonkeyEntity *p)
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
            f32 a = fastSin(time * 5.23598719f) * 6.2831855f;
            f32 x = 1.25f - fastCos(a) * 0.25f;
            f32 y = fastCos(a) * 0.25f + 0.75f;
            *(s128 *)&p->model.scale = Pack(x, y, x, 1.0f);
        } else if (time < 0.9f) {
            *(s128 *)&p->model.scale = Pack(1.0f, 1.0f, 1.0f, 1.0f);
        } else if (time < 1.3f) {
            f32 a = (time - 0.9f) * 3.92699051f;
            /* matching device: keep the squared cosines in the return register. */
            register f32 c asm("$f0") = fastCos(a);
            c *= c;
            f32 x = c * 0.5f;
            c = fastCos(a);
            c *= c;
            f32 y = 4.0f - c * 3.0f;
            *(s128 *)&p->model.scale = Pack(x, y, x, 1.0f);
            f32 angle = func_00276580(&p->model);
            angle += fastSin(a) * 25.132742f;
            func_00276598(&p->model, angle);
        } else {
            func_0027651C(&p->model, 0);
            Entity_kill(p);
        }
    } else {
        /* matching device: share the flag between the type and distance checks. */
        register bool near asm("t6");
        if (p->hurt || ({
            Entity *actor = getPlayer();
            Mode *mode = (Mode *)actor->query(D_00706DD0);
            if (mode->type() == 3 || mode->type() == 4) {
                Vec d = __builtin_mips5900_vsub(15, actor->position, p->position, actor->position);
                near = func_004748AC(d, d) < 10000.0f;
            } else {
                near = false;
            }
            near; })) {
            name = D_00706DE0;
            f32 duration = Play(&p->model, &name, 1);
            p->hurt = 0;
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
                ((Trigger *)&p->triggerMethods)->vt[0]((Trigger *)&p->triggerMethods, 1);
            } else {
                name = D_00706E20;
                Play(&p->model, &name, 0);
            }
        }
        if (!func_005685C8(p))
            func_00568720(p);
    }
    if (p->moved) {
        p->moved = 0;
        Vec v = Origin(p);
        *(s128 *)&p->position = (s128)v;
        Vec point = v;
        func_00276234(&p->model, &point);
    }
    *(s128 *)&p->position = *(s128 *)&p->model.position;
    func_002782E0(&p->model);
}
}

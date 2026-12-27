#include "common.h"

/* matching device: -fno-gcse recomputes the timer address when both paths join. */

/* matching device: -mvu0-use-vf1-vf31 enables the VU operations and the constant vector in vf0. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the architectural VU constant vector. */
register Vec unit asm("vf0");

struct Matrix { Vec r[4]; };

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, m.r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, p);
}

static inline Vec axisZ()
{
    Vec v;
    /* matching device: reserve a destination for the two partial writes to XYW and Z. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

/* Layout inferred from the timer copy, marker queries and model transforms. */
struct Model;
/* A 32-byte name string. As a union with chars its stores conflict with every load,
 * so the ID is read before the blank stores. */
union Name { s128 v[2]; char s[32]; };
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Actor { void *vt; s32 id; u8 pad[0xC]; Model *model; };
struct Param {
    u8 pad[0x60];
    Name animation;
    u8 pad80[0x20];
    Name bone, effect;
    s32 unkE0;
    f32 count;
};
struct Action {
    void *vt;
    Actor *actor;
    Param *param;
    Timer timer;
    f32 offset;
    s32 emitted;
};

extern "C" {
extern u8 gameRandom[];
Timer MonkeyMotion_construct(Model *, const Name *, f32);
s32 MonkeyMotion_isOver(Timer *);
f32 MonkeyMotion_getTime(Timer *);
f32 MonkeyMotion_getTriggerTime(Timer *, s32);
f32 Random_float(void *, f32, f32);
u8 Puppet_isOnScreen(Model *, s32);
Matrix Puppet_markMatrixByName(Model *, const Name *);
void *Bullet_create(Name *, const Name *, Vec, Vec, s32);

/* Plays the shooting motion and spreads the bullets of the weapon evenly between its first two trigger events, shifted
 * by a random time; off the screen no bullets appear. */
s32 monkey_HangingShootProcess_update(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    s32 result = 1;
    if ((flags >> 1) & 1)
        return result;

    Timer *timer = &p->timer;
    if (!timer->model) {
        Timer t = MonkeyMotion_construct(model, &p->param->animation, 1.0f);
        *timer = t;
        f32 duration = MonkeyMotion_getTriggerTime(timer, 1) - MonkeyMotion_getTriggerTime(timer, 0);
        p->offset = duration * Random_float(gameRandom, 0.0f, 0.8f);
    } else if (MonkeyMotion_isOver(timer)) {
        return 2;
    }

    if (MonkeyMotion_getTime(&p->timer) < MonkeyMotion_getTriggerTime(&p->timer, 1)) {
        f32 duration = MonkeyMotion_getTriggerTime(&p->timer, 1) - MonkeyMotion_getTriggerTime(&p->timer, 0);
        f32 elapsed = MonkeyMotion_getTime(&p->timer) - MonkeyMotion_getTriggerTime(&p->timer, 0);
        if (p->emitted < p->param->count * (elapsed + p->offset) / duration) {
            if (Puppet_isOnScreen(model, 0)) {
                Matrix m = Puppet_markMatrixByName(model, &p->param->bone);
                Vec forward = transform(m, axisZ());
                Vec origin = transform(m, unit);
                s32 id = actor->id;
                Name name;
                name.v[0] = 0;
                name.v[1] = 0;
                Bullet_create(&name, &p->param->effect, origin, forward, id);
            }
            ++p->emitted;
        }
    }
    return 0;
}
}

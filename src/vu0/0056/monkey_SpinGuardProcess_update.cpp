#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { u128 lo, hi; };
struct Settings { u8 pad[0x20]; Name name; };
struct Model { u8 pad[0x40]; u128 pos; Vec dir; };

struct Owner {
    u8 pad[0x14];
    Model *model;
    u8 pad18[0x18];
    void *map;
};
struct Action {
    void *vt;
    Owner *owner;
    Settings *settings;
    Vec start, end;
    void *hit;
    f32 elapsed;
};
struct Result { Vec point; void *object; };
struct Work {
    s128 handle;
    Name effect, name;
    Result result;
    s128 point;
};

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* matching device: inline the first flag test to narrow only the shifted bit. */
static inline bool cancelled(s32 flags)
{
    return flags & 1;
}

extern "C" {
extern f32 game_pictureTime;
s32 Puppet_setMotion(Model *, Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
s128 navTriangle_followLine(void *, s128, s128, void **);
u128 Vector_withHeight(u128, f32);
Words MonkeyGround_findSmoothly(Result *, Words);
void Puppet_setPosition(void *, s128 *);

extern const Name D_007072B0, D_007072D0;
void *monkeyBody_findTriangle(Owner *, void *);
Vec monkey_SpinGuardProcess_getDodgePoint(Action *, f32);
void *effects_playScaled(s128 *, Name *, s128, s128);
s32 sound_play(const Name &);
f32 fastCos(f32);
void Puppet_setAngle(void *, f32);

/* Turns a monkey once around itself in 0.3 seconds while it slides to the side, out of the way of an attack. */
s32 monkey_SpinGuardProcess_update(Action *p, s32 flags)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    Work work;
    if (cancelled(flags) || bool((flags >> 1) & 1)) {
        if (p->hit)
            monkeyBody_findTriangle(owner, p->hit);
        return 1;
    }
    if (p->elapsed == 0.0f) {
        if (Puppet_setMotion(model, &p->settings->name, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        Puppet_getMotionLength(model, 0, 0);
        p->elapsed = 0.0f;
        p->start = (Vec)model->pos;
        void *map = owner->map;
        if (map) {
            Vec end = monkey_SpinGuardProcess_getDodgePoint(p, 20.0f);
            p->end = (Vec)navTriangle_followLine(map, (s128)p->start, (s128)end, &p->hit);
        } else {
            p->end = p->start;
        }
        work.name = D_007072B0;
        work.effect = work.name;
        s128 scale = m2c_ee_vec4_bits(2.0f, 2.0f, 2.0f, 1.0f);
        effects_playScaled(&work.handle, &work.effect, (s128)p->start, scale);
        work.name = D_007072D0;
        sound_play(work.name);
    }
    p->elapsed += game_pictureTime;
    f32 t = -fastCos((p->elapsed * 3.333333f + 1.0f) * 1.5707964f);
    Puppet_setAngle(model, t * 6.2831855f);
    Vec v = blend(p->start, p->end, t);
    u128 adjusted = Vector_withHeight((u128)v, getY((Vec)model->pos));
    work.point = (s128)MonkeyGround_findSmoothly(&work.result, (Words)adjusted);
    Puppet_setPosition(model, &work.point);
    if (p->elapsed >= 0.3f) {
        monkeyBody_findTriangle(owner, p->hit);
        return 2;
    }
    return 0;
}
}

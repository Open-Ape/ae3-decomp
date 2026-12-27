#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { u128 lo, hi; };

struct Settings {
    u8 pad[0x20];
    Name name;
    u8 pad40[0x50];
    f32 speed;
};
struct Model { u8 pad[0x40]; u128 pos; Vec dir; };
struct Owner {
    u8 pad[0x14];
    Model *model;
    u8 pad18[8];
    void **target;
};
struct State { s32 first, second; };
struct Action {
    void *vt;
    Owner *owner;
    State state;
    u8 pad10[8];
    Settings *settings;
    f32 begin, end;
    u8 pad24[0x1C];
    f32 elapsed, duration;
    u128 start, target;
    void *hit;
};
struct Result { Vec point; void *object; };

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

extern "C" {
extern f32 game_pictureTime;
s32 Puppet_setMotion(Model *, Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
s128 navTriangle_followLine(void *, s128, s128, void **);
u128 Vector_withHeight(u128, f32);
Words MonkeyGround_findSmoothly(Result *, Words);
void Puppet_setPosition(void *, s128 *);

extern const Name D_00704C30;
extern const State monkey_BerserkProcess_Step_Miss;
extern const f32 D_00704C60;
u8 Puppet_isOnScreen(void *, s32);
s128 senses_getTarget(void **);
void Puppet_setDirection(s32, s128);
void *monkeyBody_findTriangle(Owner *, void *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
f32 fastSin(f32);
s32 monkeyProcess_update(void **, s32);

/* Second step of a berserk attack: leaps at the target to grab the player; goes on with the miss if nobody was caught
 * until the end of the leap. */
s32 monkey_BerserkProcess_lunge(Action *p, s32 arg)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    Name name;
    Result result;
    State copy, next;
    s128 point;
    if (p->elapsed < 0.0f) {
        if (!Puppet_isOnScreen(model, 0))
            return 2;
        p->start = model->pos;
        Vec target = (Vec)senses_getTarget(owner->target);
        Vec dir = __builtin_mips5900_vsub(15, target, (Vec)p->start, target);
        Puppet_setDirection((s32)model, (s128)dir);
        if (Puppet_setMotion(model, &p->settings->name, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        p->duration = Puppet_getMotionLength(model, 0, 0);
        Owner *current = p->owner;
        p->elapsed = 0.0f;
        void *map = monkeyBody_findTriangle(current, 0);
        if (map) {
            f32 distance = p->settings->speed * p->end;
            Vec offset = __builtin_mips5900_vmulf(15, model->dir, distance, model->dir);
            Vec start = (Vec)p->start;
            Vec end = __builtin_mips5900_vadd(15, start, offset, start);
            p->target = (u128)end;
            p->target = (u128)navTriangle_followLine(map, (s128)start, (s128)end, &p->hit);
        } else {
            p->target = p->start;
            p->hit = 0;
        }
        name = D_00704C30;
        sound_playAt(&name, (s128)p->start, 64, 64, 0, 0, 0, 1.0f);
    }
    p->elapsed += game_pictureTime;
    if (p->elapsed < p->begin)
        return 0;
    if (p->elapsed < p->end) {
        Vec start = (Vec)p->start;
        u128 target = p->target;
        f32 t = fastSin((p->elapsed - p->begin) / (p->end - p->begin) * 1.5707964f);
        Vec v = blend(start, (Vec)target, t);
        u128 adjusted = Vector_withHeight((u128)v, getY((Vec)model->pos));
        point = (s128)MonkeyGround_findSmoothly(&result, (Words)adjusted);
        Puppet_setPosition(model, &point);
        return 0;
    }
    /* matching device: keep the reset load after the two local state copies. */
    register const f32 *reset asm("t5") = &D_00704C60;
    next = monkey_BerserkProcess_Step_Miss;
    copy = next;
    p->state.first = next.first;
    /* matching device: the load depends on completion of the local copy. */
    asm("" : "+r"(reset) : "m"(copy));
    p->elapsed = *reset;
    p->state.second = next.second;
    return monkeyProcess_update(&p->vt, arg);
}
}

#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector interpolation. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: the direction is read as a quadword, so its load does not wait for the duration store. */
struct Model { u8 pad[0x40]; Vec pos; u128 dir; };
struct Owner { u8 pad[0x14]; Model *model; };
struct Name { u128 lo, hi; };
/* matching device: name buffer written through a union, so the float stores are ordered before its two
   quadword stores but not before the loads from the constant name. */
union Local { Name n; };
struct Target { u128 point, extra; };
struct Action {
    void *vt;
    Owner *owner;
    u8 pad[8];
    Vec start, end;
    f32 elapsed, duration;
};

/* matching device: inline both vector products for interpolation. */
static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

extern "C" {
extern f32 game_pictureTime;
extern Name D_00705490, D_007054B0;
s32 Puppet_setMotion(Model *, Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void monkeyBody_showEmotion(Owner *, Name *);
Target MonkeyGround_construct(Vec);
void Puppet_setPosition(Model *, u128 *);
void monkeyBody_findTriangle(Owner *, s32);

/* Plays the dance walk motion and moves the monkey 25 units forward during twice the length of the motion, then ends. */
s32 monkey_DanceWalkProcess_update(Action *p)
{
    Owner *owner = p->owner;
    Model *m = owner->model;
    if (p->elapsed < 0.0f) {
        p->elapsed = 0.0f;
        Local name;
        name.n.lo = D_00705490.lo;
        name.n.hi = D_00705490.hi;
        if (Puppet_setMotion(m, &name.n, 0, 0, 0.0f))
            Puppet_applyMotions(m);
        f32 time = Puppet_getMotionLength(m, 0, 0);
        p->start = m->pos;
        Vec dir = (Vec)m->dir;
        p->duration = time + time;
        Vec amount = __builtin_mips5900_vmulf(15, dir, 25.0f, dir);
        p->end = __builtin_mips5900_vadd(15, p->start, amount, p->start);
        name.n.lo = D_007054B0.lo;
        name.n.hi = D_007054B0.hi;
        monkeyBody_showEmotion(owner, &name.n);
    }
    p->elapsed += game_pictureTime;
    if (p->elapsed < p->duration) {
        Vec v = blend(p->start, p->end, p->elapsed / p->duration);
        u128 point = MonkeyGround_construct(v).point;
        Puppet_setPosition(m, &point);
        return 0;
    }
    monkeyBody_findTriangle(owner, 0);
    return 2;
}
}

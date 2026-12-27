#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { u128 lo, hi; };
struct Settings {
    u8 pad[0x20];
    Name name;
    u8 pad40[0x44];
    f32 scale;
    u8 pad88[8];
    f32 speed;
};
struct Model { u8 pad[0x40]; s128 pos; Vec dir; };
struct Owner {
    u8 pad[0x14];
    Model *model;
    u8 pad18[8];
    void **target;
    u8 pad24[0x2E];
    bool active;
};
struct Action {
    void *vt;
    Owner *owner;
    u8 pad[0x10];
    Settings *settings;
    s128 dir;
    u8 pad30[0x40];
    s128 target;
    f32 elapsed, duration, travel;
    void *hit;
};
struct Result { Vec point; void *object; };

static inline Vec setY(Vec v, f32 y)
{
    Words low;
    /* matching device: pair Y with the original X without widening the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}

/* matching device: vf0.w supplies the constant one for the reciprocal square root. */
register Vec unit asm("vf0");

static inline Vec squaredLength(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    return __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
}

static inline Vec normalize(Vec v)
{
    Vec temp;
    /* matching device: transfer the copy for the length calculation first. */
    asm volatile("qmtc2 %1,%0" : "=j"(temp) : "r"(v));
    /* matching device: load both copies before squaring the first. */
    asm("" : "+j"(temp) : "j"(v));
    Vec sq = squaredLength(temp);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    Vec out = __builtin_mips5900_vmulf(15, v, inv, v);
    /* matching device: keep the sum of squares live through the scale. */
    asm("" : "+j"(out) : "j"(sq));
    return out;
}

static inline f32 length(Vec v)
{
    f32 x;
    /* matching device: extract the low word of the sum of squares. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(squaredLength(v)));
    return __builtin_sqrtf(x);
}

extern "C" {
extern f32 game_pictureTime;
s32 Puppet_setMotion(Model *, Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
s128 navTriangle_followLine(void *, s128, s128, void **);
Words MonkeyGround_findSmoothly(Result *, Words);
void Puppet_setPosition(void *, s128 *);

extern const Name D_00704B40;
u8 Puppet_isOnScreen(void *, s32);
s128 senses_getTarget(void **);
void Puppet_setDirection(s32, s128);
void *monkeyBody_findTriangle(Owner *, void *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);

/* Second step of a melee attack: rushes at the target with a shout while the attack motion plays, not beyond the edge
 * of the navigation mesh. */
s32 monkey_MeleeProcess_strike(Action *p)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    Name name;
    if (p->elapsed < 0.0f) {
        if (!Puppet_isOnScreen(model, 0))
            return 2;
        owner->active = true;
        s128 target = senses_getTarget(owner->target);
        p->target = target;
        Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)model->pos, (Vec)target);
        Vec flat = setY(delta, 0.0f);
        /* matching device: preserve the normalized direction in s1 across the calls. */
        register Vec dir asm("s1") = normalize(flat);
        Puppet_setDirection((s32)model, (s128)dir);
        p->dir = (s128)dir;
        if (Puppet_setMotion(model, &p->settings->name, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        f32 time = Puppet_getMotionLength(model, 0, 0);
        Settings *settings = p->settings;
        p->duration = time * settings->scale;
        p->elapsed = 0.0f;
        s128 start = model->pos;
        f32 distance = settings->speed * p->duration;
        Vec offset = __builtin_mips5900_vmulf(15, dir, distance, dir);
        s128 end = (s128)__builtin_mips5900_vadd(15, (Vec)start, offset, (Vec)start);
        void *map = monkeyBody_findTriangle(p->owner, 0);
        if (map) {
            Vec hit = (Vec)navTriangle_followLine(map, start, end, &p->hit);
            Vec path = __builtin_mips5900_vsub(15, hit, (Vec)start, hit);
            p->travel = p->duration * length(path) / distance;
        } else {
            p->travel = 0.0f;
            p->hit = 0;
        }
        s128 pos = model->pos;
        name = D_00704B40;
        sound_playAt(&name, pos, 64, 64, 0, 0, 0, 1.0f);
    }
    p->elapsed += game_pictureTime;
    if (p->elapsed < p->duration) {
        if (p->elapsed < p->travel) {
            f32 step = p->settings->speed * game_pictureTime;
            if (p->elapsed < 0.134f) {
                f32 t = p->elapsed * 7.462686f;
                step *= t * t;
            }
            Vec offset = __builtin_mips5900_vmulf(15, model->dir, step, model->dir);
            Vec end = __builtin_mips5900_vadd(15, (Vec)model->pos, offset, (Vec)model->pos);
            /* matching device: reuse the position register for the sum. */
            asm("" : "+j"(end) : "j"(offset));
            Result result;
            s128 point = (s128)MonkeyGround_findSmoothly(&result, (Words)end);
            Puppet_setPosition(model, &point);
        }
        return 0;
    }
    return 2;
}
}

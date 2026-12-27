#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { s128 lo, hi; };
struct Settings {
    u8 pad[0x20];
    Name name;
    /* matching device: read as a vector to keep the settings loads in order. */
    Words kind;
    u8 pad50[0x34];
    f32 duration, strength;
    u8 pad8C[4];
    f32 speed;
};
struct Model { u8 pad[0x40]; s128 pos; };
struct Owner {
    u8 pad[0x14];
    Model *model;
    u8 pad18[8];
    void **target;
    u8 pad24[0xC];
    void *map;
    u8 pad34[0x1E];
    bool active;
};
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(s128 direction, s128 position, f32 strength, s128 key, s64 serial)
        : direction(direction), position(position), strength(strength), key(key), serial(serial) {}
};
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of effects_playScaled. */
struct Handle {
    u16 id, generation;
    Handle(const Handle &h) : id(h.id), generation(h.generation) {}
};
struct Action {
    void *vt;
    Owner *owner;
    Settings *settings;
    Message hit;
    Vec start, end;
    void *entry;
    s32 sound;
    f32 elapsed;
};
struct Result { Vec point; void *object; };
static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec setY(Vec v, f32 y)
{
    Words low;
    /* matching device: pair Y with the original X without widening the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* matching device: vf0.w supplies the constant one for the reciprocal square root. */
register Vec unit asm("vf0");

static inline Vec normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    sq = __builtin_mips5900_vmulf(15, v, inv, v);
    return sq;
}

/* matching device: inline the first flag test to narrow only the shifted bit. */
static inline bool cancelled(s32 flags)
{
    return flags & 1;
}

extern "C" {
extern f32 game_pictureTime;
s32 Puppet_setMotion(Model *, Name *, s32, s32, f32) throw();
void Puppet_applyMotions(Model *) throw();
f32 Puppet_getMotionLength(Model *, s32, s32) throw();
s128 navTriangle_followLine(void *, s128, s128, void **) throw();
u128 Vector_withHeight(u128, f32) throw();
Words MonkeyGround_findSmoothly(Result *, Words) throw();
void Puppet_setPosition(void *, s128 *) throw();

/* matching device: the stored names are read as vectors, so the reads stay behind the message stores. */
struct SourceName { Words lo, hi; };
extern const SourceName D_00704CD0, D_00704CF0;
void *monkeyBody_findTriangle(Owner *, void *) throw();
Handle effects_playScaled(const Name &, s128, s128) throw();
f32 fastCos(f32) throw();
void Puppet_setAngle(void *, f32) throw();

extern s64 D_006A2F28;
u8 Puppet_isOnScreen(void *, s32) throw();
s128 senses_getTarget(void **) throw();
Words MonkeyGround_find(Result *, Words) throw();
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32) throw();
s32 SHandle_isAlive(s32) throw();
void sound_stop(s32, u8) throw();

static inline Name copyName(const SourceName &name)
{
    Name copy;
    copy.lo = (s128)name.lo;
    copy.hi = (s128)name.hi;
    return Name(copy);
}

static inline s32 playSound(const SourceName &name, s128 position)
{
    Name copy;
    copy.lo = (s128)name.lo;
    copy.hi = (s128)name.hi;
    return sound_playAt(&copy, position, 64, 64, 0, 0, 0, 1.0f);
}

/* Whirls the monkey towards the target for the time given in the attack settings, slowing down, and fades the sound in
 * the second half. */
s32 monkey_SpinAttackProcess_update(Action *p, s32 flags)
{
    Result result;
    Owner *owner = p->owner;
    Model *model = owner->model;
    if (cancelled(flags) || bool((flags >> 1) & 1)) {
        monkeyBody_findTriangle(owner, p->entry);
        owner->active = false;
        return 1;
    }
    if (p->elapsed < 0.0f) {
        if (!Puppet_isOnScreen(model, 0))
            return 2;
        owner->active = true;
        if (Puppet_setMotion(model, &p->settings->name, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        Puppet_getMotionLength(model, 0, 0);
        p->elapsed = 0.0f;
        p->start = (Vec)model->pos;
        if (owner->map) {
            Vec target = (Vec)senses_getTarget(owner->target);
            s128 start = (s128)p->start;
            Vec delta = __builtin_mips5900_vsub(15, target, (Vec)start, target);
            Vec dir = normalize(delta);
            Vec velocity = __builtin_mips5900_vmulf(15, dir, p->settings->speed, dir);
            Vec distance = __builtin_mips5900_vmulf(15, velocity, p->settings->duration, velocity);
            Vec offset = setY(distance, 0.0f);
            Vec end = __builtin_mips5900_vadd(15, (Vec)start, offset, (Vec)start);
            s128 clipped = navTriangle_followLine(owner->map, start, (s128)end, &p->entry);
            p->end = (Vec)clipped;
            p->end = (Vec)MonkeyGround_find(&result, (Words)clipped);
        } else {
            p->end = p->start;
        }
        Vec start = p->start;
        Vec delta = __builtin_mips5900_vsub(15, p->end, start, p->end);
        Vec dir = normalize(delta);
        p->hit = Message((s128)dir, 0, p->settings->strength, (s128)p->settings->kind, D_006A2F28++);
        effects_playScaled(copyName(D_00704CD0), (s128)start, m2c_ee_vec4_bits(2.0f, 2.0f, 2.0f, 1.0f));
        p->sound = playSound(D_00704CF0, (s128)p->start);
        return 0;
    }
    f32 t = -fastCos((p->elapsed / p->settings->duration + 1.0f) * 1.5707964f);
    Puppet_setAngle(model, p->settings->duration * t * 37.699112f);
    Vec v = blend(p->start, p->end, t);
    u128 adjusted = Vector_withHeight((u128)v, getY((Vec)model->pos));
    s128 point = (s128)MonkeyGround_findSmoothly(&result, (Words)adjusted);
    Puppet_setPosition(model, &point);
    p->elapsed += game_pictureTime;
    if ((SHandle_isAlive(p->sound) & 0xFF) && p->settings->duration * 0.5f < p->elapsed)
        sound_stop(p->sound, 1);
    if (p->elapsed < p->settings->duration)
        return 0;
    monkeyBody_findTriangle(owner, p->entry);
    owner->active = false;
    return 2;
}
}

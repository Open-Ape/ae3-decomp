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
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165518. */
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
extern f32 D_00635488;
s32 func_00276B68(Model *, Name *, s32, s32, f32) throw();
void func_002767F4(Model *) throw();
f32 func_002773D4(Model *, s32, s32) throw();
s128 func_004C1B3C(void *, s128, s128, void **) throw();
u128 func_0047DACC(u128, f32) throw();
Words func_00312E68(Result *, Words) throw();
void func_00276234(void *, s128 *) throw();

/* matching device: the stored names are read as vectors, so the reads stay behind the message stores. */
struct SourceName { Words lo, hi; };
extern const SourceName D_00704CD0, D_00704CF0;
void *func_0030FFD0(Owner *, void *) throw();
Handle func_00165518(const Name &, s128, s128) throw();
f32 func_0036DBF4(f32) throw();
void func_00276598(void *, f32) throw();

extern s64 D_006A2F28;
u8 func_00275ED4(void *, s32) throw();
s128 func_003167D4(void **) throw();
Words func_00312CB8(Result *, Words) throw();
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32) throw();
s32 func_0037052C(s32) throw();
void func_003622A8(s32, u8) throw();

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
    return func_0036252C(&copy, position, 64, 64, 0, 0, 0, 1.0f);
}

s32 func_0055AB00(Action *p, s32 flags)
{
    Result result;
    Owner *owner = p->owner;
    Model *model = owner->model;
    if (cancelled(flags) || bool((flags >> 1) & 1)) {
        func_0030FFD0(owner, p->entry);
        owner->active = false;
        return 1;
    }
    if (p->elapsed < 0.0f) {
        if (!func_00275ED4(model, 0))
            return 2;
        owner->active = true;
        if (func_00276B68(model, &p->settings->name, 0, 0, 0.0f))
            func_002767F4(model);
        func_002773D4(model, 0, 0);
        p->elapsed = 0.0f;
        p->start = (Vec)model->pos;
        if (owner->map) {
            Vec target = (Vec)func_003167D4(owner->target);
            s128 start = (s128)p->start;
            Vec delta = __builtin_mips5900_vsub(15, target, (Vec)start, target);
            Vec dir = normalize(delta);
            Vec velocity = __builtin_mips5900_vmulf(15, dir, p->settings->speed, dir);
            Vec distance = __builtin_mips5900_vmulf(15, velocity, p->settings->duration, velocity);
            Vec offset = setY(distance, 0.0f);
            Vec end = __builtin_mips5900_vadd(15, (Vec)start, offset, (Vec)start);
            s128 clipped = func_004C1B3C(owner->map, start, (s128)end, &p->entry);
            p->end = (Vec)clipped;
            p->end = (Vec)func_00312CB8(&result, (Words)clipped);
        } else {
            p->end = p->start;
        }
        Vec start = p->start;
        Vec delta = __builtin_mips5900_vsub(15, p->end, start, p->end);
        Vec dir = normalize(delta);
        p->hit = Message((s128)dir, 0, p->settings->strength, (s128)p->settings->kind, D_006A2F28++);
        func_00165518(copyName(D_00704CD0), (s128)start, m2c_ee_vec4_bits(2.0f, 2.0f, 2.0f, 1.0f));
        p->sound = playSound(D_00704CF0, (s128)p->start);
        return 0;
    }
    f32 t = -func_0036DBF4((p->elapsed / p->settings->duration + 1.0f) * 1.5707964f);
    func_00276598(model, p->settings->duration * t * 37.699112f);
    Vec v = blend(p->start, p->end, t);
    u128 adjusted = func_0047DACC((u128)v, getY((Vec)model->pos));
    s128 point = (s128)func_00312E68(&result, (Words)adjusted);
    func_00276234(model, &point);
    p->elapsed += D_00635488;
    if ((func_0037052C(p->sound) & 0xFF) && p->settings->duration * 0.5f < p->elapsed)
        func_003622A8(p->sound, 1);
    if (p->elapsed < p->settings->duration)
        return 0;
    func_0030FFD0(owner, p->entry);
    owner->active = false;
    return 2;
}
}

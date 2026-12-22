/* Applies a contact between the action in self and target, then starts the reaction, sounds and effects. */
/* matching device: the folder's -mvu0-use-vf1-vf31 enables the vector registers; -fno-gcse keeps the repeated tests of
   the answer. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Inferred from the contact query, hit message and animation updates. */
typedef float Vec __attribute__((vector_size(16)));
struct Message { s128 direction, point; f32 power; s128 key; s64 serial; };
struct Target;
struct VTable {
    void *pad[2];
    void **(*parts)(Target *, s128);
    void *gap[3];
    s32 (*hit)(Target *, Target *, s32, Message *);
};
struct Target { VTable *vt; u8 pad[0x2C]; Vec position;  u8 gap[8]; s32 kind; };
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x110];
    f32 dx, dy;
    Vec velocity, velocity1, velocity2;
    f32 ax, ay, pad248, height, height1, height2;
    u8 pad258[0x178];
    u8 sound[0xBC];
    s32 flags;
    u8 pad490[0x3C0];
    u8 special;
};
struct End { Vec pos; f32 radius; };
struct Action;
struct Callbacks { void *pad[7]; void (*finish)(Action *, s32); };
struct Action {
    Callbacks *vt;
    s32 pad04;
    s64 serial;
    Target *source;
    f32 power;
    s32 pad18, flags, pad20;
    End *start, *end;
    Actor *actor;
    u8 pad30[0x10];
    s128 point; Vec direction;
};
struct Hits { s32 pad, count; u8 gap[8]; };
struct Motion { u8 pad[0x30]; f32 time; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Model { u8 pad[8]; Node *node; };
struct Name { s128 key[2]; };
struct Handle { u16 id, generation; };
struct Random;

/* matching device: use VU0 and the unit W component of vf0. */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 scale) { return __builtin_mips5900_vmulf(15, v, scale, v); }

static inline Vec setY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: merge Y without changing the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

#ifdef VERSION_SCPS_15096
/* A random number between the two limits. */
static inline f32 range(f32 low, f32 high)
{
    Vec r;
    f32 x;
    /* matching device: the draw from the VU0 random number register (1.0 to 2.0) is volatile, so nothing moves
       across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, unit, 8, r);
    /* matching device: read the low word of the lanes as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return low + (high - low) * x;
}
#endif

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: read the low word through a general register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(s128 v) { return getX((Vec)m2c_ee_prot3w(v)); }

static inline Vec dot(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* The X and Y pair is packed before the Z and W pair. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
}

extern "C" {
extern s128 D_00713260, D_00713270;
extern const char D_00713280[], D_00713298[], D_007132B0[], D_007132C8[];
extern const char D_007132D8[], D_007132E8[], D_007132F8[], D_00713310[];
#ifdef VERSION_SCPS_15096
extern f32 D_00697000, D_00697008, D_0069700C;
#else
extern f32 D_00697004, D_00697008;
#endif
extern Random D_00698E48;
s32 func_00221668(s32);
/* matching device: the point and the center are declared as s128; the definition takes and returns float vectors. */
s128 func_003518D8(Action *, Vec, s128, f32);
void *func_00221644();
void func_0028565C(Hits *, Vec, Vec, void *, s32, f32);
void func_0044BE94(Hits *);
f32 func_0036F548(Random *, f32, f32);
s32 func_0036F508(Random *, s32, s32);
s32 func_0020C62C(void *, Vec, s128, f32, f32);
s32 func_00350988();
s32 func_00343800(Actor *);
/* matching device: the quadword is passed as a float vector. */
s128 func_0047DACC(Vec, f32);
/* matching device: the result is used as a model pointer. */
Model *func_00344D90(Actor *);
void func_00344FF8(Actor *, s32);
void func_00345570(Actor *, f32);
void func_00345370(Actor *);
f32 func_0057F64C(f32);
/* matching device: the direction is a float vector and the mode is a curve function. */
void func_003452F8(Actor *, Vec, f32 (*)(f32), f32, f32);
/* matching device: the result is used as a text pointer. */
const char *func_00349680();
void func_00349B50(void *, const char *);
void func_00349B70(void *, const char *, f32);
void func_0035AB88(Name *, const char *);
/* matching device: the last vector is declared as a float vector; the definition takes it as s128. */
void *func_00165494(Handle *, Name *, s128, s128, Vec);
void func_0020C0F8(f32, f32, f32, f32);
/* matching device: the last vector is declared as a float vector; the definition takes it as s128. */
void func_00346480(Actor *, s32, s128, Vec);

s32 func_00351B74(Action *self, Target *target, s32 arg)
{
    Message message;
    Hits hits;
    Handle handle;
    Name name;

    Actor *actor = self->actor;
    if (!target || func_00221668((s32)target))
        return 0;

    Vec a = self->start->pos, b = self->end->pos;
    Vec center = scaled(add(a, b), 0.5f);
    s128 pos = *(s128 *)&target->position;
    s128 middle = (s128)center;
    f32 y = getY(middle) * 0.5f + getY(pos) * 0.5f;
    Vec u = scaled(center, 0.4f);
    Vec v = scaled((Vec)pos, 0.6f);
    Vec rough = add(u, v);
    s128 point = func_003518D8(self, setY(rough, y + 4.0f), middle, 8.0f);
    Target *source = self->source;
    Vec level = setY(sub((Vec)point, source->position), 0.0f);
    Vec length = dot(level);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, length, 1));
    Vec dir = scaled(level, q);
    self->point = point;
    /* The flag is read before the direction is stored. */
    u8 special = actor->special;
    self->direction = dir;
    s128 key = special ? D_00713260 : (s128)0;
    f32 power = self->power;
    message.direction = (s128)dir;
    message.point = point;
    message.power = power;
    message.key = key;
    message.serial = self->serial;

    /* matching device: keep the contact result in the stack slot read after the query. */
    s32 result = 0;
    if (power <= 0.0f) {
        f32 radius = self->start->radius;
        Vec first = self->start->pos;
        Vec second = self->end->pos;
        func_0028565C(&hits, first, second, func_00221644(), 8, radius);
        s32 outcome = 2;
        if (result < hits.count)
            outcome = 0;
        result = outcome;
        func_0044BE94(&hits);
    } else {
        result = target->vt->hit(target, source, arg, &message);
    }

    s32 status = result;
    if ((status ^ 1) == 0 || (status ^ 2) == 0) {
        s32 strong = self->power >= 15.0f;
        void **parts = target->vt->parts(target, D_00713270);
        if (parts) {
            for (s32 i = 0; i < 2; i++) {
                void *part = parts[i];
                if (part) {
                    Vec push = strong ? scaled(dir, func_0036F548(&D_00698E48, 2.0f, 3.0f)) : dir;
                    func_0020C62C(part, push, point, 0.0f, self->power * 0.099999994f);
                }
            }
        }
        Vec relative = sub((Vec)pos, self->source->position);
        f32 squared = getX(dot(setY(relative, 0.0f)));
        f32 distance = __builtin_sqrtf(squared);
        f32 weight = (30.0f - distance) * 0.049999997f;
        f32 clipped = weight >? 0.0f;
        weight = clipped <? 1.0f;
        f32 speed = weight * 1.5f + 1.0f;
        f32 base = 0.1f;
        bool mode3 = func_00350988() == 3;
        bool mode6 = func_00350988() == 6;
        s32 active = func_00343800(actor);
        if ((result ^ 1) != 0)
            weight *= 0.5f;
        s32 variant = func_0036F508(&D_00698E48, 0, 2);
        s32 reaction = 3;
        if (self->power != 0.0f) {
            if (mode3) {
                reaction = variant + 4;
                if (active) {
                    reaction = variant + 2;
                    Vec offset = setY(scaled(actor->facing, 0.5f), 0.0f);
                    Vec moved = add(actor->velocity, offset);
                    actor->velocity = moved;
                    Vec flat = (Vec)func_0047DACC(moved, 0.0f);
                    actor->velocity1 = actor->velocity2 = actor->velocity = flat;
                    actor->dx = actor->dy = 0.0f;
                    f32 height = actor->height + 0.5f;
                    actor->height1 = actor->height2 = actor->height = height;
                    actor->ax = actor->ay = 0.0f;
                }
            } else {
                reaction = variant + (s32)(weight * 4.0f) + 6;
                if (strong && !mode6) {
                    reaction += func_0036F508(&D_00698E48, 6, 9);
                    speed *= 3.0f;
                }
                if (func_00343800(actor))
                    reaction -= 3;
            }
        }
#ifdef VERSION_SCPS_15096
        f32 time = func_00344D90(actor)->node->motion->time * D_00697008 * D_0069700C + 0.25f;
        func_00344D90(actor)->node->motion->time = time * D_00697000 / D_0069700C;
#else
        f32 time = func_00344D90(actor)->node->motion->time * D_00697008 + 0.25f;
        func_00344D90(actor)->node->motion->time = time * D_00697004;
#endif
        func_00344FF8(actor, reaction);
        if (mode3)
            func_00345570(actor, 0.5f);
        else if (func_00343800(actor))
            func_00345570(actor, 0.3f);
        else if (target->kind == 5)
            func_00345370(actor);
        else
            func_003452F8(actor, dir, func_0057F64C, -speed, speed * 0.07f);

        if ((result ^ 1) == 0) {
            const char *effect = func_00349680();
            f32 size = 1.0f;
            if (func_00350988() == 1) {
                func_00349B50(actor->sound, D_00713280);
                func_00349B50(actor->sound, D_00713298);
                effect = D_007132B0;
#ifdef VERSION_SCPS_15096
                size = range(0.8f, 1.0f);
#else
                size = func_0036F548(&D_00698E48, 0.8f, 1.0f);
#endif
            } else if (mode3) {
                effect = D_007132C8;
#ifdef VERSION_SCPS_15096
                size = range(2.0f, 3.0f);
#else
                size = func_0036F548(&D_00698E48, 2.0f, 3.0f);
#endif
                func_00349B50(actor->sound, D_007132D8);
                func_00349B70(actor->sound, D_007132E8, 0.75f);
            } else if (mode6) {
                effect = D_007132F8;
                func_00349B50(actor->sound, D_007132E8);
                func_00349B50(actor->sound, D_00713310);
#ifdef VERSION_SCPS_15096
                size = range(1.0f, 1.5f);
#else
                size = func_0036F548(&D_00698E48, 1.0f, 1.5f);
#endif
            } else {
                func_00349B50(actor->sound, D_007132E8);
#ifdef VERSION_SCPS_15096
                size = range(1.3f, 1.5f);
#else
                size = func_0036F548(&D_00698E48, 1.3f, 1.5f);
#endif
                if (func_00350988() == 7) {
                    weight = 0.0f;
                    size = 1.0f;
                    speed = 0.1f;
                    base = 0.05f;
                }
            }
            func_0035AB88(&name, effect);
            func_00165494(&handle, &name, point, pack(size, size, size, 0.0f), dir);
            func_0020C0F8(base + weight * 0.1f + speed * 0.02f, 2.0f, 0.3f, 0.0f);
        }
        if ((result ^ 1) == 0)
            actor->flags |= 0x2000;
        else if (!(self->flags & 2))
            func_00346480(actor, 8, point, dir);
        self->vt->finish(self, result);
        return 1;
    }
    if ((status ^ 3) == 0) {
        if (!(self->flags & 2))
            func_00346480(actor, 2, point, dir);
        self->vt->finish(self, result);
    }
    return 0;
}
}

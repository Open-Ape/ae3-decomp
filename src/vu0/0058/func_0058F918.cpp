/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* matching device: a separate type for the search shape keeps its store independent of the state fields. */
enum Shape { SHAPE_CONE = 4 };
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the attack table, the actor calls and the state updates. */
struct Move {
    const char *key;
    s32 layer, unknown;
    f32 angle, speed, duration;
    s32 kind;
    u8 pad[12];
    s32 voice;
    const char *first, *second;
    const char *sound;
};
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    Vec facing;
    u8 padF0[0x3D0 - 0xF0];
    u8 sound[4];
};
struct Target { u8 pad[0x10]; Vec position; };
struct Targets { s32 pad; Target **items; s32 count; };
struct Owner {
    u8 pad[0x90];
    Targets targets;
    u8 pad9C[0xA4 - 0x9C];
    s32 level, kind;
    const char *first, *second;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    u8 pad30[0x40 - 0x30];
    s128 direction;
    s32 move, step;
    u8 pad58;
    bool done;
    u8 pad5A[6];
    s64 serial;
};
struct Cone { s128 origin, direction; Shape kind; f32 range, angle, width; };
struct Blend { f32 start, end, rate; };
struct Name { s128 text[2]; Blend blend; };
struct Track { u8 pad[0x40]; s32 active; };
struct Layer { u8 pad[0x140]; Track *track; };
struct Info { u8 pad[0x48]; s32 type; };

/* matching device: insert Y with pextlw to keep the scalar in its integer register. */
static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

static inline Vec dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalize(Vec v)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot(v, v), 1));
    v = __builtin_mips5900_vmulf(15, v, inverse, v);
    return v;
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word for transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
}

/* matching device: func_003452F8 takes a 128-bit integer and a curve function here; its own file takes a float vector and a word. */
extern "C" {
extern const Move D_006B23B8[];
extern s64 D_006A2F28;
s32 func_0033CD88(Actor *, s32);
void func_003531A4(Targets *, Cone *, s32, s32);
Target *func_00352DA4(Targets *, s32);
Info *func_00352868(Target *);
void func_00355A50(Vec *, s128, f32);
f32 func_0057F64C(f32);
f32 func_003317FC(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
void func_00346380(Actor *, s32, s128);
void func_0031ADC4(Blend *, f32, f32);
void func_00350F54(Name *, const char *, Blend *);
void *func_00344DA0(Actor *);
Layer *func_0031AF8C(void *, Name *, s32, f32);
void func_003296F8(Owner *);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline void setNext(Owner *owner, const char *first, const char *second)
{
    owner->first = first;
    owner->second = second;
}

extern "C" s32 func_0058F918(Action *self, s32 index)
{
    Actor *actor = self->actor;
    if (index == -1)
        return func_0033CD88(actor, 8);

    self->move = index;
    const Move *move = &D_006B23B8[index];
    Targets *targets = &self->owner->targets;
    f32 zero = 0.0f;
    s128 origin = setY(actor->position, actor->height);
    Cone cone;
    cone.kind = SHAPE_CONE;
    cone.angle = move->angle * 0.017453291f;
    cone.width = zero;
    cone.direction = self->direction;
    cone.range = 40.0f;
    cone.origin = origin;
    func_003531A4(targets, &cone, 1, 1);
    Target *target = func_00352DA4(targets, 0);
    if (target) {
        Vec delta = __builtin_mips5900_vsub(15, target->position, (Vec)origin, unit);
        s128 flat = setY((s128)delta, zero);
        Vec heading = normalize((Vec)flat);
        self->direction = (s128)heading;
#ifdef VERSION_SCPS_15096
        if (func_00352868(target)->type == 5) {
            self->move = 4;
            move = &D_006B23B8[4];
        }
#else
        if (func_00352868(target) && func_00352868(target)->type == 5) {
            self->move = 4;
            move = &D_006B23B8[4];
        }
#endif
    }
    self->serial = nextSerial();
    self->owner->kind = move->kind;
    func_00355A50(&actor->facing, self->direction, 20.943947f);
    f32 speed = move->speed;
    f32 (*ease)(f32);
    if (self->owner->level > 0) {
        speed *= 1.5f;
        ease = func_0057F64C;
    } else {
        ease = func_003317FC;
    }
    Vec direction = (Vec)self->direction;
    if (getX(dot(actor->facing, direction)) < -0.2f)
        speed *= 0.5f;
    func_003452F8(actor, (s128)direction, ease, speed, move->duration);
    func_00346380(actor, 1, self->direction);
    Name name;
    Blend blend;
    const Move *current = &D_006B23B8[self->move];
    func_0031ADC4(&blend, 1.0f, 2.0f);
    func_00350F54(&name, current->key, &blend);
    func_0031AF8C(func_00344DA0(actor), &name, move->layer, 1.0f)->track->active = 1;
    func_003296F8(self->owner);
    func_003497A8(actor->sound, move->voice);
    func_00349B50(actor->sound, move->sound);
    setNext(self->owner, move->first, move->second);
    self->step = 0;
    self->done = false;
    return 0;
}

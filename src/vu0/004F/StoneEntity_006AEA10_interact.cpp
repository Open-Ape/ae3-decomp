#include "game/entity/StoneEntity_006AEA10.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline V normalize(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline V negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Entry { Entity *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
/* matching device: the same as Hit, with quadwords instead of vectors, so that it gets its own place on the stack. */
struct HitWords {
    u128 direction;
    u128 position;
    f32 power;
    u128 kind;
    s64 serial;
};
/* onHit: its results are more than true and false here (1: hit, 3: it reflects the shot). */
struct Methods {
    void *pad[6];
    s32 (*notify)(Entity *, Entity *, s32, const Hit *);
};
struct Message {
    Entity *owner;
    u128 position, velocity, direction;
    Message(Entity *o, u128 p, u128 v, u128 d) : owner(o), position(p), velocity(v), direction(d) {}
};

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, V, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(void *, u32, Message);
void Entity_kill(Entity *);
void func_0028552C(List *, u128, f32, Entity *, u8);
void func_0044BE94(List *);
void func_004F8C60(StoneEntity_006AEA10 *, V);
extern volatile u64 D_006A2F28;

static inline u64 nextSerial()
{
    /* matching device: the volatile read orders this load after the part load, and the pin keeps the result in t2. */
    u64 next = *(volatile u64 *)&D_006A2F28;
    register u64 serial asm("t2") = next;
    ++next;
    *(u64 *)&D_006A2F28 = next;
    return serial;
}

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void StoneEntity_006AEA10_interact(StoneEntity_006AEA10 *self)
{
    if (!self->active)
        return;
    List list;
    s32 impact = 0;
    s32 found = 0;
    Entity *last = 0;
    Entity *source = self->source;
    u128 center = (u128)self->location;
    func_0028552C(&list, center, self->params->radius, source, 4);
    for (s32 i = 0; i < list.count; ++i) {
        Entity *target = list.entries[i].target;
        if (target == self)
            continue;
        /* matching device: the volatile read keeps the part load ahead of the serial load. */
        s32 part = *(volatile s32 *)&list.entries[i].part;
        StoneEntity_006AEA10Params *params = self->params;
        Methods *methods = *(Methods **)target;
        u128 direction = (u128 &)self->direction;
        f32 power = params->power;
        u128 position = (u128 &)self->location;
        u128 item = params->hitKind;
        u64 id = nextSerial();
        HitWords hit;
        hit.direction = direction;
        hit.kind = item;
        hit.position = position;
        hit.power = power;
        hit.serial = id;
        s32 result = methods->notify(target, self, part, (const Hit *)&hit);
        if ((result ^ 1) == 0) {
            impact = found = 1;
            self->link.target = last = list.entries[i].target;
        }
        if ((result ^ 3) == 0) {
            found = 1;
            last = list.entries[i].target;
        }
    }
    if (impact) {
        Handle out;
        Pair pair = (const Pair &)self->params->hitEffect;
        func_00238C80(&out, (u128 &)self->location, &pair, negate(self->direction), self->params->scale);
        pair = (const Pair &)self->params->hitSound;
        func_00238D48((u128)self->location, &pair);
        Message message(self, (u128)self->location, (u128)self->velocity, (u128 &)self->direction);
        func_00239494(&self->link, 2, message);
        self->active = 0;
        Entity_kill(self);
    } else if (found) {
        if (!self->effectDone) {
            Handle out;
            Pair pair = (const Pair &)self->params->bounceEffect;
            func_00238C80(&out, (u128)self->location, &pair, (V)(u128 &)self->direction, self->params->scale);
            pair = (const Pair &)self->params->bounceSound;
            func_00238D48((u128)self->location, &pair);
            self->effectDone = true;
        }
        V delta = __builtin_mips5900_vsub(15, self->previous, last->position, self->previous);
        func_004F8C60(self, normalize(delta));
        self->active = 0;
    } else if (self->hitWall) {
        if (!self->effectDone) {
            Handle out;
            Pair pair = (const Pair &)self->params->bounceEffect;
            func_00238C80(&out, (u128 &)self->location, &pair, negate(self->wallNormal), self->params->scale);
            pair = (const Pair &)self->params->bounceSound;
            func_00238D48((u128)self->location, &pair);
            self->effectDone = true;
        }
        Message message(self, (u128)self->location, (u128)self->velocity, (u128 &)self->wallNormal);
        if (self->bounces == 0 && self->active == 1)
            func_00239494(&self->link, 3, message);
        self->active = 0;
    }
    func_0044BE94(&list);
}
}

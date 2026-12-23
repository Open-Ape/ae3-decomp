// ReturnBulletEntity_interact: collects what a moving object touches, offers each target a hit, and reacts to the
// last accepted one.
#include "game/entity/ReturnBulletEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline V Negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, v);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline V Normalize(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
/* onHit: its results are more than true and false here (1: hit, 3: it reflects the shot). */
struct TargetMethods {
    void *pad[6];
    s32 (*hit)(Entity *, Entity *, s32, const Hit *);
};
struct Entry { Entity *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
struct Message {
    Entity *owner;
    u128 position;
    V velocity, direction;
};

static inline bool Is(s32 value, s32 wanted) { return value == wanted; }

extern "C" {
void func_0028552C(List *, u128, f32, void *, u8);
void func_0044BE94(List *);
/* matching device: the direction is passed as a float vector; the definition takes u128. */
Handle *func_00238C80(Handle *, u128, Pair *, V, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(void *, u32, Message);
void Entity_kill(Entity *);

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void ReturnBulletEntity_interact(ReturnBulletEntity *self)
{
    if (!self->active)
        return;
    bool found = false;
    List list;
    Hit hit;
    Entity *source = self->source;
    func_0028552C(&list, (u128)self->location, self->params->radius, source, 4);
    for (s32 i = 0; i < list.count; ++i) {
        Entity *target = list.entries[i].target;
        if (target == self || target == self->source || target->kind == ENTITY_SHOT)
            continue;
        s32 part = list.entries[i].part;
        /* Read every field of the hit before storing any of them. */
        f32 power = self->params->power;
        u128 name = self->params->hitKind;
        V direction = Normalize(self->direction);
        u128 position = (u128)self->location;
        u64 key = self->serial;
        (u128 &)hit.direction = (u128)direction;
        (u128 &)hit.position = position;
        hit.power = power;
        hit.kind = name;
        hit.serial = key;
        s32 result = (*(TargetMethods **)target)->hit(target, self, part, &hit);
        if (Is(result, 1) || Is(result, 3) || Is(result, 2)) {
            found = true;
            self->link.target = list.entries[i].target;
        }
    }
    if (found) {
        Handle out;
        Pair pair = (const Pair &)self->params->hitEffect;
        func_00238C80(&out, (u128 &)self->location, &pair, Negate(self->direction),
                      self->params->scale);
        pair = (const Pair &)self->params->hitSound;
        func_00238D48((u128)self->location, &pair);
        Message message;
        message.owner = self;
        message.position = (u128 &)self->location;
        message.velocity = __builtin_mips5900_vmulf(15, self->direction, self->speed, self->direction);
        message.direction = self->direction;
        func_00239494(&self->link, 2, message);
        Entity_kill(self);
    }
    func_0044BE94(&list);
}
}

#include "game/entity/MissileEntity.h"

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
struct Message {
    Entity *owner;
    s128 position;
    s128 velocity, direction;
};

extern "C" {
Handle *func_00238C80(Handle *, s128, Pair *, V, f32);
s32 func_00238D48(s128, Pair *);
void func_00239494(void *, u32, Message);
void Entity_kill(Entity *);
void func_0028552C(List *, s128, f32, Entity *, u8);
void func_0044BE94(List *);
extern s8 D_0072D410;
extern u32 D_0072D408;
void func_0020AE18(u32 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void MissileEntity_interact(MissileEntity *self)
{
    List list;
    Hit hit;
    s32 found = 0;
    Entity *source = self->source;
    s128 center = (s128)self->location;
    func_0028552C(&list, center, self->params->radius, source, 4);
    for (s32 i = 0; i < list.count; ++i) {
        if (!D_0072D410) {
            func_0020AE18(&D_0072D408, 6, 4, 3, 2, 5, 0, 0, 0);
            D_0072D410 = 1;
        }
        Entity *target = list.entries[i].target;
        if (target == self)
            continue;
        if ((D_0072D408 & (1 << target->kind)) == 0)
            continue;
        s32 part = list.entries[i].part;
        f32 power = self->params->power;
        s128 item = self->params->hitKind;
        V direction = normalize(self->direction);
        s128 position = (s128)self->location;
        u64 id = self->serial;
        (s128 &)hit.direction = (s128)direction;
        (s128 &)hit.position = position;
        hit.power = power;
        hit.kind = item;
        hit.serial = id;
        s32 result = target->onHit(self, part, &hit);
        if (result) {
            self->link.target = list.entries[i].target;
            found = 1;
        }
    }
    if (found) {
        Handle out;
        Pair pair = (const Pair &)self->params->hitEffect;
        func_00238C80(&out, (s128 &)self->location, &pair, negate(self->direction), self->params->scale);
        pair = (const Pair &)self->params->hitSound;
        func_00238D48((s128)self->location, &pair);
        Message message;
        message.owner = self;
        message.position = (s128 &)self->location;
        message.velocity = (s128)__builtin_mips5900_vmulf(15, self->direction, self->speed, self->direction);
        message.direction = (s128)self->direction;
        func_00239494(&self->link, 2, message);
        Entity_kill(self);
    } else if (self->hitWall) {
        Handle out;
        Pair pair = (const Pair &)self->params->hitEffect;
        func_00238C80(&out, (s128)self->location, &pair, (V)(s128 &)self->wallNormal, self->params->scale);
        pair = (const Pair &)self->params->hitSound;
        func_00238D48((s128)self->location, &pair);
        Message message;
        message.owner = self;
        message.position = (s128)self->location;
        message.velocity = (s128)__builtin_mips5900_vmulf(15, self->direction, self->speed, self->direction);
        message.direction = (s128 &)self->wallNormal;
        func_00239494(&self->link, 3, message);
        Entity_kill(self);
    }
    func_0044BE94(&list);
}
}

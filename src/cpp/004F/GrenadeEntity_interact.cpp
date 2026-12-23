#include "game/entity/GrenadeEntity.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack the scalar lanes before combining the two halves. */
static inline Vec pair(f32 hi, f32 lo)
{
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(hi), "r"(lo));
    return result;
}

struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Entry { Entity *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
extern "C" u64 D_006A2F28;
/* matching device: the same as Hit, with quadwords instead of vectors, so that it gets its own place on the stack. */
struct NewHit {
    u128 direction;
    u128 position;
    f32 power;
    u128 kind;
    s64 serial;
    NewHit(u128 d, u128 p, f32 s, u128 k, s32 part)
    {
        u64 value = D_006A2F28;
        /* matching device: keep the old serial in t3. */
        register u64 serial asm("t3") = value;
        /* matching device: read the hit part before the serial is advanced. */
        asm("" : "+r"(value) : "r"(part));
        D_006A2F28 = value + 1;
        direction = d;
        kind = k;
        position = p;
        power = s;
        this->serial = serial;
    }
};
struct Message {
    Entity *owner;
    u128 position, velocity, direction;
};

extern "C" {
/* matching device: these prototypes use the local layouts and differ from the definitions in type names only. */
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(void *, u32, Message);
void Entity_kill(Entity *);
void func_0028552C(List *, u128, f32, Entity *, u8);
void func_0044BE94(List *);
s32 func_001651E4(Handle *);
void func_00165220(Handle *);

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void GrenadeEntity_interact(GrenadeEntity *self)
{
    if (self->timeLeft < 0.0f) {
        List list;
        func_0028552C(&list, (u128)self->location, self->params->blastRadius, self, 4);
        for (s32 i = 0; i < list.count; ++i) {
            Entity *target = list.entries[i].target;
            if (target == self)
                continue;
            /* matching device: read the hit part straight into its argument register. */
            register s32 part asm("a2") = list.entries[i].part;
            Vec high = pair(0.0f, 0.0f);
            NewHit hit((u128)__builtin_mips5900_ppacw(high, high), (u128 &)self->location, self->params->power,
                       self->params->hitKind, part);
            target->onHit(self, part, (const Hit *)&hit);

            self->link.target = list.entries[i].target;
            Message message;
            u128 position = (u128)self->location;
            Vec up = __builtin_mips5900_ppacw(high, pair(1.0f, 0.0f));
            message.owner = self;
            message.position = position;
            message.velocity = (u128)up;
            message.direction = (u128)up;
            func_00239494(&self->link, 2, message);
        }
        Handle out;
        Pair params = (const Pair &)self->params->blastEffect;
        Vec up = __builtin_mips5900_ppacw(pair(0.0f, 0.0f), pair(1.0f, 0.0f));
        func_00238C80(&out, (u128 &)self->location, &params, (u128)up, self->params->scale);
        params = (const Pair &)self->params->blastSound;
        func_00238D48((u128)self->location, &params);
        Entity_kill(self);
        if (func_001651E4((Handle *)self->trail))
            func_00165220((Handle *)self->trail);
        func_0044BE94(&list);
    }
}
}

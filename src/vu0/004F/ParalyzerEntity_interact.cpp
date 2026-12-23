#include "game/entity/ParalyzerEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack the scalar lanes before combining the two halves. */
static inline Vec packPair(f32 hi, f32 lo)
{
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(hi), "r"(lo));
    return result;
}

static inline V normalize(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Entry { Entity *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
struct Message {
    Entity *owner;
    u128 position;
    V velocity, direction;
};
struct Handler;
struct Actions { void *pad[4]; s32 (*start)(Handler *, s32, s32, s32); };
struct Handler { Actions *methods; };

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(void *, u32, Message);
void func_0044BE94(List *);
s32 isPlayer(Entity *);
Entity *getPlayer();
void func_0028565C(List *, u128, u128, f32, Entity *, u8);
extern u128 D_006E9EE0;

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void ParalyzerEntity_interact(ParalyzerEntity *self)
{
    if (self->caught == 1)
        return;
    List list;
    func_0028565C(&list, (u128)self->start, (u128)self->tip, self->params->radius, self, 4);
    for (s32 i = 0; i < list.count; ++i) {
        if (!isPlayer(list.entries[i].target))
            continue;

        Entity *player = getPlayer();
        Handler *handler = (Handler *)player->query(D_006E9EE0);
        if (!handler)
            continue;
        s32 action = self->params->action;
        self->caught = handler->methods->start(handler, 1, 2, action);
        if (self->caught == 1) {
            Handle out;
            Vec up = __builtin_mips5900_ppacw(packPair(0.0f, 0.0f), packPair(1.0f, 0.0f));
            Pair pair = (const Pair &)self->params->hitEffect;
            func_00238C80(&out, (u128 &)self->start, &pair, (u128)up, self->params->radius);
            pair = (const Pair &)self->params->hitSound;
            func_00238D48((u128)self->start, &pair);

            self->link.target = list.entries[i].target;
            Message message;
            u128 position = (u128)self->start;
            V velocity = normalize(self->direction);
            message.direction = normalize(self->direction);
            message.owner = self;
            message.position = position;
            message.velocity = velocity;
            func_00239494(&self->link, 2, message);
        }
    }
    func_0044BE94(&list);
}
}

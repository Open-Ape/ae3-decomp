#include "common.h"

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

/* Layout and field names inferred from the parameter copies and calls. */
struct Obj;
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Entry { Obj *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
struct Queue { u8 pad[8]; u32 type; Obj *target; void *listener; };
struct Message {
    Obj *owner;
    u128 position;
    V velocity, direction;
};
struct Manager;
struct Handler;
struct Lookup { void *pad[2]; Handler *(*lookup)(Manager *, u128); };
struct Actions { void *pad[4]; s32 (*start)(Handler *, s32, s32, s32); };
struct Manager { Lookup *methods; };
struct Handler { Actions *methods; };
struct Params {
    u8 pad00[0x40];
    Pair first;
    u8 pad60[0xA0];
    Pair second;
    u8 pad120[0x70];
    f32 radius;
    u8 pad194[0x4];
    s32 action;
};
struct Obj {
    u8 pad00[0x60];
    u128 previous;
    u8 pad70[0x10];
    u128 position;
    u8 pad90[0x10];
    V velocity;
    u8 padB0[0x8];
    u8 active;
    u8 padB9[0x3];
    Params *params;
    u8 padC0[0x4];
    Queue queue;
};

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(Queue *, u32, Message);
void func_0044BE94(List *);
s32 func_00221668(Obj *);
Manager *func_00221644();
void func_0028565C(List *, u128, u128, Obj *, u8, f32);
extern u128 D_006E9EE0;

void func_004FA4C8(Obj *self)
{
    if (self->active == 1)
        return;
    List list;
    func_0028565C(&list, self->position, self->previous, self, 4, self->params->radius);
    for (s32 i = 0; i < list.count; ++i) {
        if (!func_00221668(list.entries[i].target))
            continue;

        Manager *manager = func_00221644();
        Handler *handler = manager->methods->lookup(manager, D_006E9EE0);
        if (!handler)
            continue;
        s32 action = self->params->action;
        self->active = handler->methods->start(handler, 1, 2, action);
        if (self->active == 1) {
            Handle out;
            Vec up = __builtin_mips5900_ppacw(packPair(0.0f, 0.0f), packPair(1.0f, 0.0f));
            Pair pair = self->params->first;
            func_00238C80(&out, self->position, &pair, (u128)up, self->params->radius);
            pair = self->params->second;
            func_00238D48(self->position, &pair);

            self->queue.target = list.entries[i].target;
            Message message;
            u128 position = self->position;
            V velocity = normalize(self->velocity);
            message.direction = normalize(self->velocity);
            message.owner = self;
            message.position = position;
            message.velocity = velocity;
            func_00239494(&self->queue, 2, message);
        }
    }
    func_0044BE94(&list);
}
}

#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the spark states of this actor. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    s128 facing;
    u8 padF0[0x580 - 0xF0];
    s128 muzzle;
};
struct Targets { s32 pad; Actor **items; s32 count; };
struct Event;
struct EventMethods { u8 pad[4]; void (*reset)(Event *); };
struct Event { EventMethods *methods; s32 value; };
struct Owner {
    u8 pad[0x34];
    Targets targets;
    u8 pad40[0x50 - 0x40];
    Event event;
};
struct Spot { s128 position; f32 radius; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    u8 pad30[0x3C - 0x30];
    s32 delay;
    u8 pad40[8];
    u64 serial;
    Spot spot;
};
struct Cone { s128 origin, direction; s32 kind; f32 range, angle, width; };
struct Reach { f32 range, effect; };
/* matching device: the integer view keeps the table copy ahead of the owner's event fields. */
union Bands { Reach reach[3]; s32 bits[6]; };
struct TaskList;
struct Task { const void *methods; u8 pad[0x20]; Spot *spot; void *world; bool done; };

/* matching device: insert Y with pextlw to keep the scalar in its integer register. */
static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s32 least(s32 a, s32 b)
{
    s128 low;
    s32 word;
    /* matching device: take the packed minimum and sign extend its low word. */
    asm("pminw %0,%1,%2" : "=r"(low) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=r"(word) : "r"(low));
    return word;
}

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

static inline Vec normalize(Vec v)
{
    Vec dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}
}

extern "C" {
extern const u8 D_006B3C30[];
extern f32 D_00635484, D_00635488;
extern void *D_00697CF0;
extern TaskList *D_00697CF8;
void func_003531A4(Targets *, Cone *, s32, s32);
s32 func_00352868(Actor *);
void func_00588B70(Task *, void *, u64, f32, f32);
void func_0031C314(TaskList *, Task *);
}

static inline void strike(Action *self, Actor *actor, Actor *target, bool spark)
{
    Vec position = (Vec)target->position;
    /* The game computes this direction and does not use it. */
    normalize(__builtin_mips5900_vsub(15, position, (Vec)actor->muzzle, unit));
    Spot *spot = &self->spot;
    /* matching device: take the method table address before the branch so that its store comes last. */
    const void *methods = D_006B3C30;
    if (spark) {
        self->spot.position = (s128)position;
        self->spot.radius = 5.0f;
        Task *task = (Task *)operator new(0x30);
        f32 step = D_00635488;
        void *world = D_00697CF0;
        func_00588B70(task, world, self->serial, 6.0f, step);
        task->spot = spot;
        task->world = world;
        task->done = false;
        task->methods = methods;
        TaskList *list = D_00697CF8;
        func_0031C314(list, task);
    } else {
        self->delay = (s32)(D_00635484 * 0.12f);
    }
}

extern "C" void func_005884B4(Action *self, s32 level, bool spark)
{
    Bands bands = { { { 30.0f, 6.0f }, { 30.0f, 12.0f }, { 30.0f, 20.0f } } };
    Actor *actor = self->actor;
    Owner *owner = self->owner;
    Reach *reach = &bands.reach[least(level, 2)];
    owner->event.value = 0;
    owner->event.methods->reset(&owner->event);
    Owner *holder = self->owner;
    s128 facing = actor->facing;
    s128 origin = setY(actor->position, actor->height);
    Cone cone;
    cone.origin = origin;
    cone.direction = facing;
    cone.kind = 4;
    cone.range = reach->range;
    cone.angle = 3.14159226f;
    cone.width = 0.0f;
    Targets *targets = &holder->targets;
    func_003531A4(targets, &cone, -1, 1);
    /* matching device: test the count through the owner and set the index before the test. */
    s32 i = 0;
    if (holder->targets.count <= i)
        return;
    do {
        Actor *target = targets->items[i];
        if (func_00352868(target))
            strike(self, actor, target, spark);
        i++;
    } while (i < targets->count);
}

#include "common.h"

/* Constructor. Layouts are inferred from the stores; the message is the 80-byte record of boss_ManagerPink_onDebugCircle, as in the
   sibling at monkey_BlowProcess_construct. The state holds the function and adjustment of the first step. */
struct State {
    s32 function;
    /* matching device: keep the read of the second word from the stack copy. */
    volatile s32 adjustment;
};
/* matching device: fields reached through a union keep their order against every other access. */
template <class T> union Ordered { T value; u8 raw[sizeof(T)]; };

/* matching device: as a struct member, the counter is read after the stores through the unions. */
struct Counter { u64 next; };

struct Source {
    u8 pad0[0x40];
    Ordered<u128> position;
    u8 pad50[0x38];
    f32 strength;
};
struct Message {
    u128 direction;
    u128 position;
    f32 strength;
    u128 key;
    u64 serial;
};
struct Action {
    const void *vt;
    void *owner;
    State state;
    Ordered<void *> task;
    /* matching device: volatile orders this clear between the two words of the state. */
    volatile s32 next;
    Ordered<Source *> source;
    Message message;
    u8 pad70[0x10];
    f32 time;
    u8 pad84[8];
    s32 f8C;
};

extern "C" {
extern Counter D_006A2F28;
extern const State D_00704B20, D_00704B28;
extern const u8 monkey_MeleeProcess_vtable[];

/* Prepares a melee attack with kind and power of its hit; it begins with the turn, or strikes at once when it answers
 * a blow of the player. */
void monkey_MeleeProcess_construct(Action *self, void *owner, Source *source, bool moving)
{
    self->vt = monkey_MeleeProcess_vtable;
    self->owner = owner;
    State *to = &self->state;
    State state;
    if (moving)
        state = D_00704B20;
    else
        state = D_00704B28;
    self->task.value = 0;
    s32 adjustment = state.adjustment;
    self->next = 0;
    to->adjustment = adjustment;
    self->source.value = source;
    to->function = state.function;
    f32 strength = source->strength;
    u128 key = source->position.value;
    self->message.key = key;
    u64 serial = D_006A2F28.next++;
    self->message.direction = 0;
    self->message.strength = strength;
    self->message.position = 0;
    self->message.serial = serial;
    self->time = -1.0f;
    self->f8C = 0;
}
}

#include "common.h"

/* Constructor of the plain variant of the action at monkey_MeleeProcess_construct. Layouts are inferred from the stores; the message is
   the 80-byte record of boss_ManagerPink_onDebugCircle. The state holds the function and adjustment of the first step. */
struct State { s32 function, adjustment; };
/* matching device: reading the vector through a union orders the load against the stores around it. */
union Vector { u128 q; f32 f[4]; };
/* matching device: writing the serial through a union orders the store after the two clears. */
union Serial { u64 value; u32 word[2]; };

struct Source {
    u8 pad0[0x40];
    Vector position;
    u8 pad50[0x38];
    f32 strength;
};
struct Message {
    u128 direction, position;
    f32 strength;
    u128 key;
    Serial serial;
};
struct Action {
    const void *vt;
    void *owner;
    State state;
    void *task, *next;
    Source *source;
    Message message;
    void *f70; /* type is a guess: its clear does not wait for the int stores */
};

extern "C" {
extern u64 D_006A2F28;
extern const State D_00704B70;
extern const u8 monkey_BlowProcess_vtable[];

/* Prepares a blow on the spot with kind and power of its hit; it begins with the turn to the target. */
void monkey_BlowProcess_construct(Action *self, void *owner, Source *source)
{
    self->owner = owner;
    self->vt = monkey_BlowProcess_vtable;
    State state = D_00704B70;
    self->state = state;
    self->task = 0;
    self->next = 0;
    self->source = source;
    f32 strength = source->strength;
    u128 key = source->position.q;
    u64 serial = D_006A2F28++;
    self->message.strength = strength;
    self->message.key = key;
    self->message.direction = 0;
    self->f70 = 0;
    self->message.position = 0;
    self->message.serial.value = serial;
}
}

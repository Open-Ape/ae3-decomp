#include "common.h"

typedef struct {
    /* matching device: reload the first state word before clearing the next field. */
    volatile s32 first;
    s32 second;
} State;

typedef struct {
    f32 times[8];
    s32 count;
} KeyTimes;

/* Inferred from the allocation at 0030CA8C and the key-time lookup at offset 0x1C. */
typedef struct {
    void *vt;
    void *owner;
    State state;
    /* matching device: order this clear after the state reload. */
    volatile s32 field10;
    s32 field14;
    u8 *target;
    KeyTimes keys;
    f32 time;
    u8 pad44[0x2C];
    s32 flag;
} Action;

extern u8 monkey_BerserkProcess_vtable[];
extern const State D_00704C10, D_00704C18;
void MotionTriggers_construct(KeyTimes *, s32);

/* Prepares a berserk attack; it begins with the turn, or with the lunge when it answers a blow of the player. */
void monkey_BerserkProcess_construct(Action *self, void *owner, u8 *target, u8 on)
{
    State tmp;
    State *state = &self->state;
    s32 first;

    /* matching device: keep the owner live across the table address calculation. */
    __asm__("" : "+r"(owner) : : "memory");
    self->vt = monkey_BerserkProcess_vtable;
    self->owner = owner;
    tmp = on ? D_00704C10 : D_00704C18;
    self->target = target;
    first = tmp.first;
    self->field10 = 0;
    state->second = tmp.second;
    self->field14 = 0;
    state->first = first;
    MotionTriggers_construct(&self->keys, (s32)(target + 0x20));
    self->time = -1.0f;
    self->flag = 0;
}

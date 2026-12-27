#include "common.h"

/* Constructor. Layout inferred from the stores; the message is the 80-byte record of boss_ManagerPink_onDebugCircle. The state holds
   the function and adjustment of the next step; the two words are always copied together. */
struct State { s32 word[2]; };
struct Actor { u8 pad[0x20]; void *control; u8 pad24[0x20]; f32 f44, f48, f4C; };
struct Message {
    u128 direction, position;
    f32 strength;
    u128 key;
    u64 serial;
};
struct Action {
    const void *vt;
    Actor *actor;
    void *source;
    void *fallback;
    bool noSource;
    s32 f14;
    void *f18;
    bool f1C;
    State state;
    void *f28;
    s32 f2C;
    bool ready, flag31, flag32;
    Message message;
    void *f90;
};

extern u64 D_006A2F28;
extern "C" {
extern const u8 monkey_NormalProcess_vtable[];
extern const State D_00704DF0, D_00704DF8, D_00704E00, D_00704E08;
s32 senses_getAlarm(void *);
void senses_reset(void *, s32);
void monkey_NormalProcess_construct(Action *self, Actor *actor, void *source, void *fallback, s32 value, s32 mode);
}

/* Writes the next step through a copy that stays on the stack. */
#define SET_STATE(first, second, value)            \
    do {                                           \
        first = value;                             \
        self->state.word[0] = first.word[0];       \
        self->state.word[1] = first.word[1];       \
        second.word[0] = first.word[0];            \
        second.word[1] = first.word[1];            \
    } while (0)

/* Prepares the normal behaviour with its three path sequences; the last value sets a calm, alarmed or hurt beginning,
 * 0 leaves it to the mood of the monkey. */
void monkey_NormalProcess_construct(Action *self, Actor *actor, void *source, void *fallback, s32 value, s32 mode)
{
    State state = {{0, 0}};
    State copy;
    f32 zero = 0.0f;
    self->actor = actor;
    self->vt = monkey_NormalProcess_vtable;
    bool noSource = source == 0;
    if (!source) source = fallback;
    self->source = source;
    self->fallback = fallback;
    /* matching device: hold the flag in its register until the state is cleared. */
    __asm__("" : "+r"(noSource) : "m"(state));
    self->f14 = value;
    self->noSource = noSource;
    self->f18 = 0;
    self->f1C = value == 0;
    self->state = state;
    self->f28 = 0;
    self->f2C = 0;
    self->ready = false;
    self->flag31 = false;
    self->flag32 = false;
    self->message.strength = zero;
    self->message.direction = 0;
    self->message.position = 0;
    self->message.key = 0;
    u64 serial = D_006A2F28++;
    self->message.serial = serial;
    self->f90 = 0;
    /* The first path exchanges the source and copy slots of the state on the stack. */
    if (mode == 0) {
        if (actor->f48 <= zero || zero < actor->f4C) {
            SET_STATE(state, copy, D_00704DF0);
        } else if (senses_getAlarm(actor->control) == 1) {
            self->ready = true;
            SET_STATE(copy, state, D_00704DF8);
        } else {
            SET_STATE(copy, state, D_00704E00);
        }
    } else if (mode == 1) {
        SET_STATE(copy, state, D_00704E00);
    } else if (mode == 2) {
        self->ready = true;
        SET_STATE(copy, state, D_00704DF8);
    } else if (mode == 3) {
        SET_STATE(copy, state, D_00704DF8);
    } else if (mode == 4) {
        self->ready = true;
        Message message;
        message.strength = 1.0f;
        message.direction = 0;
        message.position = 0;
        message.key = 0;
        message.serial = D_006A2F28++;
        self->message = message;
        void *control = actor->control;
        actor->f44 = zero;
        senses_reset(control, 1);
        SET_STATE(copy, state, D_00704E08);
    }
}

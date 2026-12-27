#include "common.h"

/* matching device: -fno-cse-skip-blocks loads the constant 1 again for the second mode test. */

/* Constructor. Layout inferred from the stores; the task at +0x38 is the one of monkey_CoveredProcess_construct. The state holds the
   function and adjustment of the next step; the two words are always copied together. */
struct State { s32 word[2]; };
struct Name { u128 lo, hi; };
struct Character { u8 pad[0x3B8]; s32 slot; };
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[8]; Character *character; u8 padC[8]; Body *body; };
enum Mode { MODE_0, MODE_1, MODE_2, MODE_3 };
struct Action {
    const void *vt;
    Actor *actor;
    void *target;
    void *fC;
    bool empty;
    void *f14;
    Mode mode;
    u128 pos;
    State state;
    void *task;
    void *f3C;
    bool started;
    u128 direction;
    u128 position;
    f32 f70;
    u128 key;
    u64 serial;
    u8 pad98[8];
    u8 missing;
};

extern u64 D_006A2F28;
extern "C" {
extern const u8 monkey_MgsProcess_vtable[];
extern const char D_00707CF0[];
extern const State D_00707CD0, D_00707CD8, D_00707CE0, monkey_MgsProcess_Step_Patrol;
int sprintf(char *, const char *, ...);
void *getGameValues(void);
void Octaword_fromText(Name *, const char *);
s32 Variables_getNumber(void *, Name *);
void monkey_MgsProcess_construct(Action *self, Actor *actor, void *target, void *f14, Mode mode);
}

/* Constructor of the process of a guard in Mesal Gear Solid; it begins with patrol, hunt, ride or fall by mode, and
 * notes whether its dog tag is still missing. */
void monkey_MgsProcess_construct(Action *self, Actor *actor, void *target, void *f14, Mode mode)
{
    State state = {{0, 0}};
    self->actor = actor;
    self->vt = monkey_MgsProcess_vtable;
    self->target = target;
    self->fC = 0;
    self->empty = target == 0;
    self->f14 = f14;
    self->mode = mode;
    self->pos = actor->body->pos;
    self->state = state;
    self->task = 0;
    self->f3C = 0;
    self->started = false;
    self->direction = 0;
    self->position = 0;
    self->f70 = 0;
    self->key = 0;
    u64 serial = D_006A2F28++;
    self->serial = serial;

    s32 result = 0;
    u8 *missing = &self->missing;
    if (mode != MODE_1) {
        char text[32];
        Name key;
        sprintf(text, D_00707CF0, actor->character->slot);
        void *table = getGameValues();
        Octaword_fromText(&key, text);
        result = (Variables_getNumber(table, &key) & 0xFF) ^ 1;
    }
    *missing = result;

    /* The first path exchanges the source and copy slots of the state on the stack. */
    State copy;
    if (self->mode == MODE_1) {
        state = D_00707CD0;
        self->state.word[0] = state.word[0];
        self->state.word[1] = state.word[1];
        copy.word[0] = state.word[0];
        copy.word[1] = state.word[1];
    } else if (self->mode == MODE_2) {
        copy = D_00707CD8;
        self->state.word[0] = copy.word[0];
        self->state.word[1] = copy.word[1];
        state.word[0] = copy.word[0];
        state.word[1] = copy.word[1];
    } else if (self->mode == MODE_3) {
        copy = D_00707CE0;
        self->state.word[0] = copy.word[0];
        self->state.word[1] = copy.word[1];
        state.word[0] = copy.word[0];
        state.word[1] = copy.word[1];
    } else {
        copy = monkey_MgsProcess_Step_Patrol;
        self->state.word[0] = copy.word[0];
        self->state.word[1] = copy.word[1];
        state.word[0] = copy.word[0];
        state.word[1] = copy.word[1];
    }
}

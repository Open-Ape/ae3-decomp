#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
typedef struct State State;
struct State { struct { void (*unused)(State *); void (*destroy)(State *); } *vt; };
typedef struct { void *vt, *owner; State *state; s128 pos; u8 active; } Action;
extern "C" {
void Puppet_setDirection(s32, s128);
void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, Name *, s32, s32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);
State *monkeyProcess_createNotice(void *);
void monkeyBody_setMood(void *, s32);
s32 monkeyTask_update(void *, s32, u8, u8);
int senses_getAlarm(char *);
void senses_reset(void **, s32);
int senses_getSearches(char *);
u8 senses_isSuspicious(char *);
void senses_giveUpSearch(void **);
extern const Name D_00705320;

/* The owner, position and state pointer are inferred from their uses in the calls. */
s32 monkey_CaptainProcess_update(Action *self, s32 arg)
{
    void *owner = self->owner;
    char *manager = M2C_FIELD(owner, char **, 0x20);
    void *body = M2C_FIELD(owner, void **, 0x14);
    s32 active;

    if (senses_getAlarm(manager) == 1 && senses_isSuspicious(manager)) {
        senses_giveUpSearch((void **)manager);
        if (senses_getSearches(manager) >= 3) {
            senses_reset((void **)manager, 0);
            monkeyBody_setMood(owner, 0);
            self->active = 0;
        }
    }
    active = senses_getAlarm(manager);
    if (active == 1 && !self->active) {
        State *next;
        self->pos = M2C_FIELD(body, s128 *, 0x50);
        next = monkeyProcess_createNotice(owner);
        if (self->state)
            self->state->vt->destroy(self->state);
        self->state = next;
        monkeyBody_setMood(owner, 0);
        self->active = active;
    }
    State **slot = &self->state;
    if (*slot && monkeyTask_update(slot, arg, 0, 0))
        Puppet_setDirection((s32)body, self->pos);
    if (!self->state) {
        Name name;
        name = D_00705320;
        if (Puppet_setMotion(body, &name, 0, 0, 0.0f))
            Puppet_applyMotions(body);
        Puppet_getMotionLength(body, 0, 0);
    }
    return 0;
}
}

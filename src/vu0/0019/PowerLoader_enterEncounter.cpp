#include "common.h"
#include "game/enemies/PowerLoader.h"

extern const void *PowerLoader_EncounterAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&PowerLoader_EncounterAnimContinuation_vtable) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

typedef float v4sf __attribute__((vector_size(16)));

struct Name {
    char s[32];
} __attribute__((aligned(16)));

struct Body {
    u8 pad[0x40];
    v4sf pos;
    u8 pad50[0xC8 - 0x50];
    f32 angle;
};

extern "C" void powerLoader_playSound(const Name &, v4sf, f32);
extern "C" v4sf PowerLoader_getPlayerPoint(PowerLoader *);
extern "C" void Puppet_turnTo(Body *, v4sf);

/* Starts the encounter animation, plays the alert sound and turns toward the player. */
extern "C" int PowerLoader_enterEncounter(PowerLoader *self)
{
    static Handler handler;
    self->unknown_6ED = 1;
    State *state = (State *)&self->state;
    state->item = ((Table *)self->table)->get(5);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    self->handler = &handler;
    enemy_ActionMachine_dispatch((u8 *)&self->steps, 3);
    v4sf pos = self->body->pos;
    Name name = { "COM3_Hakkenn" };
    powerLoader_playSound(name, pos, 1.0f);
    self->body->angle = 6.2831855f;
    v4sf v = PowerLoader_getPlayerPoint(self);
    v4sf d;
    Puppet_turnTo(self->body, __builtin_mips5900_vsub(15, v, self->body->pos, d));
    return 0;
}

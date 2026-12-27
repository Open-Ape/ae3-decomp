#include "common.h"
#include "game/enemies/enemy_Butanko.h"

extern const void *enemy_Butanko_EncounterAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_Butanko_EncounterAnimContinuation_vtable) {}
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

struct Name { u128 first, second; };
extern "C" Name Octaword_fromText(const char *) throw();

struct Body {
    u8 pad[0x40];
    u128 pos;
    u8 pad50[0xC8 - 0x50];
    f32 angle;
};
struct Info {
    u8 pad[0xC];
    const char *name;
};

extern "C" void butanko_playSound(const Name &, u128, f32);
extern "C" v4sf enemy_Butanko_getPlayerPoint(enemy_Butanko *);
extern "C" void Puppet_turnTo(Body *, v4sf);

/* Plays the encounter sound and animation, turns toward the player and records the target point. */
extern "C" int enemy_Butanko_enterEncounter(enemy_Butanko *self)
{
    static Handler handler;
    u128 pos = ((Body *)self->body)->pos;
    Name name = Octaword_fromText(((Info *)self->info)->name);
    butanko_playSound(name, pos, 1.0f);
    State *state = (State *)&self->state;
    state->item = ((Table *)self->table)->get(5);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    self->action = &handler;
    enemy_ActionMachine_dispatch((u8 *)&self->steps, 3);
    ((Body *)self->body)->angle = 6.2831855f;
    v4sf v = enemy_Butanko_getPlayerPoint(self);
    v4sf d;
    Puppet_turnTo((Body *)self->body, __builtin_mips5900_vsub(15, v, (v4sf)((Body *)self->body)->pos, d));
    *(v4sf *)&self->hit = enemy_Butanko_getPlayerPoint(self);
    return 0;
}

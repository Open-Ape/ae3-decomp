#include "common.h"
#include "game/enemies/enemy_Thief.h"
struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    f32 timer;
    bool flag, pad29, active;
};
extern "C" int enemy_ActionMachine_dispatch(void *, int);

/* Starts the destruction animation without installing a follow-up action. */
extern "C" int enemy_Thief_enterDestruction(enemy_Thief *self)
{
    Table *table = (Table *)self->table;
    State *state = (State *)(&self->state);
    state->item = table->get(11);
    state->flag = 0;
    state->active = 1;
    state->timer = 0;
    *(int *)&self->second = 0;
    enemy_ActionMachine_dispatch(&self->steps, 3);
    return 0;
}

#include "common.h"

extern const void *GroundContinuation_IgnoreDamageSpinEnd_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&GroundContinuation_IgnoreDamageSpinEnd_vtable) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct Link {
    u8 pad[0x10];
    void *state;
};
struct Params {
    u8 pad[0x14];
    Link *link;
    Table *table;
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);
extern "C" void enemy_Flash_begin(void *, f32);

/* Starts the flash and the SPIN motion of a hit enemy without anything to follow; nothing in the program calls it. */
extern "C" int GroundBehavior_requestFlashAndDamageSpin(u8 *p)
{
    Handler handler;
    enemy_ActionMachine_dispatch(p + 0x4F8, 1);
    *(Link **)(p + 0x184) = (*(Params **)(p + 8))->link;
    enemy_Flash_begin(p + 0x180, 0.75f);
    enemy_ActionMachine_dispatch(p + 0x4F8, 3);
    Params *params = *(Params **)(p + 8);
    Table *table = params->table;
    params->link->state = p + 0x28;
    *(Link **)(p + 0x24) = params->link;
    State *state = (State *)(p + 0x20);
    state->item = table->get(27);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    *(Handler **)(p + 0x42C) = &handler;
    enemy_ActionMachine_dispatch(p + 0x4C8, 3);
    return 0;
}

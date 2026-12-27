#include "common.h"
#include "game/enemies/PowerLoader.h"

extern const void *PowerLoader_DestructionTimerContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&PowerLoader_DestructionTimerContinuation_vtable) {}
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
struct Sub {
    u8 pad[0xA2];
    bool flag;
    u8 padA3;
    s32 count;
};
extern "C" void Puppet_play(Sub *, void *, s32, s32);
extern "C" void *getGameValues(void);
extern "C" void Variables_setNumber(void *, void *, s32);

/* Starts a destruction timer with a count of 25 and a 0.1-second interval, requests motion 2 and records the
 * destruction in the game variables. */
extern "C" int PowerLoader_enterDestruction(PowerLoader *p)
{
    static Handler handler;
    Sub *s = (Sub *)p->body;
    s->count = 0;
    s->flag = 0;
    Puppet_play((Sub *)p->body, ((Table *)p->table)->get(2), 0, 0);
    f32 k = 0.1f;
    p->unknown_5C8 = k;
    p->unknown_5C4 = k;
    p->unknown_5CC = 25;
    p->port5D0_value = &handler;
    enemy_ActionMachine_dispatch(&p->link608, 3);
    Variables_setNumber(getGameValues(), (u8 *)p + 0x2FF0, 1);
    return 0;
}

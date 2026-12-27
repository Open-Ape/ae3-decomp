#include "common.h"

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
    void *next;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);
extern "C" void enemy_Spin_begin(void *, int, int, f32, f32);
extern "C" void enemy_Flame_setActive(void *, u8);
extern "C" s32 enemySound_clearHandle(void *);

/* Starts the spinning dance and its animation, disabling any active flame and releasing its sound handle if still live. */
extern "C" int GroundBehavior_enterDance(u8 *p)
{
    enemy_ActionMachine_dispatch(p + 0x4EC, 1);
    *(Link **)(p + 0xF4) = (*(Params **)(p + 8))->link;
    enemy_Spin_begin(p + 0xF0, 0, 0, 0.0f, -25.132742f);
    *(s32 *)(p + 0x45C) = 0;
    enemy_ActionMachine_dispatch(p + 0x4EC, 3);
    Params *params = *(Params **)(p + 8);
    Table *table = params->table;
    params->link->state = p + 0x28;
    *(Link **)(p + 0x24) = params->link;
    State *state = (State *)(p + 0x20);
    state->item = table->get(25);
    state->next = 0;
    state->flag = 0;
    state->active = 1;
    *(s32 *)(p + 0x42C) = 0;
    enemy_ActionMachine_dispatch(p + 0x4C8, 3);
    /* matching device: keep the body pointer in a0 for the conditional call. */
    register u8 *body asm("a0") = *(u8 **)(p + 8);
    /* matching device: hold the base until the flag is read. */
    __asm__("" : "+r"(body));
    u8 enabled = body[0x8B8];
    body += 0x8B0;

    if (enabled) {
        enemy_Flame_setActive(body, 0);
        enemySound_clearHandle(*(u8 **)(p + 8) + 0x274);
    }
    return 0;
}

#include "common.h"
#include "game/enemies/enemy_Camera.h"

extern const void *enemy_Camera_EncounterAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_Camera_EncounterAnimContinuation_vtable) {}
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

struct Body {
    u8 pad[0x40];
    v4sf pos;
    u8 pad50[0xC8 - 0x50];
    f32 spin;
};
struct Mat {
    u8 pad[0x30];
    v4sf pos;
};
extern "C" Mat *EntityHandle_get(void *);
extern "C" void Puppet_turnTo(Body *, v4sf);

/* Starts the encounter animation and turns toward the target at one revolution per second, requesting Follow when the
 * animation ends. */
extern "C" int enemy_Camera_enterEncounter(enemy_Camera *p)
{
    static Handler handler;
    State *state = (State *)(&p->clip);
    state->item = ((Table *)p->table)->get(5);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    *(Handler **)&p->clip_time = &handler;
    enemy_ActionMachine_dispatch(&p->a5B8, 3);
    ((Body *)p->body)->spin = 6.2831855f;
    Mat *m = EntityHandle_get(&p->target);
    Puppet_turnTo((Body *)p->body, __builtin_mips5900_vsub(15, m->pos, ((Body *)p->body)->pos, m->pos));
    return 0;
}

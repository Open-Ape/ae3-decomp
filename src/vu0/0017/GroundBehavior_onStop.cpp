#include "common.h"
#include "game/enemies/GroundBehavior.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Table {
    u8 pad[0x38];
    void **entries;
    int size;
    void *get(int i) const { return i < size ? entries[i] : 0; }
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
struct Body {
    u8 pad[0x40];
    v4sf pos;
    u8 pad50[0xC8 - 0x50];
    f32 spin;
};
struct Owner {
    u8 pad[0x14];
    Body *body;
    u8 pad18[0x1A0 - 0x18];
    v4sf pos;
};

extern "C" int enemy_event_motion_Machine_dispatch(void *, int);
extern "C" void Puppet_turnTo(Body *, v4sf);

/* When an idle enemy has noticed its target, plays the FIND motion and turns toward the target; the behavior sequence
 * follows. */
extern "C" int GroundBehavior_onStop(GroundBehavior *self)
{
    enemy_event_motion_Machine_dispatch(&self->animation, 5);
    *(int *)&self->state_kind = 8;
    Params *params = *(Params **)&self->state_actor;
    Table *table = params->table;
    params->link->state = (u8 *)self + 0x3B8;
    void **out = (void **)(&self->state_item);
    *out = table->get(5);
    enemy_event_motion_Machine_dispatch(&self->animation, 4);
    Owner *o = *(Owner **)&self->actor;
    Body *b = o->body;
    v4sf d = __builtin_mips5900_vsub(15, o->pos, b->pos, o->pos);
    b->spin = 6.2831855f;
    Puppet_turnTo(b, d);
    return 0;
}

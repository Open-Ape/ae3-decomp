#include "common.h"
#include "game/enemies/enemy_MonkeyRobot.h"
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

/* Requests the third animation entry if available, otherwise a null entry, when the robot becomes dormant. */
extern "C" int enemy_MonkeyRobot_enterDormant(enemy_MonkeyRobot *self)
{
    Table *table = *(Table **)&self->unknown_B0;
    State *state = (State *)(&self->child4);
    state->item = table->get(2);
    state->flag = 0;
    state->active = 1;
    state->timer = 0;
    *(int *)&self->handler = 0;
    enemy_ActionMachine_dispatch(&self->steps, 3);
    return 0;
}

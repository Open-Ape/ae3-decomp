#include "common.h"
#include "game/enemies/enemy_Butanko.h"

struct Point {
    u128 q;
    Point(const Point &other) : q(other.q) {}
};

struct Frame {
    u8 pad[0x40];
    Point a, b;
};
struct State {
    u8 pad[0x1C];
    bool a, b;
};
extern u8 preference_enemy_debug, preference_hideAll;
extern "C" u128 enemy_Butanko_getPlayerPoint(enemy_Butanko *);
extern "C" void SightSensor_update(State *, const Point &, const Point &, const u128 *);

/* Refreshes Butanko's sight sensor and its debug display flag while idle. */
extern "C" int enemy_Butanko_updateIdle(enemy_Butanko *self)
{
    State *state = (State *)&self->unknown_73C;
    bool active = false;
    if (preference_enemy_debug)
        active = !preference_hideAll;
    self->state_a = active;
    self->state_b = true;
    Point b = ((Frame *)self->body)->b;
    Point a = ((Frame *)self->body)->a;
    u128 point = enemy_Butanko_getPlayerPoint(self);
    /* matching device: order point arguments in the call delay slot */
    register u128 *ptr asm("a3") = &point;
    asm("" : "+r"(ptr));
    SightSensor_update(state, a, b, ptr);
    return 0;
}

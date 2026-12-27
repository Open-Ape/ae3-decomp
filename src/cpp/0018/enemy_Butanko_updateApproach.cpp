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

/* Checks the player's position against the sight sensor and updates the pursuit target unless Butanko is in mode 2. */
extern "C" int enemy_Butanko_updateApproach(enemy_Butanko *self)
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
    /* matching device: register pin orders the point argument before the call */
    register u128 *ptr asm("a3") = &point;
    SightSensor_update(state, a, b, ptr);
    if (self->mode != 2)
        self->hit = enemy_Butanko_getPlayerPoint(self);
    return 0;
}

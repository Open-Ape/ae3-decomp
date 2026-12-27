#include "common.h"
#include "game/enemies/PowerLoader.h"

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
extern "C" u128 PowerLoader_getPlayerPoint(PowerLoader *);
extern "C" void SightSensor_update(State *, const Point &, const Point &, const u128 *);

/* Checks for the player from the loader's current position and facing during idle movement. */
extern "C" int PowerLoader_updateIdle(PowerLoader *self)
{
    State *state = (State *)&self->angle;
    bool active = false;
    if (preference_enemy_debug)
        active = !preference_hideAll;
    self->flag694 = active;
    self->flag695 = true;
    Point b = ((Frame *)self->body)->b;
    Point a = ((Frame *)self->body)->a;
    u128 point = PowerLoader_getPlayerPoint(self);
    /* matching device: order point arguments in the call delay slot */
    register u128 *ptr asm("a3") = &point;
    asm("" : "+r"(ptr));
    SightSensor_update(state, a, b, ptr);
    return 0;
}

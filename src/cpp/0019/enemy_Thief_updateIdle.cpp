#include "common.h"
#include "game/enemies/enemy_Thief.h"

typedef int v4si __attribute__((vector_size(16)));
struct X;

struct Point {
    u128 q;
    Point(const Point &other) : q(other.q) {}
    Point(u128 v) : q(v) {}
    Point() {}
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
extern "C" u128 entity_getNearestTargetPoint(void *track, u128 pos);
extern "C" void *enemyPoints_findContainingTriangle(void **target, v4si *pos);
extern "C" int zak_dro_Machine_dispatch(X *, int);
extern "C" void SightSensor_update(State *, const Point &, const Point &, const u128 *);

/* Checks the player against the ambush triangles to request an encounter, using the sight sensor instead when no
 * triangle list is available. */
extern "C" int enemy_Thief_updateIdle(enemy_Thief *self, X *task)
{
    State *state = (State *)&self->angle;
    Point v;

    if (self->target) {
        v.q = entity_getNearestTargetPoint(self->source, ((Frame *)self->body)->a.q);
        if (enemyPoints_findContainingTriangle((void **)self->target, (v4si *)&v.q)) {
            zak_dro_Machine_dispatch(task, 6);
        }
        return 0;
    }

    bool active = false;
    if (preference_enemy_debug) {
        active = !preference_hideAll;
    }

    void *track = self->source;
    self->state_a = active;
    self->state_b = true;

    Point point = entity_getNearestTargetPoint(track, ((Frame *)self->body)->a.q);
    Point b = ((Frame *)self->body)->b;
    Point a = ((Frame *)self->body)->a;
    SightSensor_update(state, a, b, &point.q);
    return 0;
}

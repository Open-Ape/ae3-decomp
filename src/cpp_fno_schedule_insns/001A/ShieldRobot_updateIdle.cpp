#include "common.h"
#include "game/enemies/ShieldRobot.h"

typedef int v4si __attribute__((vector_size(16)));
struct Vec {
    v4si q;
    Vec() {}
    Vec(v4si a) : q(a) {}
    Vec(const Vec &o) : q(o.q) {}
};
struct O { u8 pad[0x40]; v4si q40; v4si q50; };

extern "C" {
extern u8 preference_enemy_debug;
extern u8 preference_hideAll;
v4si entity_getNearestTargetPoint(void *, v4si);
}
extern "C" void SightSensor_update(void *, Vec, Vec, v4si *);

/* Checks for the player from the robot's current position and facing during idle movement. */
extern "C" s32 ShieldRobot_updateIdle(ShieldRobot *s)
{
    void *d = (u8 *)&s->angle;
    bool f = false;
    Vec v;
    if (preference_enemy_debug != 0) {
        f = preference_hideAll == 0;
    }
    O *o = (O *)s->model;
    v4si pos = o->q40;
    *(volatile bool *)&s->unknown_670 = f;
    *(volatile bool *)&s->unknown_671 = true;
    v.q = entity_getNearestTargetPoint((void *)s->tracker, pos);
    SightSensor_update(d, ((O *)s->model)->q40, ((O *)s->model)->q50, &v.q);
    return 0;
}

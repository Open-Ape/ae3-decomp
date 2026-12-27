#include "common.h"
#include "game/enemies/GroundGenerator.h"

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
struct Mat {
    u8 pad[0x30];
    Point pos;
};
struct Ctrl;
struct CtrlVt {
    u8 pad[0x40];
    s32 (*update)(Ctrl *, Ctrl **);
};
struct Ctrl {
    CtrlVt *vt;
};
extern "C" f32 game_pictureTime;
extern "C" Mat *EntityHandle_get(void *);
extern "C" void SightSensor_update(State *, const Point &, const Point &, const u128 *);
extern "C" void Puppet_update(Frame *);

/* Checks sight, counts the timer down toward zero and advances the animation action and puppet each idle frame. */
extern "C" int GroundGenerator_updateIdle(GroundGenerator *self)
{
    Point pos = EntityHandle_get((u8 *)&self->model)->pos;
    Point b = self->resource->b;
    Point a = self->resource->a;
    SightSensor_update((State *)&self->state, a, b, &pos.q);
    f32 zero = 0.0f;
    if (self->timer != zero)
        self->timer = zero >? self->timer - game_pictureTime;
    self->ctrl->vt->update(self->ctrl, &self->ctrl);
    Puppet_update(self->resource);
    return 0;
}

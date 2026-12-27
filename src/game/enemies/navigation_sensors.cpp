/*
 * The senses of the enemies: SightSensor (a field of view) and DistanceSensor (nearer than one of several limits).
 */
#include "game/enemies/navigation_sensors.h"
#include "game/enemies/navigation_math.h"

/* The part of a cylinder in which a target is looked for. */
struct ViewCone {
    f32 angle, cosine;          /* the whole angle, and the cosine of its half */
    f32 radius, height;
    f32 center;                 /* the middle of the height, above the position */
    b8 otherWalls;              /* takes another set of walls as well; 0 here */
    b8 needsClearView;
};

/* The same all around. */
struct ViewCircle {
    f32 radius, height;
    b8 needsClearView;
};

extern "C" {
extern f32 game_pictureTime;          /* seconds per frame */

void SightCone_construct(ViewCone *self, s32 otherWalls, f32 angle, f32 radius, f32 height, f32 center);
void SightCylinder_construct(ViewCircle *self, f32 radius, f32 height);
/* Whether the target is in the field. Both can draw the field as well. */
s32 SightCone_canSeeAndDraw(ViewCone *self, u128 position, u128 direction, u128 target, u8 drawn, u8 drawMode);
s32 SightCylinder_canSeeAndDraw(ViewCircle *self, u128 position, u128 direction, u128 target, u8 drawn, u8 drawMode);

/*
 * Looks for the target in the field of view, or within nearRange on any side. Called once per frame while an enemy looks
 * around. The target counts as seen after `delay` seconds in view without a break, and as lost at once.
 * position, direction: of the enemy.
 */
void SightSensor_update(SightSensor *self, const Vector *position, const Vector *direction, const Vector *target)
{
    ViewCone cone;
    ViewCircle circle;
    u8 sees = 0;

    SightCone_construct(&cone, 0, self->angle, self->range, self->height, 0.0f);
    cone.needsClearView = self->needsClearView;
    SightCylinder_construct(&circle, self->nearRange, self->height);
    u8 drawn = self->drawn;
    u8 drawMode = self->drawMode;
    circle.needsClearView = 0;
    if (SightCone_canSeeAndDraw(&cone, *position, *direction, *target, drawn, drawMode) ||
        SightCylinder_canSeeAndDraw(&circle, *position, *direction, *target, self->drawn, self->drawMode))
        sees = 1;

    if (sees) {
        self->timeLeft -= game_pictureTime;
        if (self->timeLeft > 0.0f)
            sees = 0;
    } else {
        self->timeLeft = self->delay;
    }

    SightListener *listener = self->listener;
    if (listener) {
        if (self->sees) {
            if (!sees)
                listener->onLost(self);
        } else if (sees == 1) {
            listener->onSeen(self);
        }
    }
    (u8 &)self->sees = sees;    /* matching device: without a conversion to bool. */
}

/*
 * Measures the distance between the two points and compares it with all limits. The listener gets the levels that were
 * reached since the last update in one call, then those that were left in a second one.
 */
void DistanceSensor_update(DistanceSensor *self)
{
    u32 left = 0;
    f32 distance = self->measure->measure(self, subtract(self->to, self->from));
    self->reached = 0;
    s32 count = self->count;
    u32 entered = 0;
    for (s32 i = 0; i < count; ++i) {
        u8 reached = distance < self->levels[i].limit;
        const DistanceLevel *level = &self->levels[i];
        if (reached)
            self->reached |= 1u << i;
        if (level->reached != reached) {
            if (reached)
                entered |= 1u << i;
            else
                left |= 1u << i;
            self->levels[i].reached = reached;
        }
    }
    if (entered)
        self->listener->onReached(self, entered);
    if (left)
        self->listener->onLeft(self, left);
}
}

#ifndef GAME_ENEMIES_NAVIGATION_SENSORS_H
#define GAME_ENEMIES_NAVIGATION_SENSORS_H

/*
 * What an enemy notices: a target in its field of view, and how near something is. The sensors are parts of an enemy's
 * process. They are updated once per frame and tell a listener when something changes.
 */

#include "game/types.h"

struct SightSensor;
struct DistanceSensor;

struct SightListener {
    virtual void onSeen(SightSensor *sensor) = 0;
    virtual void onLost(SightSensor *sensor) {}
};

/*
 * Sees a target in front of the enemy, or near it on any side. The values come from the enemy's row of the table
 * ExdbEnemyProfile; the names of the columns stand in brackets.
 */
struct SightSensor {
    f32 angle;                  /* 0x00: the whole angle of the field of view in radians (vis_angle); 2 pi: all around */
    f32 range;                  /* 0x04: how far it sees, measured without the height (vis_range, or attack_range) */
    f32 height;                 /* 0x08: greatest difference of height, up or down; 40 for most enemies */
    f32 nearRange;              /* 0x0C: up to this distance it notices the target on every side (alert_range, or attack_range) */
    b8 needsClearView;          /* 0x10: walls hide the target, except within nearRange; on if wall_collision is 0 */
    f32 delay;                  /* 0x14: seconds in view until the target counts as seen */
    f32 timeLeft;               /* 0x18: what is left of them */
    b8 drawn;                   /* 0x1C: draw both fields; on while the debug functions are */
    b8 drawMode;                /* 0x1D: a switch of the debug drawing, always on */
    SightListener *listener;    /* 0x20: may be 0 */
    b8 sees;                    /* 0x24: 1: the target is seen now */
};

struct DistanceMeasure {
    /* The distance that counts, from the vector `way` = to - from. This one leaves the height out. */
    virtual f32 measure(DistanceSensor *sensor, const simd::Floats &way);
};

struct DistanceListener {
    virtual void onReached(DistanceSensor *sensor, u32 levels) {}
    virtual void onLeft(DistanceSensor *sensor, u32 levels) {}
};

struct DistanceLevel {
    f32 limit;
    u8 reached;                 /* 0x04: 1: the distance was below the limit in the last update */
};

/* Compares a distance with a list of limits. A set of levels has one bit for each of them, the first one in bit 0. */
struct DistanceSensor {
    simd::Vector from, to;      /* 0x00: the enemy and its target; the owner sets them before each update */
    DistanceLevel *levels;      /* 0x20 */
    s32 count;                  /* 0x24 */
    u32 reached;                /* 0x28: the levels that are reached now */
    DistanceListener *listener; /* 0x2C */
    DistanceMeasure *measure;   /* 0x30 */
    u8 drawn;                   /* 0x34: probably as in SightSensor */
    u8 drawMode;                /* 0x35 */
};

extern "C" {
void SightSensor_update(SightSensor *self, const simd::Vector *position, const simd::Vector *direction,
                        const simd::Vector *target);
void DistanceSensor_update(DistanceSensor *self);

/* In navigation_members.cpp. The limits of the levels are still 0 and have to be set. 0 for the last two: the default. */
void DistanceSensor_construct(DistanceSensor *self, s32 count, u8 drawn, u8 drawMode);
void DistanceSensor_setListener(DistanceSensor *self, DistanceListener *listener);
void DistanceSensor_setMeasure(DistanceSensor *self, DistanceMeasure *measure);
}

#endif

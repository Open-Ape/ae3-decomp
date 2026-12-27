#include "common.h"

typedef float Vec4 __attribute__((vector_size(16)));
typedef int Words __attribute__((mode(V4SI)));
typedef long Halves __attribute__((mode(V2DI)));

typedef struct {
    Words point;
    u8 fields[0x1C];
    u8 hit;
} ProbeResult;

extern void LineHit_construct(ProbeResult *out, Vec4 start, Vec4 end, s32, s32, s32);

/* Keep X, Z and W from the input and insert the hit position's Y bits. */
static inline Words replace_y(Words point, Words hit)
{
    Words low;
    register Words rotated asm("t7") = __builtin_mips5900_prot3w(hit);
    s32 y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "0"(point));
    return (Words)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Halves)point, (Halves)point), (Halves)low);
}

static inline Words probe_vertical(const Words *point, f32 height, s32 option, int start_above_point)
{
    register Vec4 unit asm("vf0");
    Vec4 axis, delta, start, end;
    ProbeResult result;

    /* The two masked writes define all four lanes before the axis is used. */
    __asm__("" : "=j"(axis));
    axis = __builtin_mips5900_vsub(13, unit, unit, axis);
    axis = __builtin_mips5900_vaddbc(2, unit, unit, 8, axis);
    delta = __builtin_mips5900_vmulf(15, axis, height, axis);
    end = __builtin_mips5900_vsub(15, (Vec4)*point, delta, delta);
    start = start_above_point ? __builtin_mips5900_vadd(15, (Vec4)*point, delta, delta) : (Vec4)*point;
    LineHit_construct(&result, start, end, option, 0, 0);
    if (result.hit)
        return replace_y(*point, result.point);
    return *point;
}

/* For a proposed rush destination, checks the given distance above and below it and returns the original point if no
 * surface is found. */
Words groundEnemy_findGroundWithin(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 1);
}

/* Probes from ten units above the point to ten below, replacing its height on a hit and keeping it unchanged otherwise. */
Words butanko_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Checks the specified distance above and below a prospective landing point and returns the original point on a miss. */
Words butanko_findGroundWithin(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 1);
}

/* Probes from ten units above the point to ten below, keeping its original height if nothing is hit. */
Words thief_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Probes the specified distance above and below a proposed landing point and replaces its height only on a hit. */
Words thief_findGroundWithin(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 1);
}

/* Traces from 10 units above the point to 10 below and returns the point with the hit height, or unchanged on a miss. */
Words groundGenerator_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Traces from 10 units above the point to 10 below and returns the point with the hit height, or unchanged on a miss. */
Words skyGenerator_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Traces from 10 units above the point to 10 below and returns the point with the hit height, or unchanged on a miss. */
Words cameraEnemy_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Traces from the specified height above the point to the same distance below, replacing only the height on a hit. */
Words cameraEnemy_findGroundWithin(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 1);
}

/* Probes from the specified height above the point to the same distance below, returning the point with its height
 * adjusted only on a hit. */
Words powerLoader_findGroundWithin(const Words *point, s32 option, f32 height)
{
    return probe_vertical(point, height, option, 1);
}

/* Probes from 10 units above the point to 10 below, replacing only its height on a hit and returning it unchanged on a
 * miss. */
Words shieldRobot_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Probes ten units above and below the point, replacing its height on a hit and returning it unchanged on a miss. */
Words srb_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Probes the supplied distance above and below the point and changes only its height if the probe hits. */
Words srb_findGroundWithin(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 1);
}

/* Probes above and below a laser target by the requested distance, keeping its original height if nothing is hit. */
Words sufo_findLaserGroundWithin(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 1);
}

/* Returns a point at ground height within ten units above or below the input or the original point on a miss. */
Words sufo_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Probes the requested distance above and below a point and changes only its height on a hit. */
Words sufo_findGroundWithin(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 1);
}

/* Probes from ten units above the point to ten below and returns the original point if the probe misses. */
Words elephant_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

/* Traces downward from the supplied point for the requested distance and returns the point at the hit height or
 * unchanged on a miss. */
Words cameraEnemy_findGroundBelow(const Words *point, f32 height)
{
    return probe_vertical(point, height, 0, 0);
}

/* Adjusts a destination to the surface within the configured vertical reach, preserving it in mode 2 or when no
 * surface is found. */
Words GroundBehavior_findGround(const void *object, const Words *point)
{
    const u8 *data = *(const u8 *const *)((const u8 *)object + 8);
    if (*(const s32 *)(data + 0x6C) == 2)
        return *point;
    return probe_vertical(point, *(const f32 *)(data + 0x8C), 0, 1);
}

/* Checks the supplied distance above and below a destination, preserving it in mode 2 or on a miss and otherwise
 * replacing its height. */
Words GroundBehavior_findGroundWithin(const void *object, const Words *point, f32 height)
{
    const u8 *data = *(const u8 *const *)((const u8 *)object + 8);
    if (*(const s32 *)(data + 0x6C) == 2)
        return *point;
    return probe_vertical(point, height, 0, 1);
}

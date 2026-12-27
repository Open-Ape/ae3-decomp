/*
 * Constructors of the helpers from the navigation_*.h headers, as members of the processes of the enemies. They only clear what would be dangerous
 * uninitialised; the *_start functions do the rest. In the game they are inline functions of the headers, compiled into create.cpp.
 */
#include "game/enemies/navigation_bodies.h"
#include "game/enemies/navigation_path.h"
#include "game/enemies/navigation_sensors.h"
#include "game/enemies/navigation_walkers.h"
#include "m2c_ee_packed.h"

/* matching device: the constructors of the elements are empty, but the loops over them stay. */
static inline void emptyLoop(s32 count)
{
    while (count--) {
    }
}

static inline u128 zeroVector()
{
    u128 pair = m2c_ee_ppacw_bits(0, 0);
    return m2c_ee_ppacw(pair, pair);
}

static inline void clearPlanes(simd::Vector *plane)
{
    s32 left = 2;
    do {
        left--;
        plane->quad = zeroVector();
        plane++;
    } while (left != -1);
}

/* matching device: y goes in through the lower half. */
static inline u128 withoutHeight(u128 vector)
{
    typedef long long v2di __attribute__((vector_size(16)));
    typedef int v4si __attribute__((vector_size(16)));
    v4si low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(0.0f), "r"((v4si)vector));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)vector, (v2di)vector), (v2di)low);
}

/* The square root of the first number. matching device: the nops of the game's own function. */
static inline f32 rootOfFirst(simd::Floats vector)
{
    f32 first, root;
    asm("sll %0,%1,0" : "=r"(first) : "0"(vector));
    asm("nop; nop; .set noreorder; sqrt.s %0,%1; .set reorder" : "=f"(root) : "f"(first));
    return root;
}

NavWalls::NavWalls()
{
    clearPlanes(planes);
}

/* The way without the height, and its length. */
f32 DistanceMeasure::measure(DistanceSensor *sensor, const simd::Floats &way)
{
    simd::Floats flat = (simd::Floats)withoutHeight((u128)way);
    simd::Floats sum;
    sum = __builtin_mips5900_vmul(15, flat, flat, sum);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    return rootOfFirst(sum);
}

extern "C" {

void DistanceSensor_construct(DistanceSensor *self, s32 count, u8 drawn, u8 drawMode)
{
    self->count = count;
    DistanceLevel *level = new DistanceLevel[count];
    self->levels = level;
    if (count > 0) {
        s32 i = 0;
        do {
            level->limit = 0;
            i++;
            level->reached = 0;
            level++;
        } while (i < count);
    }
    self->drawn = drawn;
    self->drawMode = drawMode;
}

void DistanceSensor_setListener(DistanceSensor *self, DistanceListener *listener)
{
    static DistanceListener nobody;
    if (listener == 0)
        listener = &nobody;
    self->listener = listener;
}

void DistanceSensor_setMeasure(DistanceSensor *self, DistanceMeasure *measure)
{
    static DistanceMeasure withoutHeight;
    if (measure == 0)
        measure = &withoutHeight;
    self->measure = measure;
}

void SoftBall_construct(SoftBall *self)
{
    emptyLoop(11);
    self->wall.quad = zeroVector();
}

/* Not on the mesh yet. */
void NavMover_construct(NavMover *self)
{
    self->triangle = 0;
    clearPlanes(self->planes);
    self->listener = 0;
}

void NavFlyer_construct(NavFlyer *self)
{
    self->triangle = 0;
    clearPlanes(self->planes);
    self->listener = 0;
}

void CurvePath_construct(CurvePath *self)
{
    emptyLoop(3);
    self->progress = 0;
    self->source = 0;
    self->last = false;
}

}

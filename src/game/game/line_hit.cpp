/*
 * Asking for walls: thin functions around the only collision world, which measure how long the questions take.
 * include/game/game/line_hit.h explains the answers.
 */
#include "game/game/line_hit.h"

void operator delete[](void *) throw();

struct CollisionWorld;

/* A list of polygons that the collision world fills. */
struct PolygonList {
    Corner *corners;                /* four for each polygon */
    s32 count;                      /* of the polygons */
};

/* How long the thin lines take, in ticks of the timer. */
struct LineHitProfile {
    s32 average;                    /* of the last 100 */
    s64 total;                      /* 0x08 */
    s32 samples;                    /* 0x10: how many are in total */
    s32 calls;                      /* 0x14: in this frame */
    s64 start;                      /* 0x18 */
};

extern "C" {
extern LineHitProfile lineHitProfile;
extern CollisionWorld *collisionWorld;

s64 GetTimerSystemTime();
void *_Znwj(u32);
void _ZdlPv(void *);

/* The questions; mask has the bit of the kind. */
s8 CollisionDetector_castLine(CollisionWorld *self, u128 from, u128 to, void *point, void *normal, void *object, void *unknown_24, void *surface,
                 u8 mask, s32 ignored, u8 unknown);
s8 CollisionDetector_castSphere(CollisionWorld *self, u128 from, u128 to, f32 radius, void *point, void *normal, void *object, void *unknown_24,
                 void *surface, u8 mask, s32 ignored, u8 unknown);
void CollisionDetector_findTriangles(CollisionWorld *self, u128 center, f32 radius, void *list, u8 mask, s32 ignored, u8 unknown);
void CollisionDetector_findTriangleOnLine(CollisionWorld *self, u128 from, u128 to, void *list, u8 mask, void *ignored, u8 unknown);

void CollisionDetector_construct(CollisionWorld *self, s32 maxObjects);       /* constructor */
void CollisionDetector_destruct(CollisionWorld *self);                       /* destructor */
void CollisionDetector_addMesh(CollisionWorld *self, const void *matrix, const void *shape, s32 object, s32 unknown);
void CollisionDetector_clear(CollisionWorld *self);                       /* forgets the moving objects */
}

static inline void beginProfile()
{
    lineHitProfile.start = GetTimerSystemTime();
}

static inline void endProfile()
{
    lineHitProfile.total += GetTimerSystemTime() - lineHitProfile.start;
    lineHitProfile.samples++;
    if (lineHitProfile.samples == 100) {
        lineHitProfile.average = lineHitProfile.total / 100;
        lineHitProfile.total = 0;
        lineHitProfile.samples = 0;
    }
    lineHitProfile.calls++;
}

LineHit::LineHit(u128 from, u128 to, f32 radius, s32 ignored, s32 kind, u8 unknown)
{
    if (radius <= 0.0f) {
        beginProfile();
        found = CollisionDetector_castLine(collisionWorld, from, to, &point, &normal, &object, &unknown_24, &surface, 1 << kind, ignored, unknown);
        endProfile();
    } else {
        found = CollisionDetector_castSphere(collisionWorld, from, to, radius, &point, &normal, &object, &unknown_24, &surface, 1 << kind, ignored,
                              unknown);
    }
}

LineHit::LineHit(u128 from, u128 to, s32 ignored, s32 kind, u8 unknown)
{
    beginProfile();
    found = CollisionDetector_castLine(collisionWorld, from, to, &point, &normal, &object, &unknown_24, &surface, 1 << kind, ignored, unknown);
    endProfile();
}

LineHit::LineHit(u128 from, u128 to, s32 ignored, s32 kind, u8 unknown, f32 radius)
{
    found = CollisionDetector_castSphere(collisionWorld, from, to, radius, &point, &normal, &object, &unknown_24, &surface, 1 << kind, ignored, unknown);
}

NearWalls::NearWalls(u128 center, s32 ignored, s32 kind, u8 unknown, f32 radius)
{
    polygons = 0;
    count = 0;
    CollisionDetector_findTriangles(collisionWorld, center, radius, this, 1 << kind, ignored, unknown);
}

/* The kind is taken as the mask itself here, not as the number of a bit. */
SinglePolygon::SinglePolygon(u128 from, u128 to, void *ignored, s32 kind, u8 unknown)
{
    PolygonList list;
    list.corners = 0;
    list.count = 0;
    CollisionDetector_findTriangleOnLine(collisionWorld, from, to, &list, kind, ignored, unknown);
    if (list.count == 1) {
        for (s32 i = 0; i < 3; i++)
            corners[i] = list.corners[i];
        normal = list.corners[3].quad;
        found = true;
    } else {
        found = false;
    }
    if (list.corners)
        delete[] list.corners;
}

extern "C" {

void collisionWorld_create(bool large)
{
    CollisionWorld *world = (CollisionWorld *)_Znwj(4);
    CollisionDetector_construct(world, large ? 0x100 : 0x80);
    collisionWorld = world;
}

void collisionWorld_delete()
{
    CollisionWorld *world = collisionWorld;
    if (world) {
        CollisionDetector_destruct(world);
        _ZdlPv(world);
    }
    collisionWorld = 0;
}

void collisionWorld_add(const void *matrix, const void *shape, s32 object)
{
    CollisionDetector_addMesh(collisionWorld, matrix, shape, object, 0);
}

void collisionWorld_clear()
{
    CollisionDetector_clear(collisionWorld);
    lineHitProfile.calls = 0;
}

}

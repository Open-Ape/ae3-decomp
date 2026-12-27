/*
 * One of the searches of collision_detector.cpp: it uses the vectors of the library.
 * matching device: -fforce-addr -finline-limit=475 decide what of the library is built in.
 */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>
#include "game/collision/collision_detector.h"

/* A vector with a copy constructor and a destructor of its own, so that the library treats a list of them one by one. */
struct SearchPoint {
    u128 quad;

    SearchPoint() {}
    SearchPoint(const SearchPoint &other) : quad(other.quad) {}
    ~SearchPoint() {}
};

typedef std::vector<SearchPoint> Points;
typedef std::vector<void *> Attributes;

/* matching device: a lane that is only named; the original keeps its two words in memory. */
struct LaneInMemory {
    u128 *vector;
    s32 index;
};

extern "C" {
extern u8 wallsAreTwoSided;
void FoundTriangles_set(FoundTriangles *self, const SearchPoint *corners, const SearchPoint *normals, void *const *attributes,
                        s32 count);
}

namespace std {
/* made by other sources */
extern template void Points::reserve(size_type);
extern template void __destroy_aux(SearchPoint *, SearchPoint *, __false_type);
extern template void __simple_alloc<SearchPoint, __malloc_alloc_template<0> >::deallocate(SearchPoint *, size_t);
template<> void __simple_alloc<void *, __malloc_alloc_template<0> >::deallocate(void **, size_t)
    __asm__("NumberList_free");
}

/* The triangles near a sphere: room for 128 is made at once; each wall adds at most 129. */
extern "C" void CollisionDetectorImpl_findTriangles(CollisionDetectorImpl *self, u128 center, f32 radius, FoundTriangles *found,
                                                    u8 exclude, u8 twoSided)
{
    Points normals, corners;
    Attributes attributes;
    corners.reserve(384);
    normals.reserve(128);
    attributes.reserve(128);

    struct { CollisionPrim *prims[128]; } candidates;
    s32 count = AABBTree_findAtSphere(&self->tree, center, (void **)candidates.prims, 128, radius);
    LaneInMemory w = { &center, 3 };
    center = simd_Vector_with(center, 3, 1.0f);
    SphereQuery query;
    query.center.quad = center;
    query.radius = radius;
    query.ignore = 0;
    query.include = 0;
    query.exclude = exclude;
    wallsAreTwoSided = twoSided;
    for (s32 i = 0; i < count; ++i) {
        CollisionPrim *prim = candidates.prims[i];
        if (prim->isNotOf(query.ignore))
            prim->collectTriangles(&query, (VectorList *)&corners, (VectorList *)&normals, (NumberList *)&attributes);
    }
    FoundTriangles_set(found, &*corners.begin(), &*normals.begin(), &*attributes.begin(), normals.size());
}

/* matching device: -fno-exceptions -fforce-addr -finline-limit=475 */
/* Collects the triangles near a sphere: three points, a normal and an owner for each hit that an item reports. The lists
 * then go to the output. Names and layouts are inferred. */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>
#include "common.h"

/* A vector of four floats. The address names the reserve routine of its container. */
struct Record004FEA78 {
    u128 q;
    Record004FEA78() {}
    Record004FEA78(const Record004FEA78 &other) : q(other.q) {}
    ~Record004FEA78() {}
};

typedef std::vector<Record004FEA78> Points;
typedef std::vector<void *> Owners;

/* The w component of the center is set to one. */
struct Query {
    u128 center;
    f32 radius;
    void *ignore;
    u8 include, exclude;
};

/* Earlier virtual slots are placeholders. The query call selects the slot by offset. */
struct Item {
    virtual bool prior0(void *) = 0;
    virtual bool prior1(void *) = 0;
    virtual int prior2(Query *) = 0;
    virtual int prior3(Query *) = 0;
    virtual void prior4() = 0;
    virtual void prior5() = 0;
    virtual s32 collect(Query *, Points *, Points *, Owners *) = 0;
    void *owner;

    bool visible(void *other) const { return !other || other != owner; }
};

struct Hits {
    Item *items[128];
};

/* matching device: taking the lane address preserves the temporary stack slots. */
struct Lane {
    u128 *vector;
    s32 index;
};

extern "C" {
extern u8 D_006490D0;
/* matching device: the center is passed by value in a quadword register; the definition types it as a pointer. */
s32 func_00239A34(void *, u128, f32, Item **, s32);
void func_00240F30(void *, Record004FEA78 *, Record004FEA78 *, void **, s32);
u128 func_0044BD80(u128, s32, f32);
}

namespace std {
/* defined in another source */
extern template void Points::reserve(size_type);
extern template void __destroy_aux(Record004FEA78 *, Record004FEA78 *, __false_type);
extern template void __simple_alloc<Record004FEA78, __malloc_alloc_template<0> >::deallocate(Record004FEA78 *, size_t);
template<> void __simple_alloc<void *, __malloc_alloc_template<0> >::deallocate(void **, size_t)
    __asm__("func_004FEA58");
}

extern "C" void func_002452CC(u8 *self, u128 center, f32 radius, void *out, u8 exclude, u8 mode)
{
    Points normals, points;
    Owners owners;
    points.reserve(384);
    normals.reserve(128);
    owners.reserve(128);

    Hits hits;
    s32 count = func_00239A34(self + 12, center, radius, hits.items, 128);
    Lane w = { &center, 3 };
    center = func_0044BD80(center, 3, 1.0f);
    Query query;
    query.center = center;
    query.radius = radius;
    query.ignore = 0;
    query.include = 0;
    query.exclude = exclude;
    D_006490D0 = mode;
    for (s32 i = 0; i < count; ++i) {
        Item *item = hits.items[i];
        if (item->visible(query.ignore))
            item->collect(&query, &points, &normals, &owners);
    }
    func_00240F30(out, &*points.begin(), &*normals.begin(), &*owners.begin(), normals.size());
}

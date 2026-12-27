/*
 * Building the octree of the light regions. The other functions of the tree are in src/game/models/scene.cpp.
 *
 * matching device: vectors, matrices and the region have types of their own here; with those of game/models/scene.h some
 * registers come out differently.
 */

#include "game/types.h"
#include "m2c_ee_packed.h"

typedef float Floats __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Vector {
    u128 quad;

    Vector() {}
    Vector(u128 bits) { quad = bits; }
    Vector(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: packs floats that are in integer registers; there is no builtin for that. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        quad = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
};

static inline Vector operator+(const Vector &a, const Vector &b)
{
    Floats o;
    o = __builtin_mips5900_vadd(15, (Floats)a.quad, (Floats)b.quad, o);
    return Vector((u128)o);
}

static inline Vector operator*(const Vector &a, const Vector &b)
{
    Floats o;
    o = __builtin_mips5900_vmul(15, (Floats)a.quad, (Floats)b.quad, o);
    return Vector((u128)o);
}

static inline Vector operator*(const Vector &a, f32 s)
{
    Floats o;
    o = __builtin_mips5900_vmulf(15, (Floats)a.quad, s, o);
    return Vector((u128)o);
}

/* The child of Scene::LightManager::LightRegion that is used here. */
struct LightRegion {
    u8 unknown_00[0x50];
    Vector high, low;       /* corners of the box around the region */
};

struct RegionList;
struct LightTree;

extern "C" {
void LightRegionPointers_deallocate(LightRegion **start, s32 count);
void swapPointers(LightRegion ***a, LightRegion ***b);
void LightRegionPointers_pushBack(RegionList *v, LightRegion *const &region);
void LightTree_construct(LightTree *);
void LightTree_destruct(LightTree *);
bool LightTree_containsBox(LightTree *node, Vector low, Vector high);
void LightTree_addRegion(LightTree *node, LightRegion *region);
void LightTree_split(LightTree *node);
}
void operator delete(void *);

template <class T> static inline void exchange(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

/* std::vector for pointers, and its iterator. */
template <class P> struct Place {
    P place;

    explicit Place(const P &p) : place(p) {}
    const P &base() const { return place; }
    LightRegion *&operator*() const { return *place; }
    Place operator+(const s32 &n) const { return Place(place + n); }
};

template <class L, class R> static inline s32 operator-(const Place<L> &a, const Place<R> &b)
{
    return a.base() - b.base();
}

/* std::vector takes an allocator, which is empty but needs room on the stack. */
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
    ~Allocator() {}
};

struct RegionPointers {
    typedef Place<LightRegion **> PlaceHere;
    typedef Place<LightRegion *const *> ConstPlace;

    LightRegion **start;
    LightRegion **finish;
    LightRegion **limit;

    PlaceHere begin() { return PlaceHere(start); }
    ConstPlace begin() const { return ConstPlace(start); }
    ConstPlace end() const { return ConstPlace(finish); }
    u32 size() const { return u32(end() - begin()); }
    LightRegion *&operator[](u32 index) { return *(begin() + index); }
    void swap(RegionPointers &o)
    {
        exchange(start, o.start);
        exchange(finish, o.finish);
        swapPointers(&limit, &o.limit);
    }
};

struct RegionList : RegionPointers {
    explicit RegionList(const Allocator &a = Allocator()) { start = 0; finish = 0; limit = 0; }
    ~RegionList() { LightRegionPointers_deallocate(start, limit - start); }
};

/* Scene::LightManager::Tree of game/models/scene.h. */
struct LightTree {
    Vector center;
    Vector halfSize;
    RegionPointers regions;
    u8 hasChildren;
    LightTree *children[8];

    LightTree() { LightTree_construct(this); }
    ~LightTree() { LightTree_destruct(this); }
    void makeChildren();
    void giveToChildren();
};

/* Each child has three quarters of the size, so that they overlap: a small region on a border still fits into one.
 * matching device: always_inline here and in giveToChildren; retail has no function for the two steps. */
__attribute__((always_inline)) inline void LightTree::makeChildren()
{
    static Vector corners[8] = {
        Vector(0.5f, 0.5f, 0.5f, 0.0f),
        Vector(-0.5f, 0.5f, 0.5f, 0.0f),
        Vector(0.5f, -0.5f, 0.5f, 0.0f),
        Vector(-0.5f, -0.5f, 0.5f, 0.0f),
        Vector(0.5f, 0.5f, -0.5f, 0.0f),
        Vector(-0.5f, 0.5f, -0.5f, 0.0f),
        Vector(0.5f, -0.5f, -0.5f, 0.0f),
        Vector(-0.5f, -0.5f, -0.5f, 0.0f),
    };
    for (s32 i = 0; i < 8; i++) {
        children[i] = new LightTree;
        children[i]->center = center + halfSize * corners[i];
        children[i]->halfSize = halfSize * 0.75f;
    }
}

/* Gives each region to the first child it fits into; the others stay here. Then splits the children in the same way and deletes
 * those without a region. */
__attribute__((always_inline)) inline void LightTree::giveToChildren()
{
    RegionList rest;
    for (u32 i = 0; i < regions.size(); i++) {
        LightRegion *region = regions[i];
        bool fits = false;
        for (s32 j = 0; j < 8; j++) {
            if (LightTree_containsBox(children[j], region->low, region->high)) {
                fits = true;
                LightTree_addRegion(children[j], region);
                break;
            }
        }
        if (!fits) LightRegionPointers_pushBack(&rest, region);
    }
    regions.swap(rest);

    for (s32 j = 0; j < 8; j++) {
        LightTree *child = children[j];
        if (child->regions.size() == 0) {
            delete child;
            children[j] = 0;
        } else {
            LightTree_split(child);
            hasChildren = 1;
        }
    }
}

/* Splits a node with four regions or more, and then its children. */
extern "C" void LightTree_split(LightTree *self)
{
    if (self->regions.size() < 4) return;
    self->makeChildren();
    self->giveToChildren();
}

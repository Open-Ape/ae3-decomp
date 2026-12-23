/* Splits an octree node: makes its eight children and hands every item to the first child that holds it.
   matching device: -fforce-addr and -fno-exceptions. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vmul(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

/* An indexed shape with its bounding box. */
struct Item {
    u8 pad00[0x50];
    Vec4 high;
    Vec4 low;
};

struct ItemVector;
struct OctreeNode;

extern "C" {
void func_0051CBF4(Item **start, s32 count);
void func_0051CC14(Item ***a, Item ***b);
void func_0051CB9C(ItemVector *v, Item *const &item);
void func_0051C9F4(OctreeNode *);
void func_0051CA54(OctreeNode *);
bool func_0027B66C(OctreeNode *node, Vec4 low, Vec4 high);
void func_0027B61C(OctreeNode *node, Item *item);
void func_0027BCB8(OctreeNode *node);
}
void operator delete(void *);

template <class T> static inline void Swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

/* The library's vector of pointers, reduced to the members used here. */
template <class P> struct Iterator {
    P current;

    explicit Iterator(const P &p) : current(p) {}
    const P &base() const { return current; }
    Item *&operator*() const { return *current; }
    Iterator operator+(const s32 &n) const { return Iterator(current + n); }
};

template <class L, class R> static inline s32 operator-(const Iterator<L> &a, const Iterator<R> &b)
{
    return a.base() - b.base();
}

/* The library passes a temporary allocator to the constructor; it takes up stack space. */
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
    ~Allocator() {}
};

struct ItemList {
    typedef Iterator<Item **> iterator;
    typedef Iterator<Item *const *> const_iterator;

    Item **start;
    Item **finish;
    Item **limit;

    iterator begin() { return iterator(start); }
    const_iterator begin() const { return const_iterator(start); }
    const_iterator end() const { return const_iterator(finish); }
    u32 size() const { return u32(end() - begin()); }
    Item *&operator[](u32 n) { return *(begin() + n); }
    void swap(ItemList &o)
    {
        Swap(start, o.start);
        Swap(finish, o.finish);
        func_0051CC14(&limit, &o.limit);
    }
};

struct ItemVector : ItemList {
    explicit ItemVector(const Allocator &a = Allocator()) { start = 0; finish = 0; limit = 0; }
    ~ItemVector() { func_0051CBF4(start, limit - start); }
};

struct OctreeNode {
    Vec4 center;
    Vec4 extent;
    ItemList items;
    u8 divided;
    OctreeNode *child[8];

    OctreeNode() { func_0051C9F4(this); }
    ~OctreeNode() { func_0051CA54(this); }
    void CreateChildren();
    void Distribute();
};

/* Each child covers three quarters of the parent's extent, so neighbours overlap.
   matching device: always_inline here and in Distribute; the game has both expanded in place. */
__attribute__((always_inline)) inline void OctreeNode::CreateChildren()
{
    static Vec4 corner[8] = {
        Vec4(0.5f, 0.5f, 0.5f, 0.0f),
        Vec4(-0.5f, 0.5f, 0.5f, 0.0f),
        Vec4(0.5f, -0.5f, 0.5f, 0.0f),
        Vec4(-0.5f, -0.5f, 0.5f, 0.0f),
        Vec4(0.5f, 0.5f, -0.5f, 0.0f),
        Vec4(-0.5f, 0.5f, -0.5f, 0.0f),
        Vec4(0.5f, -0.5f, -0.5f, 0.0f),
        Vec4(-0.5f, -0.5f, -0.5f, 0.0f),
    };
    for (s32 i = 0; i < 8; i++) {
        child[i] = new OctreeNode;
        child[i]->center = center + extent * corner[i];
        child[i]->extent = extent * 0.75f;
    }
}

/* Hands every item to the first child whose box holds it, then splits the children that got any. */
__attribute__((always_inline)) inline void OctreeNode::Distribute()
{
    ItemVector rest;
    for (u32 i = 0; i < items.size(); i++) {
        Item *item = items[i];
        bool placed = false;
        for (s32 j = 0; j < 8; j++) {
            if (func_0027B66C(child[j], item->low, item->high)) {
                placed = true;
                func_0027B61C(child[j], item);
                break;
            }
        }
        if (!placed) func_0051CB9C(&rest, item);
    }
    items.swap(rest);

    for (s32 j = 0; j < 8; j++) {
        OctreeNode *part = child[j];
        if (part->items.size() == 0) {
            delete part;
            child[j] = 0;
        } else {
            func_0027BCB8(part);
            divided = 1;
        }
    }
}

extern "C" void func_0027BCB8(OctreeNode *self)
{
    if (self->items.size() < 4) return;
    self->CreateChildren();
    self->Distribute();
}

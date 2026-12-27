/*
 * Works out what an occluder hides for an eye at this place: the space in front of the planes of its outline. These are the faces
 * that are turned to the eye, and one plane through the eye for each edge at the border of these faces. OccluderOutline_toggleEdge
 * leaves only the border edges in the list. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }
void *operator new(size_t);

struct Plane {
    s128 v;
    Plane(const Plane &o) : v(o.v) {}
};

struct Edge {
    s16 a, b;
    Edge(s16 x, s16 y) : a(x), b(y) {}
};

struct Face {
    s16 i[4];
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<Plane *> PlaneIterator;

struct Allocator {
    s128 unused;
};
struct PlaneVector;
struct EdgeVector;
struct OccluderOutline;

extern "C" {
void PlaneVector_construct(PlaneVector *, const Allocator &) throw();
void PlaneVector_reserve(PlaneVector *, u32) throw();
void PlaneVector_insert(PlaneVector *, PlaneIterator, const Plane &) throw();
void PlaneVector_pushBack(PlaneVector *, const Plane &) throw();
void PlaneVector_free(PlaneVector *) throw();
void Plane_destructRange(Plane *, Plane *, s32) throw();
void EdgeVector_destruct(EdgeVector *) throw();
void OccluderOutline_toggleEdge(OccluderOutline *, const Edge &) throw();
Plane Plane_construct(v4sf, v4sf, v4sf) throw();
}

struct PlaneVector {
    Plane *_M_start;
    Plane *_M_finish;
    Plane *_M_end_of_storage;

    ~PlaneVector()
    {
        Plane *first = _M_start;
        Plane *last = _M_finish;
        Plane_destructRange(first, last, 0);
        PlaneVector_free(this);
    }
    PlaneIterator end() { return PlaneIterator(_M_finish); }
    void push_back(const Plane &x)
    {
        Plane *last = _M_finish;
        if (last != _M_end_of_storage) {
            new (last) Plane(x);
            _M_finish = last + 1;
        } else
            PlaneVector_insert(this, end(), x);
    }
};

struct EdgeVector {
    Edge *_M_start;
    Edge *_M_finish;
    Edge *_M_end_of_storage;

    ~EdgeVector() { EdgeVector_destruct(this); }
};

struct OccluderOutline {
    PlaneVector planes;
    EdgeVector edges;

    /* matching device: a plain member instead of a constructor keeps one copy of the pointer. */
    void init(const Allocator &a)
    {
        PlaneVector_construct(&planes, a);
        edges._M_start = 0;
        edges._M_finish = 0;
        edges._M_end_of_storage = 0;
    }
};

struct Occluder {
    u8 unknown_00[0x50];
    PlaneVector planes;
    Face *faces;
    v4sf *vertices;
    OccluderOutline *outline;
    s32 vertexCount;
    s32 faceCount;

    /* matching device: byte offsets keep the base first in the address sums. */
    Plane *plane(s32 i) { return (Plane *)((u8 *)planes._M_start + (i << 4)); }
    v4sf vertex(s32 i) { return *(v4sf *)((u8 *)vertices + (i << 4)); }
};

/* matching device: read the low lane of a packed value as a float. */
static inline f32 GetX(v4sf v)
{
    f32 r;
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}

static inline f32 Distance(v4sf plane, v4sf point)
{
    v4sf r = __builtin_mips5900_vmul(15, plane, point, plane);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vaddbc(15, r, plane, 8, r);
    return GetX(r);
}

extern "C" void Occluder_update(Occluder *self, v4sf eye)
{
    Allocator allocators[2]; /* matching device: the frame keeps both allocator temporaries. */

    delete self->outline;
    OccluderOutline *outline = (OccluderOutline *)operator new(sizeof(OccluderOutline));
    outline->init(allocators[0]);
    self->outline = outline;
    Face *face = self->faces;
    PlaneVector_reserve(&outline->planes, self->faceCount + self->faceCount / 2);
    for (s32 i = 0; i < self->faceCount; i++, face++) {
        if (Distance((v4sf)self->plane(i)->v, eye) > 0.0f) {
            OccluderOutline_toggleEdge(self->outline, Edge(face->i[0], face->i[1]));
            OccluderOutline_toggleEdge(self->outline, Edge(face->i[1], face->i[2]));
            if (face->i[3] < 0) {
                OccluderOutline_toggleEdge(self->outline, Edge(face->i[2], face->i[0]));
            } else {
                OccluderOutline_toggleEdge(self->outline, Edge(face->i[2], face->i[3]));
                OccluderOutline_toggleEdge(self->outline, Edge(face->i[3], face->i[0]));
            }
            outline->planes.push_back(*self->plane(i));
        }
    }

    EdgeVector &edges = self->outline->edges;
    Edge *edge = edges._M_start;
    /* matching device: the jump to the test keeps one copy of it, below the loop body. */
    goto test;
    do {
        PlaneVector_pushBack(&outline->planes, Plane_construct(self->vertex(edge->a), self->vertex(edge->b), eye));
        edge++;
    test:;
    } while (edge != edges._M_finish);
}

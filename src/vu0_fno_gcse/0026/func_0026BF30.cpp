/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic, and -fno-gcse is needed for the retail code. */
/* Builds the outline of a collision mesh as seen along a direction. Every face that points along it is copied to the
   plane list, and its edges are toggled in the edge list, so only the border edges stay. Each border edge then adds
   one side plane. Field names are inferred. */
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
struct Outline;

extern "C" {
void func_005160B4(PlaneVector *, const Allocator &) throw();
void func_005160C4(PlaneVector *, u32) throw();
void func_00515BA0(PlaneVector *, PlaneIterator, const Plane &) throw();
void func_005161F4(PlaneVector *, const Plane &) throw();
void func_00515FE0(PlaneVector *) throw();
void func_00516044(Plane *, Plane *, s32) throw();
void func_00516054(EdgeVector *) throw();
void func_00515F48(Outline *, const Edge &) throw();
Plane func_0026BA4C(v4sf, v4sf, v4sf) throw();
}

struct PlaneVector {
    Plane *_M_start;
    Plane *_M_finish;
    Plane *_M_end_of_storage;

    ~PlaneVector()
    {
        Plane *first = _M_start;
        Plane *last = _M_finish;
        func_00516044(first, last, 0);
        func_00515FE0(this);
    }
    PlaneIterator end() { return PlaneIterator(_M_finish); }
    void push_back(const Plane &x)
    {
        Plane *last = _M_finish;
        if (last != _M_end_of_storage) {
            new (last) Plane(x);
            _M_finish = last + 1;
        } else
            func_00515BA0(this, end(), x);
    }
};

struct EdgeVector {
    Edge *_M_start;
    Edge *_M_finish;
    Edge *_M_end_of_storage;

    ~EdgeVector() { func_00516054(this); }
};

struct Outline {
    PlaneVector planes;
    EdgeVector edges;

    /* matching device: a plain member instead of a constructor keeps one copy of the pointer. */
    void init(const Allocator &a)
    {
        func_005160B4(&planes, a);
        edges._M_start = 0;
        edges._M_finish = 0;
        edges._M_end_of_storage = 0;
    }
};

struct Mesh {
    u8 pad[0x50];
    PlaneVector planes;
    Face *faces;
    v4sf *verts;
    Outline *outline;
    s32 vertCount;
    s32 faceCount;

    /* matching device: byte offsets keep the base first in the address sums. */
    Plane *plane(s32 i) { return (Plane *)((u8 *)planes._M_start + (i << 4)); }
    v4sf vertex(s32 i) { return *(v4sf *)((u8 *)verts + (i << 4)); }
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

extern "C" void func_0026BF30(Mesh *self, v4sf light)
{
    Allocator allocators[2]; /* matching device: the frame keeps both allocator temporaries. */

    delete self->outline;
    Outline *outline = (Outline *)operator new(sizeof(Outline));
    outline->init(allocators[0]);
    self->outline = outline;
    Face *face = self->faces;
    func_005160C4(&outline->planes, self->faceCount + self->faceCount / 2);
    for (s32 i = 0; i < self->faceCount; i++, face++) {
        if (Distance((v4sf)self->plane(i)->v, light) > 0.0f) {
            func_00515F48(self->outline, Edge(face->i[0], face->i[1]));
            func_00515F48(self->outline, Edge(face->i[1], face->i[2]));
            if (face->i[3] < 0) {
                func_00515F48(self->outline, Edge(face->i[2], face->i[0]));
            } else {
                func_00515F48(self->outline, Edge(face->i[2], face->i[3]));
                func_00515F48(self->outline, Edge(face->i[3], face->i[0]));
            }
            outline->planes.push_back(*self->plane(i));
        }
    }

    EdgeVector &edges = self->outline->edges;
    Edge *edge = edges._M_start;
    /* matching device: the jump to the test keeps one copy of it, below the loop body. */
    goto test;
    do {
        func_005161F4(&outline->planes, func_0026BA4C(self->vertex(edge->a), self->vertex(edge->b), light));
        edge++;
    test:;
    } while (edge != edges._M_finish);
}

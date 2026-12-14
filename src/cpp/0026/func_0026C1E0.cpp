// func_0026C1E0: draws the collision mesh: every face as one or two translucent blue triangles (the second when the
// fourth index is set), then every edge of the edge list in red.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Edge {
    s16 a, b;
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    Edge &operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &a, const __normal_iterator<_Iterator> &b)
{
    return a.base() != b.base();
}
typedef __normal_iterator<Edge *> iterator;

struct EdgeVec {
    Edge *_M_start;
    Edge *_M_finish;
    Edge *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct EdgeList {
    u8 pad[0xC];
    EdgeVec edges;
};

struct Face {
    s16 i[4];
};

struct Mesh {
    u8 pad[0x5C];
    Face *faces;
    v4si *verts;
    EdgeList *edges;
    u8 pad68[4];
    s32 faceCount;
};

extern "C" {
void func_00247B8C(DbgDraw *, v4si, v4si, v4si, v4si, v4si, v4si, s32) throw();
void func_00247A9C(DbgDraw *, v4si, v4si, v4si, v4si) throw();
}

static inline v4si Vtx(Mesh *m, s32 i)
{
    return *(v4si *)((u8 *)m->verts + (i << 4));
}

extern "C" void func_0026C1E0(Mesh *m)
{
    Face *f = m->faces;
    DbgDraw &d = GetD_0072C6E0();
    v4si blue = Vec4(0.0f, 0.0f, 1.0f, 0.2f);
    for (s32 n = 0; n < m->faceCount; n++, f++) {
        func_00247B8C(&d, Vtx(m, f->i[0]), blue, Vtx(m, f->i[1]), blue, Vtx(m, f->i[2]), blue, 1);
        if (f->i[3] >= 0)
            func_00247B8C(&d, Vtx(m, f->i[2]), blue, Vtx(m, f->i[3]), blue, Vtx(m, f->i[0]), blue, 1);
    }
    EdgeList *el = m->edges;
    if (el) {
        EdgeVec &v = el->edges;
        iterator it;
        it = v.begin();
        v4si red = Vec4(1.0f, 0.0f, 0.0f, 1.0f);
        for (; it != v.end(); ++it)
            func_00247A9C(&d, Vtx(m, (*it).a), red, Vtx(m, (*it).b), red);
    }
}

/* Build a collision mesh from its file record: copy the name and the bounding box, then compute one plane per face.
   The two functions do the same work. func_0026BC18 has the reserve of the plane vector expanded in place and
   func_0026BE00 calls it. Field names are inferred. */
#include "common.h"

/* Returned through memory: the class has its own copy constructor. */
struct Plane {
    u128 v;
    Plane(const Plane &o) : v(o.v) {}
};

struct Name {
    char text[32];
} __attribute__((aligned(16)));

struct Extent {
    u128 min, max;
};

struct Face {
    s16 a, b, c, d;
};

struct MeshFile {
    Name name;
    s32 vertCount;
    s32 faceCount;
    s32 pad28[2];
    Extent extent;
    u128 verts[1];
};

struct Bounds {
    u128 sphere;
    Extent extent;
};

struct PlaneVector;

extern "C" {
Plane *malloc(u32);
Plane *func_0044E280(u32);
void func_0023ED80(Bounds *);
void func_0051469C(Extent *);
void func_00515B70(Plane *, Plane *, Plane *, s32);
void func_00516044(Plane *, Plane *, s32);
void func_00516010(Plane *, u32);
void func_005160C4(PlaneVector *, u32);
Plane func_0026BA4C(u128, u128, u128);
}

static inline Plane *allocate(u32 bytes)
{
    Plane *p = malloc(bytes);
    if (p == 0)
        p = func_0044E280(bytes);
    return p;
}

struct PlaneVector {
    Plane *first, *last, *limit;

    Plane &operator[](s32 i) { return first[i]; }
    /* matching device: always_inline keeps the reallocation expanded in the caller. */
    void grow(Plane *from, Plane *to, u32 n) __attribute__((always_inline));
};

inline void PlaneVector::grow(Plane *from, Plane *to, u32 n)
{
    u32 count = to - from;
    Plane *data = n != 0 ? allocate(n * sizeof(Plane)) : 0;
    func_00515B70(from, to, data, 0);
    func_00516044(first, last, 0);
    func_00516010(first, limit - first);
    first = data;
    last = data + count;
    limit = data + n;
}

struct EdgeList;

struct Mesh {
    Name name;
    Bounds bounds;
    PlaneVector planes;
    Face *faces;
    const u128 *verts;
    EdgeList *edges;
    s32 vertCount;
    s32 faceCount;

    /* matching device: always_inline keeps the two shared halves expanded in both functions. */
    void copyHeader(const MeshFile *file, Bounds *box) __attribute__((always_inline));
    void computePlanes() __attribute__((always_inline));
};

inline void Mesh::copyHeader(const MeshFile *file, Bounds *box)
{
    Bounds copy;
    copy.extent = file->extent;
    bounds.extent = copy.extent;
    name = file->name;
    planes.first = 0;
    planes.last = 0;
    planes.limit = 0;
    edges = 0;
    func_0023ED80(box);
    vertCount = file->vertCount;
    faceCount = file->faceCount;
    verts = file->verts;
    faces = (Face *)(verts + vertCount);
}

inline void Mesh::computePlanes()
{
    for (s32 i = 0; i < faceCount; i++)
        planes[i] = func_0026BA4C(verts[faces[i].a], verts[faces[i].b], verts[faces[i].c]);
}

extern "C" void func_0026BC18(Mesh *self, const MeshFile *file)
{
    Bounds *bounds = &self->bounds;
    func_0051469C(&bounds->extent);
    PlaneVector *planes = &self->planes;
    self->copyHeader(file, bounds);
    if (u32(self->planes.limit - self->planes.first) < u32(self->faceCount))
        planes->grow(self->planes.first, self->planes.last, self->faceCount);
    self->computePlanes();
}

extern "C" void func_0026BE00(Mesh *self, const MeshFile *file)
{
    Bounds *bounds = &self->bounds;
    func_0051469C(&bounds->extent);
    PlaneVector *planes = &self->planes;
    self->copyHeader(file, bounds);
    func_005160C4(planes, self->faceCount);
    self->computePlanes();
}

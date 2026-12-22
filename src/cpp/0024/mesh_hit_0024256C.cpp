#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Names are inferred from the query that fills Options and from the mesh lookup shared with the other callbacks. */
struct Vec4 { u128 q; };
struct Floats { f32 x, y, z, w; };
/* A mesh vertex: the position fills three lanes and the attribute word the fourth. Its low byte is a group mask. */
struct Vertex {
    f32 x, y, z;
    u32 attribute;
    u8 groups() const { return *(const u8 *)&attribute; }
    f32 bits() const { return *(const f32 *)&attribute; }
};
struct Triangle { u16 corner[3]; };
struct Shape { u8 pad0[0x2C]; Vertex *vertices; };
struct Part { u8 pad0[8]; Shape *shape; };
struct Resource { u8 pad0[0x18]; Part *parts; };
struct Options {
    f32 distance;
    s32 attribute;
    u8 kind, excludedGroups;
    s32 userC, user10, user14, user18;
    Vec4 point, normal, vertex[3];
};
struct Binding { Resource *resource; u32 pad4[5]; Options *target; };

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the float components into the low words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 load(const Floats &v) { return makeVec4(v.x, v.y, v.z, v.w); }
static inline u128 load(const Vertex &v) { return makeVec4(v.x, v.y, v.z, v.bits()); }

/* Mesh query callback: keeps the nearest hit with its point, normal and triangle. The part number is in the upper half
   of index and the hit's fourth lane is its distance. Always returns 1, so the query goes on. */
extern "C" s32 func_0024256C(Binding *self, s32 index, Triangle *triangle, s32, Floats *normal, Floats *hit)
{
    Options *out = self->target;
    f32 distance = hit->w;
    if (distance < out->distance) {
        Vertex *vertices = self->resource->parts[index >> 16].shape->vertices;
        Vertex *corner = &vertices[triangle->corner[0]];
        if (!(out->excludedGroups & corner->groups())) {
            out->point.q = makeVec4(hit->x, hit->y, hit->z, distance);
            out->normal.q = load(*normal);
            out->vertex[0].q = load(*corner);
            out->vertex[1].q = load(vertices[triangle->corner[1]]);
            out->vertex[2].q = load(vertices[triangle->corner[2]]);
            out->user14 = out->user18;
            out->userC = out->user10;
            out->distance = distance;
            out->attribute = (corner->attribute >> 8) & 0xFFFF;
        }
    }
    return 1;
}

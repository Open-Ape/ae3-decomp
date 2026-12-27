/* matching device: -O2 schedules the tree walk as in the rest of the query library. */
#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
typedef f32 Matrix[4][4] __attribute__((aligned(16)));

/* A box of the tree. Its center and half size are fractions of the parent half size.
 * The top bit of the count marks a leaf, whose items are triangles. */
typedef struct Node Node;
struct Node {
    u16 count;
    s8 center[3];
    u8 extent[3];
    void *items;
};
typedef struct {
    u16 indices[3];
    u16 material;
} Triangle;

typedef struct {
    Vector center;
    Vector extent;
    s32 key;
    s32 unknown;
    Node *root;
    const Vector *vertices;
} Mesh;
typedef struct {
    s32 unknown;
    u16 meshCount;
    u16 enabled;
    Mesh *meshes;
} Part;
typedef struct {
    u8 unknown[0x12];
    u8 twoSided;
    u8 unknown13;
    u16 partCount;
    Part *parts;
} Model;

typedef struct {
    Vector origin;
    Vector delta;
} Sweep;

typedef struct Query Query;
struct Query {
    Model *model;
    Matrix *bones;
    u16 *boneOfPart;
    s32 key;
    s32 (*report)(Query *, u32, const u16 *, const Vector *, const Vector, const Vector);
    s32 (*visit)(Query *, const Node *, const Vector, const Vector, u32);
    s32 unknown18;
    Mesh *mesh;
    s32 allMeshes;
};

typedef s32 (*BoxTest)(const Vector, const Vector, const Vector);
typedef s32 (*TriangleTest)(const Sweep *, const u16 *, const Vector *, Query *, u32, u8);
typedef struct {
    Sweep *sweep;
    Query *query;
    u32 part;
    BoxTest boxTest;
    TriangleTest triangleTest;
} Walk;

extern f32 D_00721760;
void vu0_subtractVectors(Vector, const Vector, const Vector);
void vu0_invertAffineMatrix(Matrix, Matrix);
void vu0_multiplyMatrices(Matrix, Matrix, Matrix);
void i3d_transformPointAndDirection(Sweep *, Matrix, const Sweep *);

/* Counts the hits below one node, or returns -1 when a callback stops the query. */
s32 i3d_queryNode(Walk *walk, const Vector *vertices, const Vector parentCenter, const Vector parentExtent,
                  const Node *node, u8 twoSided)
{
    Vector center, extent, offset;
    f32 x = parentExtent[0] * (1.0f / 127.0f);
    f32 y = parentExtent[1] * (1.0f / 127.0f);
    f32 z = parentExtent[2] * (1.0f / 127.0f);
    s32 hits, i, count, result;
    Query *query;

    center[0] = parentCenter[0] + x * node->center[0];
    center[1] = parentCenter[1] + y * node->center[1];
    center[2] = parentCenter[2] + z * node->center[2];
    center[3] = 0.0f;
    extent[0] = x * node->extent[0];
    extent[1] = y * node->extent[1];
    extent[2] = z * node->extent[2];
    extent[3] = 0.0f;
    vu0_subtractVectors(offset, walk->sweep->origin, center);
    hits = walk->boxTest(offset, walk->sweep->delta, extent) != 0;
    if (hits) {
        query = walk->query;
        count = node->count;
        if (query->visit && !query->visit(query, node, center, extent, walk->part))
            return -1;
        if (count & 0x8000) {
            const Triangle *triangles = node->items;
            const Sweep *sweep = walk->sweep;
            u32 part = walk->part;
            TriangleTest test = walk->triangleTest;
            count &= 0x7FFF;
            for (i = 0; i < count; i++) {
                result = test(sweep, triangles[i].indices, vertices, query, part, twoSided);
                if (result < 0) {
                    hits = -1;
                    break;
                }
                hits += result;
            }
        } else {
            const Node *children = node->items;
            for (i = 0; i < count; i++) {
                result = i3d_queryNode(walk, vertices, center, extent, &children[i], twoSided);
                if (result < 0) {
                    hits = -1;
                    break;
                }
                hits += result;
            }
        }
    }
    return hits;
}

/* Tests a sweep against every mesh of a model, in the space of the bone that moves it. */
s32 i3d_queryModel(Query *query, const Sweep *sweep, Matrix world, BoxTest boxTest, TriangleTest triangleTest)
{
    Matrix inverse;
    Sweep local;
    Walk walk;
    Model *model = query->model;
    s32 partCount = model->partCount;
    s32 total = 0;
    s32 boned = 1;
    u8 twoSided;
    u8 allMeshes = query->allMeshes != 0;
    s32 i, j, count;

    /* matching device: orders the first stores of the walk record. */
    __asm__("" : "=m"(walk));
    walk.sweep = &local;
    walk.query = query;
    walk.part = 0;
    walk.boxTest = boxTest;
    walk.triangleTest = triangleTest;
    twoSided = model->twoSided != 0;
    if (!query->boneOfPart || !query->bones) {
        vu0_invertAffineMatrix(inverse, world);
        i3d_transformPointAndDirection(&local, inverse, sweep);
        boned = 0;
    }
    for (i = 0; i < partCount; i++) {
        if (model->parts[i].enabled) {
            count = model->parts[i].meshCount;
            if (boned) {
                if (query->boneOfPart[i] == 0xFFFF)
                    continue;
                vu0_multiplyMatrices(inverse, world, query->bones[query->boneOfPart[i]]);
                vu0_invertAffineMatrix(inverse, inverse);
                i3d_transformPointAndDirection(&local, inverse, sweep);
            }
            walk.part = i;
            for (j = 0; j < count; j++) {
                Mesh *mesh = &model->parts[i].meshes[j];
                if (allMeshes || mesh->key == query->key) {
                    query->mesh = mesh;
                    total += i3d_queryNode(&walk, mesh->vertices, mesh->center, mesh->extent, mesh->root, twoSided);
                }
            }
        }
    }
    return total;
}

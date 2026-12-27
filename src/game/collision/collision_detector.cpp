/*
 * The collision detector: its shapes (sphere, box, cylinder and geometry with triangles), the tests of each, and the searches.
 * include/game/collision/collision_detector.h explains the classes; docs/game/collision.md shows how the game uses them.
 *
 * The order is that of the executable: geometries and lists of results first, then what the shapes have in common (entering the
 * tree, drawing), the search in triangles, the tests of the four kinds, and the detector itself.
 */
#include "game/collision/collision_detector.h"
#include "name_compare.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

struct SkeletonPose {
    u8 unknown_00[0x40];
} __attribute__((aligned(16)));

/*
 * A search in the triangles of a geometry. The functions i3d_queryModelSphere (a sphere), i3d_queryModelSegment (a line) and i3d_queryModelSphereAlongSegment (a
 * sphere on its way) go through the tree of the geometry and call the method for each triangle that is touched; it says
 * whether to go on. place is the number of the node in the upper half and of the part in the lower one.
 */
struct MeshSearch {
    CollisionMesh *mesh;
    s32 *matrices;              /* Matrix; matching device: s32, as the next one */
    const s32 *matrixOf;        /* two numbers of 16 bits */
    s32 node;                   /* 0x0C: only the triangles of this node: coll_wall */
    s32 (*callback)(MeshSearch *self, s32 place, const CollisionTriangle *triangle);    /* 0x10: a pointer to a method */
    s32 adjustment;
    void *result;               /* 0x18: what the callback fills */
    u8 unknown_1C[0x30 - 0x1C];
};

/* What is known of the nearest hit so far. The four words in the middle go in pairs: the search writes the shape that it looks
 * at now, a hit copies it. */
struct NearestHit {
    f32 nearest;                /* the part of the way */
    s32 attribute;
    u8 include, exclude;
    void *object;               /* 0x0C */
    void *currentObject;        /* 0x10 */
    s32 shape;
    s32 currentShape;
    simd::Vector point, normal; /* 0x20: in the space of the geometry; normal points into the wall */

    NearestHit(f32 limit, s32 wanted, s32 unwanted) : nearest(limit), include(wanted), exclude(unwanted)
    {
        point = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
        normal = simd_Vector_make(1.0f, 0.0f, 0.0f, 1.0f);
    }
};

/* The same with the corners of the triangle. */
struct NearestTriangle {
    f32 nearest;
    s32 attribute;
    u8 include, exclude;
    void *object;
    void *currentObject;
    s32 shape;
    s32 currentShape;
    simd::Vector point, normal;
    CornerPoint corner[3];      /* 0x40 */

    NearestTriangle(f32 limit, s32 wanted, s32 unwanted);
};

/* Where found triangles are collected, in world space. */
struct TriangleCollector {
    Matrix place;
    VectorList *corners, *normals;  /* 0x40 */
    NumberList *attributes;
    s32 count;                  /* 0x4C: stays 0 */
    u8 include, exclude;

    TriangleCollector(VectorList *c, VectorList *n, NumberList *a, u8 wanted, u8 unwanted)
        : corners(c), normals(n), attributes(a), count(0), include(wanted), exclude(unwanted) {}
};

/* What the three functions of the search in triangles take: a sphere (w is the radius), a line, a sphere on its way. */
struct MeshPathQuery {
    simd::Vector start;
    simd::Vector way[3];        /* three times the same; the first one is read */
};

/* The box around each shape is entered in the tree with the shape as its item. */
extern "C" {
extern u8 wallsAreTwoSided;           /* a line also hits triangles from behind; for the searches in triangles that follow */
extern SearchList<MeshPrim> drawnMeshes;    /* geometries that wait for meshPrims_draw */
extern bool meshIsTouched;              /* a triangle touches the shape of the present search */
extern Matrix mirrorMatrix;

void *_Znwj(u32);
void _ZdlPv(void *);
void *MemoryManager_allocate(u32 size, const char *tag, const char *signature);  /* memory with a tag */
void MemoryManager_free(void *memory);
s32 MemoryPool_construct(BlockPool *self, s32 size, s32 count, s32);
void *MemoryPool_allocate(BlockPool *self);
void MemoryPool_free(BlockPool *self, void *block);

/* the geometry with triangles */
s32 I3dCollisionData_offsetsToPointers(CollisionMesh *mesh);     /* turns the distances in the file into pointers */
u16 I3dCollisionData_getPartCount(CollisionMesh *mesh);     /* number of nodes */
s32 I3dCollisionData_getPartName(CollisionMesh *mesh, s32 node);   /* the name of a node */
s32 I3dCollisionData_findKey(CollisionMesh *mesh, const char *node);   /* the number of a node, or -1 */
s32 I3dCollisionData_setTwoSided(CollisionMesh *mesh, u8 twoSided);
void i3d_setQueryTolerance(f32 tolerance);
s32 i3d_queryModelSphere(MeshSearch *search, simd::Vector *sphere, Matrix *place);
s32 i3d_queryModelSegment(MeshSearch *search, MeshPathQuery *line, Matrix *place);
s32 i3d_queryModelSphereAlongSegment(MeshSearch *search, MeshPathQuery *path, Matrix *place);

/* the skeleton of a model */
s32 I3dModelData_offsetsToPointers(Skeleton *skeleton);
u32 I3dModelData_getNodeCount(Skeleton *skeleton);      /* number of bones */
s32 I3dModelData_findNode(Skeleton *skeleton, s32 name);    /* the number of a bone, or -1 */
void I3dModelData_getLocalMatrices(Skeleton *skeleton, SkeletonPose *pose);
void I3dModelData_composeMatrices(Skeleton *skeleton, Matrix *matrices, SkeletonPose *pose);

/* tests between two shapes: sphere, box with its axes, cylinder; line and path as start and way. */
f32 i3d_distanceSqPointPoint(simd::Vector *a, simd::Vector *b);                /* the square of a distance */
s32 i3d_testSphereSphere(simd::Vector *sphere, simd::Vector *other);
s32 i3d_testSphereSegment(simd::Vector *sphere, simd::Vector *start, simd::Vector *way);
s32 i3d_testSphereSphereAlongSegment(simd::Vector *sphere, simd::Vector *start, simd::Vector *way);
s32 i3d_intersectSphereSegment(simd::Vector *start, simd::Vector *way, simd::Vector *sphere, f32 *enter, f32 *leave);
s32 i3d_testCylinderSphere(simd::Vector *bottom, simd::Vector *axis, simd::Vector *sphere);
s32 i3d_testCylinderSegment(simd::Vector *bottom, simd::Vector *axis, simd::Vector *start, simd::Vector *way);
s32 i3d_testCylinderSphereAlongSegment(simd::Vector *bottom, simd::Vector *axis, simd::Vector *start, simd::Vector *way);
s32 i3d_testOrientedBoxSegment(simd::Vector *start, simd::Vector *way, simd::Vector *half, Matrix *place);
s32 i3d_testOrientedBoxSphereAlongSegment(simd::Vector *start, simd::Vector *way, simd::Vector *half, Matrix *place);
s32 i3d_testOrientedBoxSphere(simd::Vector *sphere, simd::Vector *half, Matrix *place);
s32 i3d_intersectOrientedBoxSegment(simd::Vector *start, simd::Vector *way, simd::Vector *half, Matrix *place, f32 *enter, f32 *leave);

void boss_Matrix_construct(Matrix *to, u128 x, u128 y, u128 z, u128 position);  /* the constructor from four rows */
struct DrawnPrim;
void MeshPrim_drawTriangles(const DrawnPrim *self, void *packets);

/* Draws a geometry; the numbers are those of its nodes. */
void terrainWires_draw(void *body, void *packets, Matrix *place, s32 node);
/* The list of the geometries that move with a model: adds one for a bone. */
void *Model_getCollision(void *model);
void ModelCollision_addPart(void *list, CollisionMesh *mesh, const simd::Octaword *bone);
s32 screen_isPictureDropped();                        /* not 0: nothing is drawn for debugging now, probably */
}

/* --- Geometries --- */

/* The nodes of the geometry follow the bones of the same names; the matrices are those of the skeleton at rest. */
CollisionBody::CollisionBody(CollisionMesh *geometry, Skeleton *skeleton) : mesh(geometry)
{
    I3dCollisionData_offsetsToPointers(geometry);
    count = I3dCollisionData_getPartCount(geometry);
    I3dModelData_offsetsToPointers(skeleton);
    matrices = new Matrix[I3dModelData_getNodeCount(skeleton)];
    for (s32 i = 0; i < count; ++i) {
        s32 bone = I3dModelData_findNode(skeleton, I3dCollisionData_getPartName(geometry, (u16)i));
        matrixOf[i] = bone < 0 ? -1 : (s16)bone;
    }
    SkeletonPose pose[count];
    Matrix *rest = matrices.first;
    I3dModelData_getLocalMatrices(skeleton, pose);
    I3dModelData_composeMatrices(skeleton, rest, pose);
    wallNode = I3dCollisionData_findKey(geometry, "coll_wall");
}

/* All nodes stand at the same place: place, seen from the matrix with which the body is entered later. */
CollisionBody::CollisionBody(CollisionMesh *geometry, const Matrix &place) : mesh(geometry)
{
    I3dCollisionData_offsetsToPointers(geometry);
    count = I3dCollisionData_getPartCount(geometry);
    matrices = new Matrix[count];
    for (s32 i = 0; i < count; ++i)
        matrices[i] = place;
    for (s32 i = 0; i < count; ++i)
        matrixOf[i] = 0;
    wallNode = I3dCollisionData_findKey(geometry, "coll_wall");
}

CollisionBody::CollisionBody(const CollisionBody &other) : mesh(other.mesh), wallNode(other.wallNode), count(other.count)
{
    matrices = new Matrix[count];
    for (s32 i = 0; i < count; i++) {
        /* matching device: the distance in bytes is added in front of the beginning. */
        Matrix *to = (Matrix *)((i << 6) + (s32)matrices.first);
        const Matrix *from = (const Matrix *)((i << 6) + (s32)other.matrices.first);
        *to = *from;
        matrixOf[i] = other.matrixOf[i];
    }
}

CollisionBody::~CollisionBody()
{
    delete[] matrices.first;
}

/* --- Lists of results --- */

/* A search hands over what it found: count objects and the numbers of their shapes. */
extern "C" void FoundShapes_set(FoundShapes *self, void *const *objects, const s32 *shapes, s32 count)
{
    if (self->count != count) {
        delete[] self->entries;
        self->count = count;
        self->entries = new FoundShape[count];
    }
    for (s32 i = 0; i < self->count; i++) {
        self->entries[i].object = objects[i];
        self->entries[i].shape = shapes[i];
    }
}

/* The same for triangles: three corners, a normal and an attribute for each. */
extern "C" void FoundTriangles_set(FoundTriangles *self, const CornerPoint (*corners)[3], const simd::Vector *normals,
                                   const s32 *attributes, s32 count)
{
    if (self->count != count) {
        delete[] self->entries;
        self->count = count;
        self->entries = new FoundTriangle[count];
    }
    s32 i = 0;
    if (self->count > 0) {
        FoundTriangle *entries = self->entries;
        const s32 *attribute = attributes;
        const simd::Vector *normal = normals;
        const CornerPoint(*corner)[3] = corners;
        do {
            /* matching device: the distance in bytes is added in front of the beginning. */
            FoundTriangle &found = *(FoundTriangle *)(i * sizeof(FoundTriangle) + (u32)entries);
            s32 row = *attribute++;
            i++;
            found.corner[0].position = (*corner)[0].position;
            found.attribute = row;
            found.corner[1].position = (*corner)[1].position;
            found.corner[2].position = (*corner)[2].position;
            corner++;
            found.normal = *normal++;
        } while (i < self->count);
    }
}

/* --- The loaded geometries --- */

CollisionMeshes::CollisionMeshes()
{
    CollisionMeshList *made = (CollisionMeshList *)_Znwj(sizeof(CollisionMeshList));
    MemoryPool_construct(&made->pool, 0x70, 32, 0);
    list = made;
    made->first = 0;
}

extern "C" {

/* The one list of the game; made at the first call. */
CollisionMeshes *getCollisionMeshes()
{
    static CollisionMeshes meshes;
    return &meshes;
}

/* The loader calls it for every "i3c" file of an archive (Package_addResources). Always returns 1. */
s32 CollisionMeshes_add(CollisionMeshes *self, const simd::Octaword *name, const simd::Octaword *model,
                        const simd::Octaword *parent, CollisionMesh *mesh)
{
    CollisionMeshList *list = self->list;
    NamedCollisionMesh *entry = (NamedCollisionMesh *)MemoryPool_allocate(&list->pool);
    entry->next = 0;
    entry->name = *name;
    entry->next = list->first;
    list->first = entry;
    entry->mesh = mesh;
    entry->model = *model;
    entry->parent = *parent;
    return 1;
}

u8 CollisionMeshList_remove(CollisionMeshList *self, const simd::Octaword *name);
s32 CollisionMeshList_attachTo(CollisionMeshList *self, const simd::Octaword *modelName, void *model);
CollisionMesh *CollisionMeshList_find(CollisionMeshList *self, const simd::Octaword *name);

/* When the archive is thrown out again. */
s32 CollisionMeshes_remove(CollisionMeshes *self, const simd::Octaword *name)
{
    return CollisionMeshList_remove(self->list, name);
}

/* The vehicles and the objects of the stage call it when their model is made. */
void CollisionMeshes_attachTo(CollisionMeshes *self, const simd::Octaword *modelName, void *model)
{
    CollisionMeshList_attachTo(self->list, modelName, model);
}

/* Scales and bars look for the geometry of their boards and rods here. */
CollisionMesh *CollisionMeshes_find(CollisionMeshes *self, const simd::Octaword *name)
{
    return CollisionMeshList_find(self->list, name);
}

}

/* --- The boxes around the shapes, for the tree --- */

/* The w of a vector. matching device: the upper half moves down first, then its words turn. */
static inline f32 getW(u128 v)
{
    VecPairs high = __builtin_mips5900_pcpyud((VecPairs)v, (VecPairs)(u128)0);
    return getX((u128)__builtin_mips5900_prot3w((VecWords)high));
}

/* A number without its sign. matching device: the instruction itself. */
static inline f32 absolute(f32 value)
{
    f32 result;
    asm("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

/* matching device: the 128 bits of a vector go through a general register on their way to the vector unit, and back. */
static inline Vec fromBits(u128 bits) { return (Vec)bits; }
static inline u128 toBits(Vec v) { return (u128)v; }

/* A matrix without a constructor. */
struct MatrixRows {
    simd::Vector row[4];
};

/* As transform. matching device: every operand goes through a general register. */
static inline Vec transformBits(const MatrixRows &m, const simd::Vector &v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, fromBits(m.row[0].quad), fromBits(v.quad), 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, fromBits(m.row[1].quad), fromBits(v.quad), 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, fromBits(m.row[2].quad), fromBits(v.quad), 4, r);
    return __builtin_mips5900_vmaddbc(15, r, fromBits(m.row[3].quad), fromBits(v.quad), 8, r);
}

/* Writes the matrix that changes nothing into both.
 * matching device: the types of the stores and their order fix the order of the instructions. */
static inline void setUnit(MatrixRows &scale, MatrixRows &m)
{
    VecPairs zero = (VecPairs)(s128)0;
    VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(w, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    VecWords z = __builtin_mips5900_prot3w(x);
    *(u128 *)&m.row[0] = (u128)x;
    *(u128 *)&m.row[3] = (u128)w;
    *(Vec *)&m.row[1] = (Vec)y;
    *(u128 *)&m.row[2] = (u128)z;
    *(u128 *)&scale.row[0] = (u128)x;
    *(u128 *)&scale.row[1] = (u128)y;
    *(u128 *)&scale.row[2] = (u128)z;
    *(u128 *)&scale.row[3] = (u128)m.row[3].quad;
}

/* The same in the order of BoxPrim::addTo. */
static inline __attribute__((always_inline)) void setUnitForBox(MatrixRows &scale, MatrixRows &m)
{
    VecPairs zero = (VecPairs)(s128)0;
    VecWords w = (VecWords)__builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = (VecPairs)__builtin_mips5900_pcpyud((VecPairs)w, zero);
    Vec x = (Vec)__builtin_mips5900_prot3w((VecWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VecWords)x);
    *(Vec *)&m.row[3] = (Vec)w;
    *(u128 *)&m.row[1] = (u128)y;
    *(VecPairs *)&scale.row[1] = (VecPairs)y;
    *(u128 *)&scale.row[0] = (u128)x;
    *(u128 *)&m.row[0] = (u128)x;
    *(Vec *)&scale.row[3] = (Vec)w;
    *(VecWords *)&m.row[2] = (VecWords)z;
    *(Vec *)&scale.row[2] = (Vec)z;
}

/* Lane::set with the number of another lane. matching device: the number and the word made of it share a register, and the
 * mask is there first. */
static inline void setLaneFrom(const Lane &to, const Lane &from)
{
    VecPairs mask, word;
    u128 old, shifted;
    s32 shift;
    f32 value;
    mask = (VecPairs)(u128)0xFFFFFFFF;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(from.index * 4), "r"(from.vector->quad));
    asm("sll %0,%1,0" : "=r"(value) : "0"(shifted));
    shift = 16 - to.index * 4;
    old = to.vector->quad;
    asm("pand %0,%1,%2" : "=r"(word) : "0"(value), "r"(mask));
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,%0,%0" : "+r"(word) : "r"(shift));
    asm("qfsrv %0,%0,%0" : "+r"(mask), "+r"(word) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (VecPairs)(u128)0);
    mask = __builtin_mips5900_pand((VecPairs)old, mask);
    mask = __builtin_mips5900_por(mask, word);
    to.vector->quad = (u128)mask;
}

/* As transform. matching device: the rows are plain vectors, and the vector is an argument by reference. */
static inline Vec transformInMemory(const Vec *row, const Vec &v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, row[0], v, 1, vecUnit);
    r = __builtin_mips5900_vmaddbc(15, r, row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, row[3], v, 8, vecUnit);
}

/* Center and half the size of the box around the cube from -1 to 1 that the matrix moves. */
extern "C" void getBoxAround(MatrixRows place, simd::Vector *center, simd::Vector *half)
{
    s128 corners[8];
    corners[0] = makeVecHighFirst(-1.0f, -1.0f, -1.0f, 1.0f);
    corners[1] = makeVecHighFirst(1.0f, -1.0f, -1.0f, 1.0f);
    corners[2] = makeVecHighFirst(-1.0f, -1.0f, 1.0f, 1.0f);
    corners[3] = makeVecHighFirst(1.0f, -1.0f, 1.0f, 1.0f);
    corners[4] = makeVecHighFirst(-1.0f, 1.0f, -1.0f, 1.0f);
    corners[5] = makeVecHighFirst(1.0f, 1.0f, -1.0f, 1.0f);
    corners[6] = makeVecHighFirst(-1.0f, 1.0f, 1.0f, 1.0f);
    corners[7] = makeVecHighFirst(1.0f, 1.0f, 1.0f, 1.0f);

    Vec high, low;
    s32 i = 0;
    do {
        Vec corner = transformInMemory((const Vec *)&place, *(const Vec *)&corners[i]);
        if (i == 0) {
            high = __builtin_mips5900_vadd(7, vecUnit, corner, high);
            low = __builtin_mips5900_vadd(7, vecUnit, corner, low);
        } else {
            high = __builtin_mips5900_vmax(7, high, corner, high);
            low = __builtin_mips5900_vmini(7, low, corner, low);
        }
    } while (++i < 8);

    Vec sum, size;
    sum = __builtin_mips5900_vadd(7, high, low, sum);
    *center = __builtin_mips5900_vmulf(7, sum, 0.5f, sum);
    size = __builtin_mips5900_vsub(7, high, low, size);
    *half = __builtin_mips5900_vmulf(7, size, 0.5f, size);
}

void SpherePrim::addTo(AABBTree *tree)
{
    f32 radius = getW(center);
    simd::Vector half;
    half = makeVec(radius, radius, radius, 0.0f);
    AABBTree_add(tree, &center, &half, this);
}

void BoxPrim::addTo(AABBTree *tree)
{
    const simd::Vector *size = &half;
    s32 z = 2;  /* matching device: this number and the addresses are ready before the first call. */
    MatrixRows world, scale, product;
    simd::Vector center, around;
    simd::Vector *middle = &center;
    simd::Vector *halfAround = &around;
    const Matrix *own = &place;
    Matrix_construct(&world);
    Matrix_construct(&product);
    setUnitForBox(scale, product);
    setLaneFrom(lane(scale.row[0], 0), Lane(size, 0));
    lane(scale.row[1], 1) = Lane(size, 1);
    lane(scale.row[2], z) = Lane(size, z);
    Matrix_construct(&product);
    Matrix_multiply((Matrix *)&product, own, (const Matrix *)&scale);
    world = product;
    getBoxAround(world, middle, halfAround);
    AABBTree_add(tree, middle, halfAround, this);
}

/* The box around the axis, larger by the radius on all sides. */
void CylinderPrim::addTo(AABBTree *tree)
{
    simd::Vector middle, half;
    Lane radius(&bottom, 3), x(&axis, 0), y(&axis, 1), z(&axis, 2);
    Vec way, size;
    way = __builtin_mips5900_vmulf(15, fromBits(axis.quad), 0.5f, way);
    way = __builtin_mips5900_vadd(15, fromBits(bottom.quad), way, way);
    middle.quad = toBits(way);
    Vec extent = fromBits(makeVec(absolute(x), absolute(y), absolute(z), 0.0f));
    f32 r = radius;
    size = __builtin_mips5900_vmulf(15, extent, 0.5f, size);
    size = __builtin_mips5900_vadd(15, size, fromBits(makeVec(r, r, r, 0.0f)), size);
    half.quad = toBits(size);
    AABBTree_add(tree, &middle, &half, this);
}

/* The box around all parts of the node coll_wall. */
void MeshPrim::addTo(AABBTree *tree)
{
    Vec high, low;
    s32 found = 0;
    CollisionMesh *mesh = body.mesh;
    s32 nodes = mesh->size();
    /* matching device: this branch is never taken and is removed; it only makes the number look as if it could be below 0, so
     * the test in front of the loop keeps its form. The same is done for the parts. */
    s32 never = (s32)tree & 1;
    never >>= 1;
    if (never)
        nodes = -1;
    for (s32 i = 0; i < nodes; i++) {
        CollisionNode *node = &mesh->nodes[i];
        s32 parts = node->size();
        s32 never = (s32)tree & 1;
        never >>= 1;
        if (never)
            parts = parts - 0x20000;
        for (s32 j = 0; j < parts; j++) {
            CollisionPart *part = &node->parts[j];
            if (part->node == body.wallNode) {
                u128 halfBits = part->half.quad;
                u128 centerBits = part->center.quad;
                /* matching device: both vectors are read before one of them moves to the vector unit. */
                asm("" : "=r"(halfBits) : "0"(halfBits), "r"(centerBits));
                Vec half = (Vec)halfBits;
                Vec center = (Vec)centerBits;
                Vec lower, upper;
                lower = __builtin_mips5900_vsub(7, center, half, lower);
                upper = __builtin_mips5900_vadd(7, center, half, upper);
                if (!found) {
                    high = __builtin_mips5900_vadd(7, center, half, high);
                    found = 1;
                    low = __builtin_mips5900_vsub(7, center, half, low);
                } else {
                    high = __builtin_mips5900_vmax(7, high, upper, high);
                    low = __builtin_mips5900_vmini(7, low, lower, low);
                }
            }
        }
    }
    if (found == 1) {
        MatrixRows scale, product;
        simd::Vector around, unused, center;
        s32 z = 2;  /* matching device: this number and the address are ready before the first call. */
        const Matrix *own = &place;
        Vec size, sum;
        size = __builtin_mips5900_vsub(7, high, low, size);
        sum = __builtin_mips5900_vadd(7, high, low, sum);
        size = __builtin_mips5900_vmulf(7, size, 0.5f, size);
        sum = __builtin_mips5900_vmulf(7, sum, 0.5f, sum);
        around.quad = (u128)size;
        simd::Vector *half = &around;
        u128 middle = (u128)sum;
        Matrix_construct(&product);
        setUnit(scale, product);
        lane(scale.row[0], 0) = (f32)Lane(half, 0);
        lane(scale.row[1], 1) = (f32)Lane(half, 1);
        lane(scale.row[2], z) = (f32)Lane(half, z);
        Matrix_construct(&product);
        Matrix_multiply((Matrix *)&product, own, (const Matrix *)&scale);
        getBoxAround(product, &unused, half);
        simd::Vector *out = &center;
        Vec moved, position;
        moved = __builtin_mips5900_vmulbc(15, fromBits(place.row[0].quad), fromBits(middle), 1, moved);
        moved = __builtin_mips5900_vmaddbc(15, moved, fromBits(place.row[1].quad), fromBits(middle), 2, moved);
        moved = __builtin_mips5900_vmaddbc(15, moved, fromBits(place.row[2].quad), fromBits(middle), 4, moved);
        position = __builtin_mips5900_vmaddbc(15, moved, fromBits(place.row[3].quad), vecUnit, 8, position);
        center.quad = (u128)position;
        AABBTree_add(tree, out, half, this);
    }
}

/* --- Drawing, for debugging --- */

void SpherePrim::draw(u128 color)
{
    DbgDraw &draw = debugDraw();
    DbgDraw_addSphere(&draw, center, color, 0, Lane(&center, 3));
}

void BoxPrim::draw(u128 color)
{
    const simd::Vector *size = &half;
    s32 z = 2;  /* matching device: this number is ready before the first call. */
    MatrixRows world, scale, product;
    Matrix_construct(&world);
    Matrix_construct(&product);
    setUnit(scale, product);
    lane(scale.row[0], 0) = Lane(size, 0) * 2.0f;
    lane(scale.row[1], 1) = Lane(size, 1) * 2.0f;
    lane(scale.row[2], z) = Lane(size, z) * 2.0f;
    const Matrix *own = &place;
    Matrix_construct(&product);
    Matrix_multiply((Matrix *)&product, own, (const Matrix *)&scale);
    world = product;
    DbgDraw_addBox(&debugDraw(), (Matrix *)&world, color, 0);
}

extern "C" void MeshPrimList_insert(SearchList<MeshPrim> *list, MeshPrim *place, const MeshPrim &item);

/* matching device: the end is an argument by reference, which keeps the last call from becoming a jump. */
static inline void appendAt(SearchList<MeshPrim> *list, MeshPrim *const &end, const MeshPrim &item)
{
    if (end != list->limit) {
        new (end) MeshPrim(item);
        list->last++;
    } else
        MeshPrimList_insert(list, end, item);
}

/* A geometry is not drawn here: that needs the packets of the picture. It is noted for meshPrims_draw. */
void MeshPrim::draw(u128)
{
    SearchList<MeshPrim> *list = &drawnMeshes;
    MeshPrim *end = list->last;
    appendAt(list, end, *this);
}

/* --- The search in triangles --- */

/* How far outside of an edge a line may still hit a triangle. Nothing in the game calls it. */
extern "C" void setTriangleEdgeTolerance(f32 tolerance)
{
    i3d_setQueryTolerance(tolerance);
}

/* The words of a vector that is not aligned to 16 bytes, probably. */
struct FourFloats {
    f32 x, y, z, w;
};

static inline u128 load(const FourFloats &v) { return makeVec(v.x, v.y, v.z, v.w); }
static inline u128 load(const CollisionVertex &v) { return makeVec(v.x, v.y, v.z, v.flagBits()); }

extern "C" {
void std_vector_Vector_pushBack(VectorList *list, const simd::Vector &item);                         /* push_back */
void std_vector_Vector_insertAux(VectorList *list, simd::Vector *place, const simd::Vector &item);    /* insertion, with more memory */
void NumberList_insert(NumberList *list, s32 *place, const s32 &item);
}

/* As transformPoint. matching device: the rows go through a general register. */
static inline Vec transformPointBits(const Matrix &m, Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, fromBits(m.row[0].quad), v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, fromBits(m.row[1].quad), v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, fromBits(m.row[2].quad), v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, fromBits(m.row[3].quad), vecUnit, 8, r);
}

static inline void append(VectorList *list, const simd::Vector &item)
{
    if (list->last != list->limit) {
        new (list->last) simd::Vector(item);
        ++list->last;
    } else
        std_vector_Vector_insertAux(list, list->last, item);
}

static inline void append(NumberList *list, const s32 &item)
{
    if (list->last != list->limit) {
        new (list->last) s32(item);
        ++list->last;
    } else
        NumberList_insert(list, list->last, item);
}

extern "C" {

/* The callbacks. A triangle does not count if its flags let the one who asks pass. */

/* For the questions with yes or no: the first triangle ends the search. */
s32 noteAnyTriangle(MeshSearch *self, s32 place, const CollisionTriangle *triangle)
{
    CollisionVertex *corner = &self->mesh->nodes[place >> 16].parts->vertices[triangle->corner[0]];
    if (!(((NearestHit *)self->result)->exclude & corner->passes())) {
        meshIsTouched = true;
        return 0;
    }
    return 1;
}

/* For a line and a sphere on its way: w of the hit is the part of the way. Goes on, there may be a nearer one. */
s32 keepNearestHit(MeshSearch *self, s32 place, const CollisionTriangle *triangle, s32, const FourFloats *normal,
                   const FourFloats *hit)
{
    NearestHit *best = (NearestHit *)self->result;
    f32 way = hit->w;
    if (way < best->nearest) {
        CollisionVertex *corner = &self->mesh->nodes[place >> 16].parts->vertices[triangle->corner[0]];
        if (!(best->exclude & corner->passes())) {
            best->point = makeVecHighFirst(hit->x, hit->y, hit->z, way);
            best->normal = makeVecHighFirst(normal->x, normal->y, normal->z, normal->w);
            best->shape = best->currentShape;
            best->object = best->currentObject;
            best->nearest = way;
            best->attribute = corner->attribute();
        }
    }
    return 1;
}

/* For the triangles around a sphere: adds the triangle to the lists, in world space. 129 triangles end the search. */
s32 collectTriangle(MeshSearch *self, s32 place, const CollisionTriangle *triangle)
{
    TriangleCollector *to = (TriangleCollector *)self->result;
    if (to->normals->size() > 128)
        return 0;

    CollisionVertex *vertices = self->mesh->nodes[place >> 16].parts->vertices;
    CollisionVertex *corner = &vertices[triangle->corner[0]];
    const u32 *flags = &corner->flags;
    if (!(to->exclude & *(const u8 *)flags)) {
        u128 a = corner->quad();
        u128 b = vertices[triangle->corner[1]].quad();
        u128 c = vertices[triangle->corner[2]].quad();

        simd::Vector first, second, third, normal;
        first.quad = toBits(transformPointBits(to->place, fromBits(a)));
        append(to->corners, first);
        second.quad = toBits(transformPointBits(to->place, fromBits(b)));
        std_vector_Vector_pushBack(to->corners, second);
        third.quad = toBits(transformPointBits(to->place, fromBits(c)));
        std_vector_Vector_pushBack(to->corners, third);

        Vec ac, ab;
        ac = __builtin_mips5900_vsub(15, fromBits(a), fromBits(c), ac);
        ab = __builtin_mips5900_vsub(15, fromBits(a), fromBits(b), ab);
        normal.quad = toBits(normalized(rotate(to->place, cross(ac, ab))));
        std_vector_Vector_pushBack(to->normals, normal);

        s32 attribute = (*flags >> 8) & 0xFFFF;
        append(to->attributes, attribute);
    }
    return 1;
}

/* As keepNearestHit, with the corners of the triangle. */
s32 keepNearestTriangle(MeshSearch *self, s32 place, const CollisionTriangle *triangle, s32, const FourFloats *normal,
                        const FourFloats *hit)
{
    NearestTriangle *best = (NearestTriangle *)self->result;
    f32 way = hit->w;
    if (way < best->nearest) {
        CollisionVertex *vertices = self->mesh->nodes[place >> 16].parts->vertices;
        CollisionVertex *corner = &vertices[triangle->corner[0]];
        if (!(best->exclude & corner->passes())) {
            best->point = makeVec(hit->x, hit->y, hit->z, way);
            best->normal = load(*normal);
            best->corner[0].position = load(*corner);
            best->corner[1].position = load(vertices[triangle->corner[1]]);
            best->corner[2].position = load(vertices[triangle->corner[2]]);
            best->shape = best->currentShape;
            best->object = best->currentObject;
            best->nearest = way;
            best->attribute = corner->attribute();
        }
    }
    return 1;
}

/* The fields of a MeshPrim one behind the other. matching device: the order of the loads depends on whether a field lies in a
 * struct inside of the struct. */
struct MeshPrimFields {
    const void *vtable;
    void *object;
    s32 shape, attribute;
    u8 include, exclude;
    simd::Vector place[4];
    CollisionMesh *mesh;
    s32 matrixOf;               /* two numbers of 16 bits */
    s32 wallNode, count;
    s32 *matrices;              /* Matrix */
};

/* Four ways to set up a search: which geometry, which callback, and where its results go. */

void MeshSearch_constructAny(MeshSearch *self, const MeshPrimFields *prim, NearestHit *result)
{
    CollisionMesh *mesh = prim->mesh;
    self->mesh = mesh;
    I3dCollisionData_setTwoSided(mesh, wallsAreTwoSided);
    self->result = result;
    self->node = prim->wallNode;
    s32 shape = prim->shape;
    self->matrices = prim->matrices;
    self->matrixOf = &prim->matrixOf;
    result->currentObject = prim->object;
    result->currentShape = shape;
    self->callback = noteAnyTriangle;
    self->adjustment = 0;
}

void MeshSearch_constructHit(MeshSearch *self, const MeshPrimFields *prim, NearestHit *result)
{
    CollisionMesh *mesh = prim->mesh;
    self->mesh = mesh;
    I3dCollisionData_setTwoSided(mesh, wallsAreTwoSided);
    self->result = result;
    self->node = prim->wallNode;
    s32 shape = prim->shape;
    self->matrices = prim->matrices;
    self->matrixOf = &prim->matrixOf;
    result->currentObject = prim->object;
    result->currentShape = shape;
    self->callback = (s32 (*)(MeshSearch *, s32, const CollisionTriangle *))keepNearestHit;
    self->adjustment = 0;
}

void MeshSearch_constructCollect(MeshSearch *self, const MeshPrimFields *prim, TriangleCollector *result)
{
    CollisionMesh *mesh = prim->mesh;
    self->mesh = mesh;
    I3dCollisionData_setTwoSided(mesh, wallsAreTwoSided);
    s32 *matrices = prim->matrices;
    s32 node = prim->wallNode;
    self->result = result;
    result->place = *(const Matrix *)prim->place;
    self->matrices = matrices;
    self->matrixOf = &prim->matrixOf;
    self->node = node;
    self->callback = collectTriangle;
    self->adjustment = 0;
}

void MeshSearch_constructTriangle(MeshSearch *self, const MeshPrimFields *prim, NearestTriangle *result)
{
    self->mesh = prim->mesh;
    I3dCollisionData_setTwoSided(self->mesh, wallsAreTwoSided);
    self->result = result;
    self->matrices = prim->matrices;
    self->matrixOf = &prim->matrixOf;
    self->node = prim->wallNode;
    self->callback = (s32 (*)(MeshSearch *, s32, const CollisionTriangle *))keepNearestTriangle;
    self->adjustment = 0;
}

}

/* --- A sphere against the others --- */

s32 SpherePrim::touchesPoint(const PointQuery *query)
{
    simd::Vector middle = center;
    simd::Vector point = query->point;
    f32 radius = getW(center);
    /* matching device: the point is stored before the radius is used. */
    asm("" : "+f"(radius) : : "memory");
    radius *= radius;
    return i3d_distanceSqPointPoint(&middle, &point) < radius;
}

s32 SpherePrim::touchesSphere(const SphereQuery *query)
{
    simd::Vector other[2];
    other[0] = withW(query->center.quad, query->radius);
    other[1] = center;
    return i3d_testSphereSphere(&other[0], &other[1]) != 0;
}

/* What the tests of a shape against a line or a path take. */
struct SphereLineTest {
    simd::Vector sphere, start, way;
};

s32 SpherePrim::touchesLine(const LineQuery *query)
{
    SphereLineTest test;
    test.sphere = center;
    Vec start = query->start;
    test.start = start;
    test.way = subtract(query->end, start);
    return i3d_testSphereSegment(&test.sphere, &test.start, &test.way) != 0;
}

s32 SpherePrim::touchesPath(const PathQuery *query)
{
    SphereLineTest test;
    u128 start = query->start;
    test.sphere = center;
    test.start = withW(start, query->radius);
    test.way = subtract(query->end, (Vec)start);
    return i3d_testSphereSphereAlongSegment(&test.sphere, &test.start, &test.way) != 0;
}

void SpherePrim::hitBySphere(const PathQuery *, f32 *, simd::Vector *, simd::Vector *, void **, s32 *, s32 *)
{
}

s32 SpherePrim::collectTriangles(const SphereQuery *, VectorList *, VectorList *, NumberList *)
{
    return 0;
}

void SpherePrim::findTriangle(const LineQuery *, f32 *, simd::Vector *, simd::Vector *, simd::Vector *, simd::Vector *, s32 *)
{
}

/* --- A box against the others --- */

/* matching device: Lane with an index that can change, which only lies in another place among the instructions. */
struct OpenLane {
    simd::Vector *const vector;
    s32 index;

    OpenLane(simd::Vector *v, s32 i) : vector(v), index(i) {}
    f32 at(s32 bytes) const
    {
        u128 shifted;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(bytes), "r"(vector->quad));
        return getX(shifted);
    }
    operator f32() const { return at(index * 4); }
};

/* The point is moved into the space of the box, in which it reaches from -1 to 1. */
static inline u8 isInsideUnitBox(simd::Vector &point, s32 none)
{
    u8 inside = 0;
    if (OpenLane(&point, 0).at(none) < 1.0f && OpenLane(&point, 0).at(none) > -1.0f
        && OpenLane(&point, 1) < 1.0f && OpenLane(&point, 1) > -1.0f
        && OpenLane(&point, 2) < 1.0f && OpenLane(&point, 2) > -1.0f)
        inside = 1;
    return inside;
}

/* Stores one row of a matrix as this type. matching device: the types fix the order of the stores. */
template <class T, class U> static inline void put(simd::Vector &row, U value) { *(T *)&row = (T)value; }

s32 BoxPrim::touchesPoint(const PointQuery *query)
{
    /* matching device: the distance of the first lane is kept in s1 and hidden from the compiler. */
    register s32 none asm("s1");
    asm("" : "=r"(none) : "0"(0));
    const Matrix *own = &place;
    MatrixRows world, scale, product;

    Matrix_construct(&world);
    Matrix_construct(&product);

    /* Both begin as the matrix that changes nothing. matching device: two rows have fixed registers. */
    VecPairs zero = (VecPairs)(s128)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    register VecWords y asm("t6");
    y = (VecWords)__builtin_mips5900_pcpyud((VecPairs)w, zero);
    put<VecWords>(product.row[1], y);
    put<VecWords>(product.row[3], w);
    u128 x = (u128)__builtin_mips5900_prot3w((VecWords)y);
    put<Vec>(product.row[0], x);
    register u128 z asm("t4");
    z = (u128)__builtin_mips5900_prot3w((VecWords)x);
    put<VecWords>(product.row[2], z);
    put<Vec>(scale.row[3], w);
    put<Vec>(scale.row[2], z);
    put<u128>(scale.row[0], x);
    put<u128>(scale.row[1], y);

    lane(scale.row[0], 0) = lane(half, 0);
    lane(scale.row[1], 1) = lane(half, 1);
    lane(scale.row[2], 2) = lane(half, 2);

    Matrix_construct(&product);
    Matrix_multiply((Matrix *)&product, own, (const Matrix *)&scale);
    world = product;
    Matrix_construct(&product);
    Matrix_invert((Matrix *)&product, (const Matrix *)&world);

    simd::Vector local;
    local.quad = toBits(transformBits(product, query->point));
    return isInsideUnitBox(local, none) != 0;
}

struct SphereBoxTest {
    simd::Vector sphere, half;
    MatrixRows place;
};

struct LineBoxTest {
    simd::Vector start, way, half;
    MatrixRows place;
};

s32 BoxPrim::touchesSphere(const SphereQuery *query)
{
    SphereBoxTest test;
    test.sphere = withW(query->center.quad, query->radius);
    test.half = half;
    test.place = *(const MatrixRows *)&place;
    return i3d_testOrientedBoxSphere(&test.sphere, &test.half, (Matrix *)&test.place) != 0;
}

s32 BoxPrim::touchesLine(const LineQuery *query)
{
    LineBoxTest test;
    Vec start = query->start;
    test.start = start;
    test.way = subtract(query->end, start);
    test.half = half;
    test.place = *(const MatrixRows *)&place;
    return i3d_testOrientedBoxSegment(&test.start, &test.way, &test.half, (Matrix *)&test.place) != 0;
}

s32 BoxPrim::touchesPath(const PathQuery *query)
{
    LineBoxTest test;
    u128 start = query->start;
    test.start = withW(start, query->radius);
    test.way = subtract(query->end, (Vec)start);
    test.half = half;
    test.place = *(const MatrixRows *)&place;
    return i3d_testOrientedBoxSphereAlongSegment(&test.start, &test.way, &test.half, (Matrix *)&test.place) != 0;
}

static inline void reportHit(const BoxPrim *self, const LineQuery *query, f32 *nearest, simd::Vector *point,
                             simd::Vector *normal, void **object, s32 *shape, s32 *attribute, u128 way, f32 t,
                             const MatrixRows &turn, const simd::Vector &side)
{
    *nearest = t;
    Vec step;
    step = __builtin_mips5900_vmulf(15, fromBits(way), t, step);
    point->quad = toBits(__builtin_mips5900_vadd(15, fromBits(query->start.quad), step, step));
    normal->quad = toBits(transformBits(turn, side));
    *object = self->object;
    *shape = self->shape;
    *attribute = self->attribute;
}

/* The test returns the number of the side (1 to 6) where the line enters the box in the lowest four bits (0: it begins inside),
 * that where it leaves it in the next four, and 0x100 if it hits at all. A line from inside hits where it leaves. */
void BoxPrim::hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal, void **hitObject,
                        s32 *hitShape, s32 *hitAttribute)
{
    /* matching device: the last pointer is kept in s6. */
    register s32 *row asm("s6");
    asm("" : "=r"(row) : "0"(hitAttribute));

    simd::Vector sides[7];
    LineBoxTest test;
    MatrixRows turn;
    f32 enter, leave;

    sides[0].quad = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
    sides[1].quad = makeVec(1.0f, 0.0f, 0.0f, 1.0f);
    sides[2].quad = makeVec(-1.0f, 0.0f, 0.0f, 1.0f);
    sides[3].quad = makeVec(0.0f, 1.0f, 0.0f, 1.0f);
    sides[4].quad = makeVec(0.0f, -1.0f, 0.0f, 1.0f);
    sides[5].quad = makeVec(0.0f, 0.0f, 1.0f, 1.0f);
    sides[6].quad = makeVec(0.0f, 0.0f, -1.0f, 1.0f);

    Vec d;
    d = __builtin_mips5900_vsub(15, fromBits(query->end.quad), fromBits(query->start.quad), d);
    u128 way = toBits(d);
    test.start = query->start;
    test.way.quad = way;
    /* matching device: the size and the first row are copied through s0 and v0. */
    register u128 size asm("s0") = half.quad;
    test.half.quad = size;
    register u128 x asm("v0") = place.row[0].quad;
    u128 y = place.row[1].quad;
    u128 z = place.row[2].quad;
    u128 center = place.row[3].quad;
    test.place.row[0].quad = x;
    test.place.row[1].quad = y;
    test.place.row[2].quad = z;
    test.place.row[3].quad = center;

    s32 result = i3d_intersectOrientedBoxSegment(&test.start, &test.way, &test.half, (Matrix *)&test.place, &enter, &leave);
    if (!(result & 0x100))
        return;

    turn.row[0].quad = place.row[0].quad;
    turn.row[1].quad = place.row[1].quad;
    turn.row[2].quad = place.row[2].quad;
    turn.row[3].quad = makeVec(0.0f, 0.0f, 0.0f, 1.0f);

/* matching device: the distance in bytes is added in front of the beginning. */
#define SIDE(number) *(simd::Vector *)((number) * 16 + (s32)sides)
    if (result & 0xF) {
        if (enter < *nearest)
            reportHit(this, query, nearest, point, normal, hitObject, hitShape, row, way, enter, turn, SIDE(result & 0xF));
    } else if (leave < *nearest) {
        reportHit(this, query, nearest, point, normal, hitObject, hitShape, row, way, leave, turn, SIDE((result >> 4) & 0xF));
    }
}

void BoxPrim::hitBySphere(const PathQuery *, f32 *, simd::Vector *, simd::Vector *, void **, s32 *, s32 *)
{
}

s32 BoxPrim::collectTriangles(const SphereQuery *, VectorList *, VectorList *, NumberList *)
{
    return 0;
}

void BoxPrim::findTriangle(const LineQuery *, f32 *, simd::Vector *, simd::Vector *, simd::Vector *, simd::Vector *, s32 *)
{
}

/* --- A cylinder against the others --- */

struct CylinderTest {
    simd::Vector bottom, axis;
    simd::Vector start, way;    /* a sphere has its center in start */
};

/* A line from the point to itself. */
s32 CylinderPrim::touchesPoint(const PointQuery *query)
{
    CylinderTest test;
    u128 point = query->point;
    test.bottom = bottom;
    test.axis = axis;
    test.start = point;
    test.way = point;
    return i3d_testCylinderSegment(&test.bottom, &test.axis, &test.start, &test.way) != 0;
}

s32 CylinderPrim::touchesSphere(const SphereQuery *query)
{
    struct { simd::Vector bottom, axis, sphere; } test;
    u128 center = query->center;
    /* matching device: the center is read first. */
    asm("" : "+r"(center) : : "memory");
    test.bottom = bottom;
    test.axis = axis;
    test.sphere = withW(center, query->radius);
    return i3d_testCylinderSphere(&test.bottom, &test.axis, &test.sphere) != 0;
}

s32 CylinderPrim::touchesLine(const LineQuery *query)
{
    CylinderTest test;
    test.bottom = bottom;
    test.axis = axis;
    Vec start = query->start;
    test.start = start;
    test.way = subtract(query->end, start);
    return i3d_testCylinderSegment(&test.bottom, &test.axis, &test.start, &test.way) != 0;
}

s32 CylinderPrim::touchesPath(const PathQuery *query)
{
    CylinderTest test;
    u128 start = query->start;
    /* matching device: the start is read first. */
    asm("" : "+r"(start) : : "memory");
    test.bottom = bottom;
    test.axis = axis;
    test.start = withW(start, query->radius);
    test.way = subtract(query->end, (Vec)start);
    return i3d_testCylinderSphereAlongSegment(&test.bottom, &test.axis, &test.start, &test.way) != 0;
}

void CylinderPrim::hitByLine(const LineQuery *, f32 *, simd::Vector *, simd::Vector *, void **, s32 *, s32 *)
{
}

void CylinderPrim::hitBySphere(const PathQuery *, f32 *, simd::Vector *, simd::Vector *, void **, s32 *, s32 *)
{
}

s32 CylinderPrim::collectTriangles(const SphereQuery *, VectorList *, VectorList *, NumberList *)
{
    return 0;
}

void CylinderPrim::findTriangle(const LineQuery *, f32 *, simd::Vector *, simd::Vector *, simd::Vector *, simd::Vector *, s32 *)
{
}

/* --- A geometry with triangles against the others: only the node coll_wall counts --- */

/* A point touches no triangle. */
s32 MeshPrim::touchesPoint(const PointQuery *)
{
    return 0;
}

/* The result of a question with yes or no: the callback only needs exclude; the rest is set because the struct has a
 * constructor. matching device: the original keeps two more copies of a vector behind it, which nothing reads. */
struct AnyHit {
    f32 nearest;
    s32 attribute;
    u8 include, exclude;
    void *object, *currentObject;
    s32 shape, currentShape;
    s128 point, normal;         /* matching device: not simd::Vector */
    Vec copies[2];
};

s32 MeshPrim::touchesSphere(const SphereQuery *query)
{
    MatrixRows matrix;
    MeshSearch search;
    union { u128 center; f32 lanes[4]; } sphere[2];
    AnyHit result;
    f32 zero = 0.0f;

    /* matching device: the rows have fixed registers on their way. */
    register u128 x asm("t4") = place.row[0].quad;
    register u128 y asm("t6") = place.row[1].quad;
    register u128 z asm("t5") = place.row[2].quad;
    u128 position = place.row[3].quad;
    matrix.row[0].quad = x;
    matrix.row[1].quad = y;
    matrix.row[2].quad = z;
    matrix.row[3].quad = position;
    result.nearest = zero;
    result.include = query->include;
    result.exclude = query->include;    /* include twice: probably a mistake; nothing asks the walls this question */
    result.point = simd_Vector_make(zero, zero, zero, 1.0f);
    result.normal = simd_Vector_make(1.0f, zero, zero, 1.0f);
    MeshSearch_constructAny(&search, (const MeshPrimFields *)this, (NearestHit *)&result);

    f32 radius = query->radius;
    /* matching device: the radius is read before the flag is cleared. */
    asm("" : "+f"(radius) : : "memory");
    meshIsTouched = false;
    u128 center = query->center.quad;
    sphere[0].center = center;
    *(u128 *)&result.copies[0] = center;
    *(u128 *)&result.copies[1] = center;
    sphere[0].lanes[3] = radius;
    i3d_queryModelSphere(&search, (simd::Vector *)sphere, (Matrix *)&matrix);
    return meshIsTouched;
}

s32 MeshPrim::touchesLine(const LineQuery *query)
{
    MatrixRows matrix;
    MeshSearch search;
    Vec line[2];
    AnyHit result;
    f32 zero = 0.0f;

    const MeshPrimFields *self = (const MeshPrimFields *)this;
    matrix.row[0].quad = self->place[0].quad;
    /* matching device: the first row is stored before the others are read. */
    asm("" : "+m"(matrix.row[0].quad));
    matrix.row[1].quad = self->place[1].quad;
    matrix.row[2].quad = self->place[2].quad;
    matrix.row[3].quad = self->place[3].quad;

    result.nearest = zero;
    result.include = query->include;
    result.exclude = query->exclude;
    result.point = simd_Vector_make(zero, zero, zero, 1.0f);
    result.normal = simd_Vector_make(1.0f, zero, zero, 1.0f);
    MeshSearch_constructAny(&search, (const MeshPrimFields *)this, (NearestHit *)&result);

    /* matching device: the arguments of the last call are set between the reads. */
    register MeshSearch *with asm("a0") = &search;
    register Vec *on asm("a1") = line;
    Vec start = query->start;
    asm("" : "+j"(start));
    Vec end = query->end;
    meshIsTouched = false;
    MatrixRows *at = &matrix;
    asm volatile("" : "+r"(at));
    asm("" : "+j"(end) : "r"(at));
    Vec way = __builtin_mips5900_vsub(15, end, start, end);
    line[0] = start;
    result.copies[0] = way;
    result.copies[1] = way;
    line[1] = way;

    i3d_queryModelSegment(with, (MeshPathQuery *)on, (Matrix *)at);
    return meshIsTouched;
}

/* Asks with the function for a line, although the radius is handed over in w of the start: probably a mistake, i3d_queryModelSphereAlongSegment
 * would be the one for a sphere. Nothing asks the walls this question. */
s32 MeshPrim::touchesPath(const PathQuery *query)
{
    MatrixRows matrix;
    MeshSearch search;
    union { Vec point; f32 lanes[4]; } line[2];
    AnyHit result;
    f32 zero = 0.0f;

    const MeshPrimFields *self = (const MeshPrimFields *)this;
    matrix.row[0].quad = self->place[0].quad;
    /* matching device: the first row is stored before the others are read. */
    asm("" : "+m"(matrix.row[0].quad));
    matrix.row[1].quad = self->place[1].quad;
    matrix.row[2].quad = self->place[2].quad;
    matrix.row[3].quad = self->place[3].quad;

    result.nearest = zero;
    result.include = query->include;
    result.exclude = query->exclude;
    result.point = simd_Vector_make(zero, zero, zero, 1.0f);
    result.normal = simd_Vector_make(1.0f, zero, zero, 1.0f);
    MeshSearch_constructAny(&search, (const MeshPrimFields *)this, (NearestHit *)&result);

    /* matching device: the first argument is set early and stays in its register; the start is stored before the matrix is
     * handed over. */
    register MeshSearch *with asm("a0") = &search;
    Vec start = query->start;
    line[0].point = start;
    Vec end = query->end;
    asm("" : "+r"(with));
    asm("" : "+m"(line[0]));
    Vec way = __builtin_mips5900_vsub(15, end, start, end);
    meshIsTouched = false;
    result.copies[0] = way;
    result.copies[1] = way;
    line[1].point = way;
    line[0].lanes[3] = query->radius;
    i3d_queryModelSegment(with, (MeshPathQuery *)line, (Matrix *)&matrix);
    return meshIsTouched;
}

/* Hits one of the triangles: what the results have in common. matching device: the place is read row by row from the shape. */
static inline Vec transformByShape(const MeshPrim *self, const simd::Vector &v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, fromBits(self->place.row[0].quad), fromBits(v.quad), 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, fromBits(self->place.row[1].quad), fromBits(v.quad), 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, fromBits(self->place.row[2].quad), fromBits(v.quad), 4, r);
    return __builtin_mips5900_vmaddbc(15, r, fromBits(self->place.row[3].quad), fromBits(v.quad), 8, r);
}

void MeshPrim::hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal, void **hitObject,
                         s32 *hitShape, s32 *hitAttribute)
{
    s32 w = 3;
    u128 start = query->start.quad;
    Vec d;
    d = __builtin_mips5900_vsub(15, fromBits(query->end.quad), fromBits(start), d);
    u128 way = toBits(d);
    NearestHit best(*nearest, query->include, query->exclude);
    MatrixRows matrix = *(const MatrixRows *)&place;
    MeshSearch search;
    MeshPathQuery line;

    MeshSearch_constructHit(&search, (const MeshPrimFields *)this, &best);
    line.start.quad = start;
    line.way[1].quad = way;
    line.way[2].quad = way;
    line.way[0].quad = way;
    i3d_queryModelSegment(&search, &line, (Matrix *)&matrix);

    f32 found = best.nearest;
    /* matching device: more uses, so that nearest and w get their registers. */
    asm("" : "+f"(found) : "r"(w), "r"(nearest));
    if (found < *nearest) {
        point->quad = best.point.quad;
        Vec n;
        n = __builtin_mips5900_vmulf(15, fromBits(best.normal.quad), -1.0f, n);
        normal->quad = toBits(n);
        Lane(point, w) = 1.0f;
        Lane(normal, w) = 1.0f;
        *nearest = best.nearest;
        point->quad = toBits(transformByShape(this, *point));

        MatrixRows turn = *(const MatrixRows *)&place;
        turn.row[3].quad = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
        normal->quad = toBits(transformBits(turn, *normal));

        if (hitObject)
            *hitObject = best.object;
        if (hitShape)
            *hitShape = best.shape;
        if (hitAttribute)
            *hitAttribute = best.attribute;
    }
}

void MeshPrim::hitBySphere(const PathQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal, void **hitObject,
                           s32 *hitShape, s32 *hitAttribute)
{
    s32 none = 0;
    s32 w = 3;
    simd::Vector start = query->start;
    Vec d;
    d = __builtin_mips5900_vsub(15, fromBits(query->end.quad), fromBits(start.quad), d);
    u128 way = toBits(d);
    NearestHit best(*nearest, query->include, query->exclude);
    MatrixRows matrix = *(const MatrixRows *)&place;
    MeshSearch search;
    struct { f32 x, y, z, radius; simd::Vector way[3]; } path;

    MeshSearch_constructHit(&search, (const MeshPrimFields *)this, &best);
    path.way[2].quad = way;
    path.way[1].quad = way;
    path.way[0].quad = way;
    path.x = Lane(&start, 0).at(none);
    path.y = Lane(&start, 1);
    path.z = Lane(&start, 2);
    path.radius = query->radius;
    i3d_queryModelSphereAlongSegment(&search, (MeshPathQuery *)&path, (Matrix *)&matrix);

    if (best.nearest < *nearest) {
        point->quad = best.point.quad;
        Vec n;
        n = __builtin_mips5900_vmulf(15, fromBits(best.normal.quad), -1.0f, n);
        normal->quad = toBits(n);
        Lane(point, w) = 1.0f;
        Lane(normal, w) = 1.0f;
        *nearest = best.nearest;
        point->quad = toBits(transformByShape(this, *point));

        MatrixRows turn = *(const MatrixRows *)&place;
        turn.row[3].quad = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
        normal->quad = toBits(transformBits(turn, *normal));

        if (hitObject)
            *hitObject = best.object;
        if (hitShape)
            *hitShape = best.shape;
        if (hitAttribute)
            *hitAttribute = best.attribute;
    }
}

/* A vector whose copies all go through memory. matching device: the original keeps two copies that nothing reads. */
struct StoredVector {
    u128 quad;

    StoredVector(const StoredVector &other) { quad = other.quad; }
};

s32 MeshPrim::collectTriangles(const SphereQuery *query, VectorList *corners, VectorList *normals, NumberList *attributes)
{
    MatrixRows matrix = *(const MatrixRows *)&place;
    MeshSearch search;
    union { u128 center; f32 lanes[4]; u8 size[0x20]; } sphere;
    TriangleCollector collector(corners, normals, attributes, query->include, query->exclude);
    MeshSearch_constructCollect(&search, (const MeshPrimFields *)this, &collector);
    f32 radius = query->radius;
    /* matching device: the radius is read in front of the center. */
    asm("" : "=m"(*(simd::Vector *)&query->center) : "f"(radius));
    sphere.center = query->center.quad;
    StoredVector center(*(const StoredVector *)&query->center), copy(center);
    sphere.lanes[3] = radius;
    i3d_queryModelSphere(&search, (simd::Vector *)&sphere, (Matrix *)&matrix);
    return collector.count;
}

void MeshPrim::findTriangle(const LineQuery *query, f32 *nearest, simd::Vector *a, simd::Vector *b, simd::Vector *c,
                            simd::Vector *normal, s32 *)
{
    s32 w = 3;
    u128 start = query->start.quad;
    Vec d;
    d = __builtin_mips5900_vsub(15, fromBits(query->end.quad), fromBits(start), d);
    u128 way = toBits(d);
    NearestTriangle best(*nearest, query->include, query->exclude);
    MatrixRows matrix;
    /* matching device: the first row is copied through t5. */
    register u128 x asm("t5") = place.row[0].quad;
    matrix.row[0].quad = x;
    matrix.row[1] = place.row[1];
    matrix.row[2] = place.row[2];
    matrix.row[3] = place.row[3];
    MeshSearch search;
    MeshPathQuery line;

    MeshSearch_constructTriangle(&search, (const MeshPrimFields *)this, &best);
    line.start.quad = start;
    line.way[1].quad = way;
    line.way[2].quad = way;
    line.way[0].quad = way;
    i3d_queryModelSegment(&search, &line, (Matrix *)&matrix);

    if (best.nearest < *nearest) {
        a->quad = best.corner[0].position.quad;
        b->quad = best.corner[1].position.quad;
        c->quad = best.corner[2].position.quad;
        Vec n;
        n = __builtin_mips5900_vmulf(15, fromBits(best.normal.quad), -1.0f, n);
        normal->quad = toBits(n);
        Lane(a, w) = 1.0f;
        Lane(b, w) = 1.0f;
        Lane(c, w) = 1.0f;
        Lane(normal, w) = 0.0f;
        *nearest = best.nearest;
        a->quad = toBits(transformByShape(this, *a));
        b->quad = toBits(transformByShape(this, *b));
        c->quad = toBits(transformByShape(this, *c));
        normal->quad = toBits(transformByShape(this, *normal));
    }
}

/* --- The detector --- */

/* The sizes of the four kinds; the largest of them is the distance from one shape in the list to the next. matching device: the
 * original calculates it for each step from four numbers in memory, and the writing of the numbers remained. */
struct PrimSizes {
    s32 sphere, box, mesh, cylinder;

    PrimSizes() : sphere(sizeof(SpherePrim)), box(sizeof(BoxPrim)), mesh(sizeof(MeshPrim)), cylinder(sizeof(CylinderPrim)) {}
};

/* Any of the four kinds. */
union PrimSlot {
    const void *vtable;
    u8 size[0x80];
};

extern "C" {

void CollisionDetector_destruct_base(CollisionDetector *self)
{
    CollisionDetectorImpl *impl = self->impl;
    if (impl) {
        MemoryManager_free(impl->first);
        impl->first = 0;
        impl->last = 0;
        impl->capacity = 0;
        AABBTree_destruct(&impl->tree);
        _ZdlPv(impl);
    }
}

void CollisionDetector_destruct(CollisionDetector *self)
{
    CollisionDetectorImpl *impl = self->impl;
    if (impl) {
        MemoryManager_free(impl->first);
        impl->first = 0;
        impl->last = 0;
        impl->capacity = 0;
        AABBTree_destruct(&impl->tree);
        _ZdlPv(impl);
    }
}

}

/* Is there room for one more? */
static inline bool hasRoom(CollisionDetectorImpl *impl)
{
    return (u8 *)impl->last - (u8 *)impl->first < impl->capacity * (s32)sizeof(PrimSlot);
}

static inline void advance(CollisionDetectorImpl *impl)
{
    PrimSizes sizes;
    impl->last = (CollisionPrim *)((PrimSlot *)impl->last + 1);
}

extern "C" {

void CollisionDetector_addSphere(CollisionDetector *self, u8 uses, u128 center, void *object, s32 shape, f32 radius)
{
    if (!uses)
        return;
    CollisionPrim *place = self->impl->last;
    bool room = hasRoom(self->impl);
    PrimSizes sizes;
    if (room) {
        new (place) SpherePrim(uses, center, object, shape, radius);
        advance(self->impl);
    }
}

void CollisionDetector_addBox(CollisionDetector *self, u8 uses, u128 center, const Matrix *axes, u128 size, void *object,
                              s32 shape)
{
    if (!uses)
        return;
    CollisionPrim *place = self->impl->last;
    bool room = hasRoom(self->impl);
    PrimSizes sizes;
    if (room) {
        Vec half;
        half = __builtin_mips5900_vmulf(15, (Vec)size, 0.5f, half);
        new (place) BoxPrim(uses, center, *axes, object, shape, half);
        advance(self->impl);
    }
}

void CollisionDetector_addCylinder(CollisionDetector *self, u8 uses, u128 bottom, u128 axis, f32 radius, void *object, s32 shape)
{
    if (!uses)
        return;
    CollisionPrim *place = self->impl->last;
    bool room = hasRoom(self->impl);
    PrimSizes sizes;
    if (room) {
        new (place) CylinderPrim(uses, bottom, axis, radius, object, shape);
        advance(self->impl);
    }
}

void CollisionDetector_addMesh(CollisionDetector *self, const Matrix *where, const CollisionBody *body, void *object, s32 shape)
{
    CollisionPrim *place = self->impl->last;
    bool room = hasRoom(self->impl);
    PrimSizes sizes;
    if (room) {
        new (place) MeshPrim(*where, *body, object, shape);
        advance(self->impl);
    }
}

/* In every frame, before the shapes are entered again. */
void CollisionDetector_clear(CollisionDetector *self)
{
    for (PrimSlot *prim = (PrimSlot *)self->impl->first; prim != (PrimSlot *)self->impl->last; prim++) {
        ((CollisionPrim *)prim)->~CollisionPrim();
        PrimSizes sizes;
    }
    CollisionDetectorImpl *impl = self->impl;
    impl->last = impl->first;
    AABBTree_clear(&impl->tree);
}

bool CollisionDetectorImpl_findAtPoint(CollisionDetectorImpl *self, u128 point, u8 include, u8 exclude, void *ignore,
                                       FoundShapes *found);
bool CollisionDetectorImpl_findAtSphere(CollisionDetectorImpl *self, u128 center, f32 radius, u8 include, u8 exclude, void *ignore,
                                        FoundShapes *found);
bool CollisionDetectorImpl_findOnLine(CollisionDetectorImpl *self, u128 start, u128 end, u8 include, u8 exclude, void *ignore,
                                      FoundShapes *found);
bool CollisionDetectorImpl_findOnPath(CollisionDetectorImpl *self, u128 start, u128 end, f32 radius, u8 include, u8 exclude,
                                      void *ignore, FoundShapes *found);
s8 CollisionDetectorImpl_castLine(CollisionDetectorImpl *self, u128 start, u128 end, simd::Vector *point, simd::Vector *normal,
                                  void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore, u8 twoSided);
s8 CollisionDetectorImpl_castSphere(CollisionDetectorImpl *self, u128 start, u128 end, f32 radius, simd::Vector *point,
                                    simd::Vector *normal, void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore,
                                    u8 twoSided);
void CollisionDetectorImpl_findTriangles(CollisionDetectorImpl *self, u128 center, f32 radius, FoundTriangles *found, u8 exclude,
                                         u8 twoSided);
void CollisionDetectorImpl_findTriangleOnLine(CollisionDetectorImpl *self, u128 start, u128 end, FoundTriangles *found, u8 exclude,
                                              void *ignore, u8 twoSided);
void CollisionDetectorImpl_draw(CollisionDetectorImpl *self);
void CollisionDetectorImpl_build(CollisionDetectorImpl *self);

/* The functions for the users hand everything on to the same functions of CollisionDetectorImpl. */

s32 CollisionDetector_findAtPoint(CollisionDetector *self, u128 point, u8 include, u8 exclude, void *ignore, FoundShapes *found)
{
    return CollisionDetectorImpl_findAtPoint(self->impl, point, include, exclude, ignore, found);
}

s32 CollisionDetector_findAtSphere(CollisionDetector *self, u128 center, u8 include, u8 exclude, void *ignore, FoundShapes *found,
                                   f32 radius)
{
    return CollisionDetectorImpl_findAtSphere(self->impl, center, radius, include, exclude, ignore, found);
}

s32 CollisionDetector_findOnLine(CollisionDetector *self, u128 start, u128 end, u8 include, u8 exclude, void *ignore,
                                 FoundShapes *found)
{
    return CollisionDetectorImpl_findOnLine(self->impl, start, end, include, exclude, ignore, found);
}

s32 CollisionDetector_findOnPath(CollisionDetector *self, u128 start, u128 end, u8 include, u8 exclude, void *ignore,
                                 FoundShapes *found, f32 radius)
{
    return CollisionDetectorImpl_findOnPath(self->impl, start, end, radius, include, exclude, ignore, found);
}

s8 CollisionDetector_castLine(CollisionDetector *self, u128 start, u128 end, simd::Vector *point, simd::Vector *normal,
                              void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore, u8 twoSided)
{
    return CollisionDetectorImpl_castLine(self->impl, start, end, point, normal, object, shape, attribute, exclude, ignore,
                                          twoSided);
}

s8 CollisionDetector_castSphere(CollisionDetector *self, u128 start, u128 end, f32 radius, simd::Vector *point,
                                simd::Vector *normal, void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore,
                                u8 twoSided)
{
    return CollisionDetectorImpl_castSphere(self->impl, start, end, radius, point, normal, object, shape, attribute, exclude,
                                            ignore, twoSided);
}

void CollisionDetector_findTriangles(CollisionDetector *self, u128 center, f32 radius, FoundTriangles *found, u8 exclude,
                                     void *, u8 twoSided)
{
    CollisionDetectorImpl_findTriangles(self->impl, center, radius, found, exclude, twoSided);
}

void CollisionDetector_findTriangleOnLine(CollisionDetector *self, u128 start, u128 end, FoundTriangles *found, u8 exclude,
                                          void *ignore, u8 twoSided)
{
    CollisionDetectorImpl_findTriangleOnLine(self->impl, start, end, found, exclude, ignore, twoSided);
}

void CollisionDetector_draw(CollisionDetector *self, u8 tree)
{
    if (screen_isPictureDropped() != 0)
        return;
    CollisionDetectorImpl_draw(self->impl);
    if (!tree)
        return;
    AABBTree_draw(&self->impl->tree);
}

/* When all shapes are entered. */
void CollisionDetector_build(CollisionDetector *self)
{
    CollisionDetectorImpl_build(self->impl);
}

/* What a search collects before it writes the result. */
struct FoundOnStack {
    CollisionPrim *candidates[128];     /* their boxes touch the place */
    void *objects[128];                 /* those that touch it themselves */
    s32 shapes[128];
};

/* matching device: a lane that is only named; the original keeps its two words in memory. */
struct LaneInMemory {
    u128 *vector;
    s32 index;
};

bool CollisionDetectorImpl_findAtPoint(CollisionDetectorImpl *self, u128 point, u8 include, u8 exclude, void *ignore,
                                       FoundShapes *found)
{
    FoundOnStack hits;
    if (!include || exclude == 0xFF)
        return false;

    LaneInMemory w;
    w.vector = &point;
    w.index = 3;
    /* matching device: the lane is written before the point changes. */
    asm("" : "+m"(w));
    point = simd_Vector_with(point, 3, 1.0f);
    s32 candidates = AABBTree_findAtPoint(&self->tree, point, (void **)hits.candidates, 128);
    PointQuery query;
    query.point.quad = point;
    query.ignore = ignore;
    query.include = include;
    query.exclude = exclude;
    s32 count = 0;
    for (s32 i = 0; i < candidates; ++i) {
        CollisionPrim *prim = hits.candidates[i];
        if (prim->isFor(query.include, query.exclude) && prim->isNotOf(query.ignore) && (u8)prim->touchesPoint(&query)) {
            hits.objects[count] = prim->object;
            hits.shapes[count] = prim->shape;
            ++count;
        }
    }
    if (found)
        FoundShapes_set(found, hits.objects, hits.shapes, count);
    return count != 0;
}

bool CollisionDetectorImpl_findAtSphere(CollisionDetectorImpl *self, u128 center, f32 radius, u8 include, u8 exclude, void *ignore,
                                        FoundShapes *found)
{
    FoundOnStack hits;
    if (!include || exclude == 0xFF)
        return false;

    s32 candidates = AABBTree_findAtSphere(&self->tree, center, (void **)hits.candidates, 128, radius);
    LaneInMemory w = { &center, 3 };
    center = simd_Vector_with(center, 3, 1.0f);
    SphereQuery query;
    query.center.quad = center;
    query.radius = radius;
    query.ignore = ignore;
    query.include = include;
    query.exclude = exclude;
    s32 count = 0;
    for (s32 i = 0; i < candidates; ++i) {
        CollisionPrim *prim = hits.candidates[i];
        if (prim->isFor(query.include, query.exclude) && prim->isNotOf(query.ignore) && (u8)prim->touchesSphere(&query)) {
            hits.objects[count] = prim->object;
            hits.shapes[count] = prim->shape;
            ++count;
        }
    }
    if (found)
        FoundShapes_set(found, hits.objects, hits.shapes, count);
    return count != 0;
}

bool CollisionDetectorImpl_findOnLine(CollisionDetectorImpl *self, u128 start, u128 end, u8 include, u8 exclude, void *ignore,
                                      FoundShapes *found)
{
    FoundOnStack hits;
    if (!include || exclude == 0xFF)
        return false;

    s32 candidates = AABBTree_findOnLine(&self->tree, start, end, (void **)hits.candidates, 128);
    LaneInMemory startW = { &start, 3 };
    start = simd_Vector_with(start, 3, 1.0f);
    LaneInMemory endW = { &end, 3 };
    end = simd_Vector_with(end, 3, 1.0f);
    LineQuery query;
    query.start.quad = start;
    query.end.quad = end;
    query.ignore = ignore;
    query.include = include;
    query.exclude = exclude;
    s32 count = 0;
    for (s32 i = 0; i < candidates; ++i) {
        CollisionPrim *prim = hits.candidates[i];
        if (prim->isFor(query.include, query.exclude) && prim->isNotOf(query.ignore) && (u8)prim->touchesLine(&query)) {
            hits.objects[count] = prim->object;
            hits.shapes[count] = prim->shape;
            ++count;
        }
    }
    if (found)
        FoundShapes_set(found, hits.objects, hits.shapes, count);
    return count != 0;
}

bool CollisionDetectorImpl_findOnPath(CollisionDetectorImpl *self, u128 start, u128 end, f32 radius, u8 include, u8 exclude,
                                      void *ignore, FoundShapes *found)
{
    FoundOnStack hits;
    if (!include || exclude == 0xFF)
        return false;

    s32 candidates = AABBTree_findOnPath(&self->tree, start, end, (void **)hits.candidates, 128, radius);
    LaneInMemory startW = { &start, 3 };
    start = simd_Vector_with(start, 3, 1.0f);
    LaneInMemory endW = { &end, 3 };
    end = simd_Vector_with(end, 3, 1.0f);
    PathQuery query;
    query.start.quad = start;
    query.end.quad = end;
    query.radius = radius;
    query.ignore = ignore;
    query.include = include;
    query.exclude = exclude;
    s32 count = 0;
    for (s32 i = 0; i < candidates; ++i) {
        CollisionPrim *prim = hits.candidates[i];
        if (prim->isFor(include, exclude) && prim->isNotOf(query.ignore) && (u8)prim->touchesPath(&query)) {
            hits.objects[count] = prim->object;
            hits.shapes[count] = prim->shape;
            ++count;
        }
    }
    if (found)
        FoundShapes_set(found, hits.objects, hits.shapes, count);
    return count != 0;
}

struct Candidates {
    CollisionPrim *prims[128];
};

}

/* v with a length of 1. */
static inline Vec unitVector(Vec v)
{
    Vec squares = __builtin_mips5900_vmul(15, v, v, v);
    squares = __builtin_mips5900_vaddbc(11, squares, squares, 2, squares);
    squares = __builtin_mips5900_vaddbc(15, squares, squares, 4, squares);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, squares, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

extern "C" {

s8 CollisionDetectorImpl_castLine(CollisionDetectorImpl *self, u128 start, u128 end, simd::Vector *point, simd::Vector *normal,
                                   void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore, u8 twoSided)
{
    Candidates found;
    s32 count = AABBTree_findOnLine(&self->tree, start, end, (void **)found.prims, 128);
    f32 nearest = 2.0f;         /* beyond the end */
    LaneInMemory startW = { &start, 3 };
    start = simd_Vector_with(start, 3, 1.0f);
    LaneInMemory endW = { &end, 3 };
    end = simd_Vector_with(end, 3, 1.0f);
    LineQuery query;
    query.end.quad = end;
    query.start.quad = start;
    query.ignore = ignore;
    query.include = 0;
    *(volatile u8 *)&query.exclude = exclude;   /* matching device: written after the end. */
    wallsAreTwoSided = twoSided;

    for (s32 i = 0; i < count; ++i) {
        CollisionPrim *prim = found.prims[i];
        if (prim->isNotOf(query.ignore))
            prim->hitByLine(&query, &nearest, point, normal, object, shape, attribute);
    }
    if (nearest <= 1.0f) {
        LaneInMemory pointW = { &point->quad, 3 };
        point->quad = simd_Vector_with(point->quad, 3, nearest);
        Vec direction = unitVector(*(Vec *)normal);
        normal->quad = (u128)direction;
        LaneInMemory normalW = { &normal->quad, 3 };
        normal->quad = simd_Vector_with(normal->quad, 3, 0.0f);
        return 1;
    }
    return 0;
}

s8 CollisionDetectorImpl_castSphere(CollisionDetectorImpl *self, u128 start, u128 end, f32 radius, simd::Vector *point,
                                     simd::Vector *normal, void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore,
                                     u8 twoSided)
{
    Candidates found;
    s32 count = AABBTree_findOnPath(&self->tree, start, end, (void **)found.prims, 128, radius);
    f32 nearest = 2.0f;         /* beyond the end */
    LaneInMemory startW = { &start, 3 };
    start = simd_Vector_with(start, 3, 1.0f);
    LaneInMemory endW = { &end, 3 };
    end = simd_Vector_with(end, 3, 1.0f);
    PathQuery query;
    query.start.quad = start;
    query.end.quad = end;
    query.radius = radius;
    query.ignore = ignore;
    query.include = 0;
    query.exclude = exclude;
    wallsAreTwoSided = twoSided;

    for (s32 i = 0; i < count; ++i) {
        CollisionPrim *prim = found.prims[i];
        if (prim->isNotOf(query.ignore))
            prim->hitBySphere(&query, &nearest, point, normal, object, shape, attribute);
    }
    if (nearest <= 1.0f) {
        LaneInMemory pointW = { &point->quad, 3 };
        point->quad = simd_Vector_with(point->quad, 3, nearest);
        Vec direction = unitVector((Vec)normal->quad);
        normal->quad = (u128)direction;
        LaneInMemory normalW = { &normal->quad, 3 };
        normal->quad = simd_Vector_with(normal->quad, 3, 0.0f);
        return 1;
    }
    return 0;
}

void std_destroyPointers_Vector(simd::Vector *first, simd::Vector *last, s32);   /* the destructors of a list of vectors: nothing */
void std_deallocate_Vector(simd::Vector *first, s32 count);                 /* frees it */

static inline void release(VectorList &list)
{
    std_destroyPointers_Vector(list.first, list.last, 0);
    std_deallocate_Vector(list.first, list.limit - list.first);
}

/* One triangle at most. Its attribute is always 0: MeshPrim::findTriangle does not write it. */
void CollisionDetectorImpl_findTriangleOnLine(CollisionDetectorImpl *self, u128 start, u128 end, FoundTriangles *result, u8 exclude,
                                              void *ignore, u8 twoSided)
{
    Candidates found;
    s32 count = AABBTree_findOnLine(&self->tree, start, end, (void **)found.prims, 128);
    f32 nearest = 2.0f;         /* beyond the end */
    simd::Vector a, b, c, normal;
    s32 attribute;
    LaneInMemory startW = { &start, 3 };
    start = simd_Vector_with(start, 3, 1.0f);
    LaneInMemory endW = { &end, 3 };
    end = simd_Vector_with(end, 3, 1.0f);
    LineQuery query;
    query.end.quad = end;
    query.start.quad = start;
    query.ignore = ignore;
    query.include = 0;
    query.exclude = exclude;
    wallsAreTwoSided = twoSided;
    attribute = 0;
    for (s32 i = 0; i < count; ++i) {
        CollisionPrim *prim = found.prims[i];
        if (prim->isNotOf(query.ignore))
            prim->findTriangle(&query, &nearest, &a, &b, &c, &normal, &attribute);
    }
    if (nearest <= 1.0f) {
        /* matching device: the two lists lie 32 bytes apart. */
        struct { VectorList corners; u8 unused[20]; VectorList normals; } lists;
        VectorList &corners = lists.corners;
        VectorList &normals = lists.normals;
        corners.first = 0;
        corners.last = 0;
        corners.limit = 0;
        normals.first = 0;
        normals.last = 0;
        normals.limit = 0;
        std_vector_Vector_pushBack(&corners, a);
        std_vector_Vector_pushBack(&corners, b);
        std_vector_Vector_pushBack(&corners, c);
        std_vector_Vector_pushBack(&normals, normal);
        FoundTriangles_set(result, (const CornerPoint(*)[3])corners.first, normals.first, &attribute, 1);
        release(normals);
        release(corners);
    }
}

void CollisionDetectorImpl_build(CollisionDetectorImpl *self)
{
    for (PrimSlot *prim = (PrimSlot *)self->first; prim != (PrimSlot *)self->last; prim++) {
        ((CollisionPrim *)prim)->addTo(&self->tree);
        PrimSizes sizes;
    }
    AABBTree_build(&self->tree);
}

/* All shapes in red. */
void CollisionDetectorImpl_draw(CollisionDetectorImpl *self)
{
    u128 red = makeVec(1.0f, 0.0f, 0.0f, 1.0f);
    for (PrimSlot *prim = (PrimSlot *)self->first; prim != (PrimSlot *)self->last; prim++) {
        ((CollisionPrim *)prim)->draw(red);
        PrimSizes sizes;
    }
}

}

/* --- The noted geometries --- */

/* Emptying the list as the library of the compiler does it: erase moves what is behind the erased part to the front (here
 * nothing; the compiler removes the loop) and calls the destructors of the rest.
 * matching device: the many small steps are those of the library; with fewer of them the iterators lie elsewhere. */
extern "C" void copyMeshPrim(MeshPrim *to, const MeshPrim *from);   /* never called */

struct NotTrivial {};
struct IsPointer {};
struct RandomAccess {};
struct MeshPrimIterator {
    MeshPrim *current;
    MeshPrimIterator() : current(0) {}
    explicit MeshPrimIterator(MeshPrim *const &p) : current(p) {}
    MeshPrim &operator*() const { return *current; }
    MeshPrim *operator->() const { return current; }
    MeshPrimIterator &operator++() { ++current; return *this; }
    MeshPrimIterator operator++(int) { return MeshPrimIterator(current++); }
    MeshPrim *const &base() const { return current; }
};
inline bool operator!=(const MeshPrimIterator &a, const MeshPrimIterator &b) { return a.base() != b.base(); }
inline int operator-(const MeshPrimIterator &a, const MeshPrimIterator &b) { return a.base() - b.base(); }

template <class I> inline void destroyEach(I first, I last, NotTrivial)
{
    for (; first != last; ++first) (&*first)->~MeshPrim();
}
template <class I> inline void destroy(I first, I last)
{
    destroyEach(first, last, NotTrivial());
}
template <class I, class O> inline O moveEach(I first, I last, O result, RandomAccess)
{
    for (int n = last - first; n > 0; --n) {
        copyMeshPrim(&*result, &*first);
        ++first;
        ++result;
    }
    return result;
}
template <class I, class O> inline O moveNotTrivial(I first, I last, O result, NotTrivial)
{
    return moveEach(first, last, result, RandomAccess());
}
template <class I, class O> inline O moveObjects(I first, I last, O result, MeshPrim *)
{
    return moveNotTrivial(first, last, result, NotTrivial());
}
template <class I> inline MeshPrimIterator moveFromPointers(I first, I last, MeshPrimIterator result, IsPointer)
{
    return MeshPrimIterator(moveObjects(first, last, result.base(), (MeshPrim *)0));
}
inline MeshPrimIterator moveIterators(MeshPrimIterator first, MeshPrimIterator last, MeshPrimIterator result, IsPointer)
{
    return moveFromPointers(first.base(), last.base(), result, IsPointer());
}
inline MeshPrimIterator move(MeshPrimIterator first, MeshPrimIterator last, MeshPrimIterator result)
{
    return moveIterators(first, last, result, IsPointer());
}

static inline MeshPrimIterator erase(SearchList<MeshPrim> &list, MeshPrimIterator first, MeshPrimIterator last)
{
    MeshPrimIterator rest(move(last, MeshPrimIterator(list.last), first));
    destroy(rest, MeshPrimIterator(list.last));
    list.last = list.last - (last - first);
    return first;
}

static inline MeshPrimIterator begin(SearchList<MeshPrim> &list) { return MeshPrimIterator(list.first); }
static inline MeshPrimIterator end(SearchList<MeshPrim> &list) { return MeshPrimIterator(list.last); }

static inline void clear(SearchList<MeshPrim> *list)
{
    erase(*list, begin(*list), end(*list));
}

extern "C" {

/* With the packets of the picture the noted geometries can be drawn. A debug display calls it once in each frame. */
void meshPrims_draw(void *packets)
{
    for (MeshPrimIterator it = begin(drawnMeshes); it != end(drawnMeshes); it++)
        MeshPrim_drawTriangles((const DrawnPrim *)&*it, packets);
    clear(&drawnMeshes);
}

/* What terrainWires_draw takes. */
struct DrawnBody {
    s32 mesh;                   /* CollisionMesh */
    s32 matrices;               /* Matrix */
    s32 matrixOf;               /* two numbers of 16 bits */
    s32 node;
    void *unknown_10;
    s32 unknown_14;
};

/* A matrix whose copies are made in the general registers. */
struct FloatMatrix {
    f32 row[4][4];
} __attribute__((aligned(16)));

/* The fields of a MeshPrim that are needed here. matching device: the four words are plain numbers. */
struct DrawnPrim {
    u8 unknown_00[0x20];
    FloatMatrix place;
    s32 mesh;
    u8 matrixOf[4];
    s32 wallNode, count;
    s32 matrices;
};

void MeshPrim_drawTriangles(const DrawnPrim *self, void *packets)
{
    DrawnBody body = { self->mesh, self->matrices, (s32)self->matrixOf, self->wallNode, 0, 0 };
    s32 unused[4];              /* matching device: room that the original keeps */
    FloatMatrix place = self->place;

    terrainWires_draw(&body, packets, (Matrix *)&place, self->wallNode);
}

/* --- Made by the compiler for the two variables of the file that need code: drawnMeshes and mirrorMatrix --- */

void MeshPrimList_free(MeshPrim *first, s32 count);     /* frees the memory of the list */

}

/* The empty allocator of the list only takes up room. */
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};

static inline void construct(SearchList<MeshPrim> &list, const Allocator & = Allocator())
{
    list.first = 0;
    list.last = 0;
    list.limit = 0;
}

static inline void destroy(SearchList<MeshPrim> &list)
{
    for (MeshPrim *prim = list.first, *end = list.last; prim != end; ++prim)
        prim->~MeshPrim();
    MeshPrimList_free(list.first, list.limit - list.first);
}

/* matching device: more uses of one number give it its register. */
static inline u128 packPairOf(f32 low, f32 high, f32 favored)
{
    u128 pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low), "r"(favored), "r"(favored));
    return pair;
}

static inline u128 joinPairs(u128 xy, u128 zw) { return (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)xy); }

extern "C" {

/* begin 1: before the program starts; 0: at its end. Only with the priority 0xFFFF. */
void collisionDetector_initializeVariables(s32 begin, s32 priority)
{
    if (((priority ^ 0xFFFF) | (begin ^ 1)) == 0) {
        /* matching device: the order of the constants and pairs is that of the original. */
        f32 minus = -1.0f;
        f32 one = 1.0f;
        construct(drawnMeshes);
        f32 zero = 0.0f;
        u128 minusZero = packPairOf(minus, zero, minus);
        u128 zeroMinus = packPairOf(zero, minus, minus);
        u128 zeroOne = packPair(zero, one);
        u128 zeros = packPair(zero, zero);
        u128 y = joinPairs(zeroMinus, zeros);
        u128 z = joinPairs(zeros, minusZero);
        u128 x = joinPairs(minusZero, zeros);
        u128 w = joinPairs(zeros, zeroOne);
        boss_Matrix_construct(&mirrorMatrix, x, y, z, w);
    }
    if (((priority ^ 0xFFFF) | begin) == 0)
        destroy(drawnMeshes);
}

void collisionDetector_initialize()
{
    collisionDetector_initializeVariables(1, 0xFFFF);
}

void collisionDetector_finish()
{
    collisionDetector_initializeVariables(0, 0xFFFF);
}

}

/* ====== Inline functions of the file ====== */

/* An empty loop over the three corners. */
FoundTriangle::FoundTriangle()
{
}

static inline bool isSameName(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

extern "C" {

/* Takes the entry with this name out of the list. 0: there is none. */
u8 CollisionMeshList_remove(CollisionMeshList *self, const simd::Octaword *name)
{
    NamedCollisionMesh *before = 0;
    NamedCollisionMesh *entry;
    for (entry = self->first; entry != 0; before = entry, entry = entry->next) {
        if (isSameName(entry->name, *name)) {
            if (before != 0) {
                before->next = entry->next;
                MemoryPool_free(&self->pool, entry);
            } else {
                self->first = entry->next;
                MemoryPool_free(&self->pool, entry);
            }
            return 1;
        }
    }
    return 0;
}

/* Every geometry that names this model gets its place in the list of the model: it moves with the bone parent. Returns how
 * many there are. */
s32 CollisionMeshList_attachTo(CollisionMeshList *self, const simd::Octaword *modelName, void *model)
{
    s32 count = 0;
    for (NamedCollisionMesh *entry = self->first; entry != 0; entry = entry->next) {
        s32 same = 0;
        if (sameName(entry->model.lo, modelName->lo))
            same = sameName(entry->model.hi, modelName->hi) != 0;
        if ((u8)same) {
            count++;
            ModelCollision_addPart(Model_getCollision(model), entry->mesh, &entry->parent);
        }
    }
    return count;
}

/* 0: there is none. The second walk through the list, to its end, has no effect. */
CollisionMesh *CollisionMeshList_find(CollisionMeshList *self, const simd::Octaword *name)
{
    NamedCollisionMesh *first = self->first;
    for (NamedCollisionMesh *entry = first; entry; entry = entry->next) {
        if (isSameName(entry->name, *name))
            return entry->mesh;
    }
    NamedCollisionMesh *last = first;
    while (last)
        last = last->next;
    return 0;
}

}

/* The original hands its own fields to the constructor of the base, not those of the other one: number and uses of the copy
 * are what lay in its memory before. Only the list of noted geometries makes copies, and drawing does not look at them. */
MeshPrim::MeshPrim(const MeshPrim &other)
    : CollisionPrim(0, shape, include, attribute), place(other.place), body(other.body)
{
    include = 0xFF;
    exclude = 0;
}

static inline simd::Vector asVector(u128 bits)
{
    simd::Vector v;
    v.quad = bits;
    return v;
}

/* The only search that makes one calls it, the constructor is not put in place. */
NearestTriangle::NearestTriangle(f32 limit, s32 wanted, s32 unwanted)
    : nearest(limit), include(wanted), exclude(unwanted), point(asVector(makeVec(0.0f, 0.0f, 0.0f, 1.0f))),
      normal(asVector(makeVec(1.0f, 0.0f, 0.0f, 1.0f)))
{
}

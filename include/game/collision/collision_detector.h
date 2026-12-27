#ifndef GAME_COLLISION_COLLISION_DETECTOR_H
#define GAME_COLLISION_COLLISION_DETECTOR_H

/*
 * The collision detector: a list of shapes, and searches for those that a point, a sphere, a line or a moving sphere touches.
 * The game has three of them, each with functions of its own around it:
 *
 *   object_shapes.h     the shapes of the objects (entities): what a hit reaches, what the net catches
 *   stage_walls.h       the walls and floors of the stage
 *   volume_kinds.h      the places with water, lava, spikes
 *
 * A detector is filled anew in every frame: CollisionDetector_clear, one add function for each shape, CollisionDetector_build
 * (which makes the tree of boxes). Until the next clear it can be asked.
 *
 * CollisionDetector, CollisionDetectorImpl and CollisionPrim are original names. The names of the four kinds of shapes are ours.
 */

#include "game/collision/aabb_tree.h"
#include "game/collision/geometry.h"

/* Who is stopped by a wall. Each triangle of the walls has these numbers as bits: a set bit lets this user pass. A search in
 * the walls says as whom it asks (stage_walls.h). The order is that of a debug menu ("object", "eyesight", ...). */
enum WallUser {
    WALL_FOR_OBJECT = 0,
    WALL_FOR_EYESIGHT = 1,
    WALL_FOR_WEAPON = 2,
    WALL_FOR_BULLET = 3,
    WALL_FOR_CAMERA = 4,
    WALL_FOR_ENEMY = 5,
    WALL_FOR_VEHICLE = 6
};

/* What the shape of an object is there for, as bits. The names are those of the attributes in the files with the shapes
 * (shapes.h). A search in the shapes of the objects asks for one or more of them. */
enum ShapeUse {
    SHAPE_TOUCH = 0x01,
    SHAPE_DRAG = 0x02,
    SHAPE_DAMAGE = 0x04,        /* hits reach it: by far the most searches ask for this one */
    SHAPE_GETYOU = 0x08,        /* the net catches it */
    SHAPE_SOLID = 0x10,
    SHAPE_ALL = 0xFF
};

/* --- Geometry with triangles: files of the type "i3c", as far as the collision looks at them. --- */

struct CollisionVertex {
    f32 x, y, z;
    u32 flags;                  /* bits 0 to 7: who passes through (WallUser); bits 8 to 23: the row of wallattr.exdb */

    u8 passes() const { return *(const u8 *)&flags; }
    s32 attribute() const { return (flags >> 8) & 0xFFFF; }
    f32 flagBits() const { return *(const f32 *)&flags; }
    const u128 &quad() const { return *(const u128 *)this; }
};

struct CollisionTriangle {
    u16 corner[3];              /* the first corner holds the flags of the triangle */
};

/* A box around some of the triangles. The first part of a node leads to the corners of all. 0x30 bytes. */
struct CollisionPart {
    simd::Vector center, half;
    s32 node;                   /* 0x20: the node to which it belongs */
    void *unknown_24;
    void *unknown_28;
    CollisionVertex *vertices;  /* 0x2C */
};

struct CollisionNode {
    void *unknown_00;
    u16 partCount;
    u16 drawn;                  /* 0x06: 0: terrainWires_draw leaves it out */
    CollisionPart *parts;       /* 0x08 */

    s32 size() const { return partCount; }
};

struct CollisionMesh {
    u8 pad00[0x10];
    u8 relative;                /* 0x10: not 0: its pointers are still distances from its beginning */
    u8 pad11;
    u8 twoSided;                /* 0x12: a line also hits triangles from behind (I3dCollisionData_setTwoSided sets it) */
    u8 pad13;
    u16 nodeCount;              /* 0x14 */
    u16 nameCount;              /* 0x16 */
    CollisionNode *nodes;       /* 0x18 */
    const char **names;         /* 0x1C: of the nodes; "coll_wall" is the one that counts for collisions */

    s32 size() const { return nodeCount; }
};

struct Skeleton;

/* Matrices on the heap. */
struct MatrixArray {
    Matrix *first;

    MatrixArray() {}
    void operator=(Matrix *matrices) { first = matrices; }
    Matrix &operator[](s32 i) const { return first[i]; }
};

/* A geometry at a place in the world: what an object keeps to enter its walls in every frame. 0x14 bytes. */
struct CollisionBody {
    CollisionMesh *mesh;
    s16 matrixOf[2];            /* 0x04: for each node its matrix; -1: none. There is room for two nodes only. */
    s32 wallNode;               /* 0x08: the number of the node "coll_wall"; -1: it has none */
    s32 count;                  /* 0x0C: nodes */
    MatrixArray matrices;       /* 0x10: its own */

    CollisionBody(CollisionMesh *mesh, Skeleton *skeleton); /* nodes that move with the bones of the same names; unused */
    CollisionBody(CollisionMesh *mesh, const Matrix &place);
    CollisionBody(const CollisionBody &other);
    ~CollisionBody();
};

/* One entry of the list of geometries by name. */
struct NamedCollisionMesh {
    simd::Octaword name;
    simd::Octaword model;       /* 0x20: the model to which it belongs, or empty (setting "geom") */
    simd::Octaword parent;      /* 0x40: the bone of the model that carries it (setting "parent") */
    CollisionMesh *mesh;        /* 0x60 */
    NamedCollisionMesh *next;   /* 0x64 */
};

/* A store of memory blocks of one size (MemoryPool_construct makes one, MemoryPool_allocate takes a block, MemoryPool_free returns it). */
struct BlockPool {
    u8 unknown_00[0x10];
};

struct CollisionMeshList {
    BlockPool pool;             /* the entries */
    NamedCollisionMesh *first;  /* 0x10 */
};

/* All loaded geometries. The loader puts every "i3c" file of the archives of a stage in here (Package_addResources). */
struct CollisionMeshes {
    CollisionMeshList *list;

    CollisionMeshes();
};

/* --- What a search asks. --- */

/* Every search names the object that asks (its own shapes do not count) and the uses that a shape must have (any bit of
 * include) and must not have (no bit of exclude). In the walls exclude is the bit of a WallUser. w is 1 in all positions. */
struct PointQuery {
    simd::Vector point;
    void *ignore;               /* 0x10 */
    u8 include, exclude;
};

struct SphereQuery {
    simd::Vector center;
    f32 radius;                 /* 0x10 */
    void *ignore;
    u8 include, exclude;
};

struct LineQuery {
    simd::Vector start, end;
    void *ignore;               /* 0x20 */
    u8 include, exclude;
};

/* A sphere that moves from start to end. */
struct PathQuery {
    simd::Vector start, end;
    f32 radius;                 /* 0x20 */
    void *ignore;
    u8 include, exclude;
};

/* --- What it finds. --- */

struct FoundShape {
    void *object;               /* what was handed over with the shape: for most an Entity */
    s32 shape;                  /* the number that the object gave it */
};

/* A list on the heap. It begins empty (0, 0); EntityHitList_destruct is its destructor. */
struct FoundShapes {
    FoundShape *entries;
    s32 count;
};

struct CornerPoint {
    simd::Vector position;

    CornerPoint() {}
};

struct FoundTriangle {
    CornerPoint corner[3];
    simd::Vector normal;        /* 0x30 */
    s32 attribute;              /* 0x40: row of wallattr.exdb */

    FoundTriangle();            /* does not set anything */
};                              /* 0x50 */

struct FoundTriangles {
    FoundTriangle *entries;
    s32 count;
};

/* std::vector as the lists of a search for triangles use it. */
template <class T> struct SearchList {
    T *first, *last, *limit;

    u32 size() const { return last - first; }
};

typedef SearchList<simd::Vector> VectorList;
typedef SearchList<s32> NumberList;

/* --- The shapes. --- */

/*
 * A shape in the list of a detector. All kinds take 0x80 bytes in the list, the size of the largest.
 *
 * The functions touches... only say yes or no. The functions hitBy... look for the first thing on a way: *nearest is the part
 * of the way (0 to 1) up to the best hit so far; a nearer one replaces it and writes the other results. Kinds that cannot
 * answer a question do nothing: only walls (MeshPrim) can be asked for triangles and be hit by a sphere on its way.
 */
struct CollisionPrim {
    CollisionPrim(void *owner, s32 number, u8 uses, s32 row)
        : object(owner), shape(number), attribute(row), include(uses), exclude(uses) {}

    virtual s32 touchesPoint(const PointQuery *query) = 0;                 /* 0x00 */
    virtual s32 touchesSphere(const SphereQuery *query) = 0;               /* 0x04 */
    virtual s32 touchesLine(const LineQuery *query) = 0;                   /* 0x08 */
    virtual s32 touchesPath(const PathQuery *query) = 0;                   /* 0x0C */
    virtual void hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                           void **object, s32 *shape, s32 *attribute) = 0;  /* 0x10 */
    virtual void hitBySphere(const PathQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                             void **object, s32 *shape, s32 *attribute) = 0;    /* 0x14 */
    /* adds the triangles that touch the sphere: three corners, a normal and an attribute for each; returns 0 */
    virtual s32 collectTriangles(const SphereQuery *query, VectorList *corners, VectorList *normals,
                                 NumberList *attributes) = 0;               /* 0x18 */
    virtual void findTriangle(const LineQuery *query, f32 *nearest, simd::Vector *a, simd::Vector *b, simd::Vector *c,
                              simd::Vector *normal, s32 *attribute) = 0;    /* 0x1C: the first one on the line */
    virtual void addTo(AABBTree *tree) = 0;                                 /* 0x20: enters the box around the shape */
    virtual ~CollisionPrim() {}                                             /* 0x24, 0x28 */
    virtual void draw(u128 color) = 0;                                      /* 0x2C: for debugging */

    void *object;               /* 0x04 */
    s32 shape;                  /* 0x08: the number that the object gave it; searches hand it back */
    s32 attribute;              /* 0x0C: always 0; walls have one for each triangle */
    u8 include, exclude;        /* 0x10: ShapeUse; for walls 0xFF and 0: each triangle decides by itself */

    /* Has the shape one of the uses asked for, and none of those not wanted? */
    bool isFor(u8 wanted, u8 unwanted) const { return (wanted & include) && !(unwanted & exclude); }
    /* The shapes of the object that asks do not count. */
    bool isNotOf(void *ignore) const { return !ignore || ignore != object; }
};

struct SpherePrim : CollisionPrim {
    simd::Vector center;        /* 0x20: w is the radius */

    SpherePrim(u8 uses, u128 middle, void *object, s32 shape, f32 radius) : CollisionPrim(object, shape, uses, 0)
    {
        center = simd_withW(middle, radius);
    }

    virtual s32 touchesPoint(const PointQuery *query);
    virtual s32 touchesSphere(const SphereQuery *query);
    virtual s32 touchesLine(const LineQuery *query);
    virtual s32 touchesPath(const PathQuery *query);
    virtual void hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                           void **object, s32 *shape, s32 *attribute);
    virtual void hitBySphere(const PathQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                             void **object, s32 *shape, s32 *attribute);
    virtual s32 collectTriangles(const SphereQuery *query, VectorList *corners, VectorList *normals, NumberList *attributes);
    virtual void findTriangle(const LineQuery *query, f32 *nearest, simd::Vector *a, simd::Vector *b, simd::Vector *c,
                              simd::Vector *normal, s32 *attribute);
    virtual void addTo(AABBTree *tree);
    virtual ~SpherePrim() {}
    virtual void draw(u128 color);
};

/* A box in any direction. */
struct BoxPrim : CollisionPrim {
    Matrix place;               /* 0x20: its axes and its center */
    simd::Vector half;          /* 0x60: half its size along each axis */

    BoxPrim(u8 uses, u128 center, const Matrix &axes, void *object, s32 shape, Vec halfSize)
        : CollisionPrim(object, shape, uses, 0), place(axes)
    {
        half = halfSize;
        place.row[3] = simd_withW(center, 1.0f);
    }

    virtual s32 touchesPoint(const PointQuery *query);
    virtual s32 touchesSphere(const SphereQuery *query);
    virtual s32 touchesLine(const LineQuery *query);
    virtual s32 touchesPath(const PathQuery *query);
    virtual void hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                           void **object, s32 *shape, s32 *attribute);
    virtual void hitBySphere(const PathQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                             void **object, s32 *shape, s32 *attribute);
    virtual s32 collectTriangles(const SphereQuery *query, VectorList *corners, VectorList *normals, NumberList *attributes);
    virtual void findTriangle(const LineQuery *query, f32 *nearest, simd::Vector *a, simd::Vector *b, simd::Vector *c,
                              simd::Vector *normal, s32 *attribute);
    virtual void addTo(AABBTree *tree);
    virtual ~BoxPrim() {}
    virtual void draw(u128 color);
};

/* A cylinder from the middle of its bottom to the middle of its top, in any direction. */
struct CylinderPrim : CollisionPrim {
    simd::Vector bottom;        /* 0x20: w is the radius */
    simd::Vector axis;          /* 0x30: from the bottom to the top */

    CylinderPrim(u8 uses, u128 start, u128 toTop, f32 radius, void *object, s32 shape)
        : CollisionPrim(object, shape, uses, 0)
    {
        bottom = simd_withW(start, radius);
        axis = toTop;
    }

    virtual s32 touchesPoint(const PointQuery *query);
    virtual s32 touchesSphere(const SphereQuery *query);
    virtual s32 touchesLine(const LineQuery *query);
    virtual s32 touchesPath(const PathQuery *query);
    virtual void hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                           void **object, s32 *shape, s32 *attribute);
    virtual void hitBySphere(const PathQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                             void **object, s32 *shape, s32 *attribute);
    virtual s32 collectTriangles(const SphereQuery *query, VectorList *corners, VectorList *normals, NumberList *attributes);
    virtual void findTriangle(const LineQuery *query, f32 *nearest, simd::Vector *a, simd::Vector *b, simd::Vector *c,
                              simd::Vector *normal, s32 *attribute);
    virtual void addTo(AABBTree *tree);
    virtual ~CylinderPrim() {}
    virtual void draw(u128 color);
};

/* A geometry with triangles: the walls of the stage and of its moving parts. The only kind with attributes. */
struct MeshPrim : CollisionPrim {
    Matrix place;               /* 0x20 */
    CollisionBody body;         /* 0x60 */

    MeshPrim(const Matrix &where, const CollisionBody &geometry, void *object, s32 shape)
        : CollisionPrim(object, shape, 0, 0), place(where), body(geometry)
    {
        include = 0xFF;
        exclude = 0;
    }
    /* Object, number and attribute are not copied: the copies are only drawn. */
    MeshPrim(const MeshPrim &other);

    virtual s32 touchesPoint(const PointQuery *query);
    virtual s32 touchesSphere(const SphereQuery *query);
    virtual s32 touchesLine(const LineQuery *query);
    virtual s32 touchesPath(const PathQuery *query);
    virtual void hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                           void **object, s32 *shape, s32 *attribute);
    virtual void hitBySphere(const PathQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal,
                             void **object, s32 *shape, s32 *attribute);
    virtual s32 collectTriangles(const SphereQuery *query, VectorList *corners, VectorList *normals, NumberList *attributes);
    virtual void findTriangle(const LineQuery *query, f32 *nearest, simd::Vector *a, simd::Vector *b, simd::Vector *c,
                              simd::Vector *normal, s32 *attribute);
    virtual void addTo(AABBTree *tree);
    virtual ~MeshPrim() {}
    virtual void draw(u128 color);
};

/* --- The detector. --- */

struct CollisionDetectorImpl {
    CollisionPrim *first, *last;    /* the shapes, each 0x80 bytes */
    s32 capacity;                   /* 0x08: when it is reached, further shapes are left out without a word */
    AABBTree tree;                  /* 0x0C: twice as many boxes, for the branches */
};

struct CollisionDetector {
    CollisionDetectorImpl *impl;

    explicit CollisionDetector(u32 capacity);
};

extern "C" {
void CollisionDetector_destruct(CollisionDetector *self);

/* Entering shapes. uses: ShapeUse; 0 leaves the shape out. object and shape are what a search hands back. */
void CollisionDetector_clear(CollisionDetector *self);
void CollisionDetector_addSphere(CollisionDetector *self, u8 uses, u128 center, void *object, s32 shape, f32 radius);
void CollisionDetector_addBox(CollisionDetector *self, u8 uses, u128 center, const Matrix *axes, u128 size, void *object,
                              s32 shape);
void CollisionDetector_addCylinder(CollisionDetector *self, u8 uses, u128 bottom, u128 axis, f32 radius, void *object, s32 shape);
void CollisionDetector_addMesh(CollisionDetector *self, const Matrix *place, const CollisionBody *body, void *object, s32 shape);
void CollisionDetector_build(CollisionDetector *self);

/* All shapes that touch a point, a sphere, a line, or a sphere on its way. Not 0 if there is one; found may be 0. At most 128
 * shapes are looked at. */
s32 CollisionDetector_findAtPoint(CollisionDetector *self, u128 point, u8 include, u8 exclude, void *ignore, FoundShapes *found);
s32 CollisionDetector_findAtSphere(CollisionDetector *self, u128 center, u8 include, u8 exclude, void *ignore,
                                    FoundShapes *found, f32 radius);
s32 CollisionDetector_findOnLine(CollisionDetector *self, u128 start, u128 end, u8 include, u8 exclude, void *ignore,
                                  FoundShapes *found);
s32 CollisionDetector_findOnPath(CollisionDetector *self, u128 start, u128 end, u8 include, u8 exclude, void *ignore,
                                  FoundShapes *found, f32 radius);

/* The first hit of a line, or of a sphere on its way (which only hits walls). Not 0 if something is hit: then w of *point is
 * the part of the way up to it. exclude: the bit of a WallUser. twoSided: also from behind. */
s8 CollisionDetector_castLine(CollisionDetector *self, u128 start, u128 end, simd::Vector *point, simd::Vector *normal,
                                void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore, u8 twoSided);
s8 CollisionDetector_castSphere(CollisionDetector *self, u128 start, u128 end, f32 radius, simd::Vector *point,
                                  simd::Vector *normal, void **object, s32 *shape, s32 *attribute, u8 exclude, void *ignore,
                                  u8 twoSided);

/* The triangles that touch a sphere, 129 at most for each wall; ignore is not looked at. And the first one on a line. */
void CollisionDetector_findTriangles(CollisionDetector *self, u128 center, f32 radius, FoundTriangles *found, u8 exclude,
                                     void *ignore, u8 twoSided);
void CollisionDetector_findTriangleOnLine(CollisionDetector *self, u128 start, u128 end, FoundTriangles *found, u8 exclude,
                                          void *ignore, u8 twoSided);

/* For debugging: the shapes, and with tree the boxes. Walls are only noted; meshPrims_draw draws them later. */
void CollisionDetector_draw(CollisionDetector *self, u8 tree);
void meshPrims_draw(void *packets);

/* The loaded geometries. */
CollisionMeshes *getCollisionMeshes();
s32 CollisionMeshes_add(CollisionMeshes *self, const simd::Octaword *name, const simd::Octaword *model,
                        const simd::Octaword *parent, CollisionMesh *mesh);
s32 CollisionMeshes_remove(CollisionMeshes *self, const simd::Octaword *name);  /* 0: there is none */
CollisionMesh *CollisionMeshes_find(CollisionMeshes *self, const simd::Octaword *name); /* 0: there is none */
/* Gives a model all geometries that belong to it by name. */
void CollisionMeshes_attachTo(CollisionMeshes *self, const simd::Octaword *modelName, void *model);
}

#endif

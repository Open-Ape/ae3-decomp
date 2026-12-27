#ifndef GAME_COLLISION_OBJECT_SHAPES_H
#define GAME_COLLISION_OBJECT_SHAPES_H

/*
 * The shapes of the objects, and the searches in them: what does this blow reach, whom does the net catch, what touches the
 * player. An object enters its shapes in preDraw, in every frame, with a number of its own for each (100, 101, ...) and with
 * the uses it is there for (ShapeUse); most let a ShapeSet do that, the shapes that belong to their model. The
 * searches follow in interact and update:
 *
 *     ShapesAtSphere reached(center, radius, self, SHAPE_DAMAGE);
 *     for (s32 i = 0; i < reached.count; ++i)
 *         ((Entity *)reached.entries[i].object)->onHit(self, reached.entries[i].shape, &hit);
 */

#include "game/collision/collision_detector.h"

/* The four searches: constructors of a list; EntityHitList_destruct is the destructor. ignore is the object whose own shapes do not
 * count, uses the ShapeUse bits of which a shape must have one. found is the same as count > 0. */
struct ShapesAtPoint : FoundShapes {
    s8 found;                   /* 0x08: true or false */
    ShapesAtPoint(u128 point, void *ignore, u8 uses);
};
struct ShapesAtSphere : FoundShapes {
    s8 found;
    ShapesAtSphere(u128 center, f32 radius, void *ignore, u8 uses);
};
struct ShapesOnLine : FoundShapes {
    s8 found;
    ShapesOnLine(u128 start, u128 end, void *ignore, u8 uses);
};
/* a sphere that moves from start to end */
struct ShapesOnPath : FoundShapes {
    s8 found;
    ShapesOnPath(u128 start, u128 end, f32 radius, void *ignore, u8 uses);
};

/* The part of a model that the shapes need. */
struct ShapedModel {
    u8 unknown_00[0x80];
    Matrix world;               /* 0x80: its place in the world */
};

enum ModelShapeKind {
    MODEL_SHAPE_BOX = 0,
    MODEL_SHAPE_SPHERE = 1,
    MODEL_SHAPE_CYLINDER = 2
};

/* The 32 bytes of a name. */
struct NameBits {
    f32 words[8];
} __attribute__((aligned(16)));

/* A shape that belongs to a model: it moves with one of its bones. The files with the shapes (shapes.h) fill the sets. */
struct ModelShape {
    u8 unknown_04[0x0C];
    simd::Octaword name;        /* 0x10 */
    simd::Octaword bone;        /* 0x30 */
    s32 kind;                   /* 0x50: ModelShapeKind */
    s32 boneNumber;             /* 0x54: -1: not looked up yet, or the model has no such bone: then it moves with the root */
    s32 uses;                   /* 0x58: ShapeUse */
    s32 unknown_5C;

    ModelShape(s32 what, s32 purpose, const simd::Octaword &ownName, const simd::Octaword &boneName)
    {
        /* matching device: names that are copied as floats do not hold up the other fields. */
        *(NameBits *)&name = *(const NameBits *)&ownName;
        *(NameBits *)&bone = *(const NameBits *)&boneName;
        kind = what;
        boneNumber = -1;
        uses = purpose;
    }

    virtual ~ModelShape() {}                                    /* 0x00, 0x04 */
    /* for debugging: bit 0 a box in magenta, bit 1 a larger one in cyan */
    virtual void draw(ShapedModel *model, s32 what) {}          /* 0x08 */
    /* enters the shape in theCollisionDetector for this frame; wanted: only these uses; withoutBones: it moves with the root */
    virtual void enter(ShapedModel *model, void *object, s32 number, s32 wanted, u8 withoutBones) = 0;  /* 0x0C */
    virtual void setPlace(const Matrix *place) = 0;             /* 0x10 */
    virtual void getPlace(Matrix *place) = 0;                   /* 0x14 */
};

struct ModelBox : ModelShape {
    Matrix place;               /* 0x60: seen from the bone. Its axes are the edges of the box. */

    ModelBox(s32 purpose, const simd::Octaword &ownName, const simd::Octaword &boneName, const Matrix &where)
        : ModelShape(MODEL_SHAPE_BOX, purpose, ownName, boneName), place(where) {}
    virtual ~ModelBox() {}
    virtual void draw(ShapedModel *model, s32 what);
    virtual void enter(ShapedModel *model, void *object, s32 number, s32 wanted, u8 withoutBones);
    virtual void setPlace(const Matrix *place);
    virtual void getPlace(Matrix *place);
};

struct ModelSphere : ModelShape {
    simd::Vector sphere;        /* 0x60: the center seen from the bone; w is the radius */

    ModelSphere(s32 purpose, const simd::Octaword &ownName, const simd::Octaword &boneName, u128 where)
        : ModelShape(MODEL_SHAPE_SPHERE, purpose, ownName, boneName)
    {
        sphere = where;
    }
    virtual ~ModelSphere() {}
    virtual void draw(ShapedModel *model, s32 what);            /* does nothing */
    virtual void enter(ShapedModel *model, void *object, s32 number, s32 wanted, u8 withoutBones);
    virtual void setPlace(const Matrix *place);                 /* the radius stays */
    virtual void getPlace(Matrix *place);
};

struct ModelCylinder : ModelShape {
    Matrix place;               /* 0x60: its y axis is half the height, its x axis the radius */

    ModelCylinder(s32 purpose, const simd::Octaword &ownName, const simd::Octaword &boneName, const Matrix &where)
        : ModelShape(MODEL_SHAPE_CYLINDER, purpose, ownName, boneName), place(where) {}
    virtual ~ModelCylinder() {}
    virtual void draw(ShapedModel *model, s32 what);            /* does nothing */
    virtual void enter(ShapedModel *model, void *object, s32 number, s32 wanted, u8 withoutBones);
    virtual void setPlace(const Matrix *place);
    virtual void getPlace(Matrix *place);
};

struct ModelShapeList {
    ModelShape **first, **last, **limit;
    ShapedModel *model;         /* 0x0C */
};

/* All shapes of a model. */
struct ShapeSet {
    ModelShapeList *list;

    ShapeSet(ShapedModel *model);
    ~ShapeSet();
};

extern "C" {
extern CollisionDetector *theCollisionDetector;

void collision_create();
void collision_destroy();
void collision_clear();
void collision_buildTree();
void collision_draw(u8 tree);

/* One shape for this frame. uses: ShapeUse; shape: the number that a search hands back. size: whole edges of the box. */
void collision_addBox(s32 uses, u128 center, const Matrix *axes, u128 size, void *object, s32 shape);
void collision_addSphere(s32 uses, u128 center, f32 radius, void *object, s32 shape);
void collision_addCapsule(s32 uses, u128 bottom, f32 radius, u128 axis, void *object, s32 shape);

/* The set of shapes of a model. The add functions return the number of the new shape in the set. */
s32 SensorSet_addBox(ShapeSet *self, s32 uses, const simd::Octaword *name, const simd::Octaword *bone, const Matrix *place);
s32 SensorSet_addSphere(ShapeSet *self, s32 uses, const simd::Octaword *name, const simd::Octaword *bone, u128 sphere);
s32 SensorSet_addCylinder(ShapeSet *self, s32 uses, const simd::Octaword *name, const simd::Octaword *bone, const Matrix *place);
s32 SensorSet_getCount(const ShapeSet *self);
/* Enters all shapes with one of these uses for this frame, for example SHAPE_ALL. A search hands back firstNumber plus the
 * number of the shape in the set. Returns how many were entered. The objects call it in preDraw. */
s32 SensorSet_submit(ShapeSet *self, void *object, s32 uses, s32 firstNumber);
s32 SensorSet_submitAtModel(ShapeSet *self, void *object, s32 uses, s32 firstNumber);
void SensorSet_draw(ShapeSet *self, s32 what);
void SensorSet_setTransform(ShapeSet *self, s32 number, const Matrix *place);
void SensorSet_getTransform(ShapeSet *self, s32 number, Matrix *place);
const simd::Octaword *SensorSet_getName(ShapeSet *self, s32 number);
}

#endif

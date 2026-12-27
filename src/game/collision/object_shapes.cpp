/*
 * The shapes of the objects: the detector that holds them for one frame, the four searches in it, and the sets of shapes that
 * models carry. include/game/collision/object_shapes.h explains the classes.
 */
#include "game/collision/object_shapes.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

extern "C" {
void *_Znwj(u32);
void _ZdlPv(void *);

/* marks of the profiler */
void profiler_beginSection(const char *name, u32 color);
void profiler_endSection(const char *name);

/* the list of shapes: a vector of the library */
void vector_construct_Sensor(ModelShapeList *self, const void *allocator);
void vector_insert_Sensor(ModelShapeList *self, ModelShape **place, ModelShape *const *shape);
void vector_pushBack_Sensor(ModelShapeList *self, ModelShape *const *shape);
s32 SensorList_submit(ModelShapeList *self, void *object, s32 uses, s32 firstNumber, u8 withoutBones);
void deleteSensors(ModelShape **first, ModelShape **last, s32);
void vector_free_Sensor(ModelShapeList *self);

/* the model */
s32 Animator_findNode(ShapedModel *model, const simd::Octaword *bone);  /* the number of a bone, or -1 */
Matrix *Animator_getModelMtxArray(ShapedModel *model);              /* the matrices of its bones */
void Matrix_splitScale(Matrix *turn, simd::Vector *size, const Matrix *m);  /* takes a matrix apart */
}

/* --- The searches: constructors of their results --- */

ShapesAtPoint::ShapesAtPoint(u128 point, void *ignore, u8 uses)
{
    entries = 0;
    count = 0;
    found = CollisionDetector_findAtPoint(theCollisionDetector, point, uses, 0, ignore, this);
}

ShapesAtSphere::ShapesAtSphere(u128 center, f32 radius, void *ignore, u8 uses)
{
    entries = 0;
    count = 0;
    found = CollisionDetector_findAtSphere(theCollisionDetector, center, uses, 0, ignore, this, radius);
}

ShapesOnLine::ShapesOnLine(u128 start, u128 end, void *ignore, u8 uses)
{
    entries = 0;
    count = 0;
    found = CollisionDetector_findOnLine(theCollisionDetector, start, end, uses, 0, ignore, this);
}

ShapesOnPath::ShapesOnPath(u128 start, u128 end, f32 radius, void *ignore, u8 uses)
{
    entries = 0;
    count = 0;
    found = CollisionDetector_findOnPath(theCollisionDetector, start, end, uses, 0, ignore, this, radius);
}

/* --- The detector --- */

extern "C" {

/* Once, when the game begins to load a stage; 256 shapes are the most. */
void collision_create()
{
    theCollisionDetector = new CollisionDetector(256);
}

void collision_destroy()
{
    CollisionDetector *shapes = theCollisionDetector;
    if (shapes) {
        CollisionDetector_destruct(shapes);
        _ZdlPv(shapes);
    }
    theCollisionDetector = 0;
}

void collision_addBox(s32 uses, u128 center, const Matrix *axes, u128 size, void *object, s32 shape)
{
    CollisionDetector_addBox(theCollisionDetector, (u8)uses, center, axes, size, object, shape);
}

void collision_addSphere(s32 uses, u128 center, f32 radius, void *object, s32 shape)
{
    CollisionDetector_addSphere(theCollisionDetector, (u8)uses, center, object, shape, radius);
}

void collision_addCapsule(s32 uses, u128 bottom, f32 radius, u128 axis, void *object, s32 shape)
{
    CollisionDetector_addCylinder(theCollisionDetector, (u8)uses, bottom, axis, radius, object, shape);
}

/* Before the objects enter their shapes. */
void collision_clear()
{
    CollisionDetector_clear(theCollisionDetector);
}

/* After preDraw of all objects. The profiler shows the time for it as "sensor fix". */
void collision_buildTree()
{
    profiler_beginSection("sensor fix", 0x80000080);
    CollisionDetector_build(theCollisionDetector);
    profiler_endSection("sensor fix");
}

void collision_draw(u8 tree)
{
    CollisionDetector_draw(theCollisionDetector, tree);
}

}

/* --- The set of shapes of a model --- */

/* The empty object of the library that gives a list its memory. */
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};

/* The list begins empty. matching device: the compiler puts the constructor in place once and then calls it. */
static inline void makeEmpty(ModelShapeList *list, const Allocator &)
{
    list->first = 0;
    list->last = 0;
    list->limit = 0;
}

struct ShapeIterator {
    ModelShape **current;

    ShapeIterator(ModelShape **p) : current(p) {}
    void operator++() { ++current; }
    ModelShape *operator*() const { return *current; }
    bool operator!=(const ShapeIterator &other) const { return current != other.current; }
};

extern "C" {

/* When a model gets its first shape (Model_getShapes). The two functions are the two copies of a constructor. */
void SensorSet_construct_base(ShapeSet *self, ShapedModel *model)
{
    ModelShapeList *list = (ModelShapeList *)_Znwj(sizeof(ModelShapeList));
    makeEmpty(list, Allocator());
    list->model = model;
    self->list = list;
}

void SensorSet_construct(ShapeSet *self, ShapedModel *model)
{
    u8 allocator[0x10];
    ModelShapeList *list = (ModelShapeList *)_Znwj(sizeof(ModelShapeList));
    vector_construct_Sensor(list, allocator);
    list->model = model;
    self->list = list;
}

static inline void deleteShapes(ModelShapeList *const &list)
{
    ModelShape **first = list->first;
    ModelShape **last = list->last;
    deleteSensors(first, last, 0);
    vector_free_Sensor(list);
}

static inline void deleteList(ModelShapeList *const &list)
{
    if (list) {
        deleteShapes(list);
        _ZdlPv(list);
    }
}

/* With the model: deletes the shapes and the list. */
void ShapeSet_destruct_base(ShapeSet *self)
{
    ModelShapeList *list = self->list;
    deleteList(list);
}

void ShapeSet_destruct(ShapeSet *self)
{
    ModelShapeList *list = self->list;
    deleteList(list);
}

s32 SensorSet_getCount(const ShapeSet *self)
{
    return self->list->last - self->list->first;
}

/* The three kinds. bone: the shape moves with this bone; name: how the file calls the shape. Return its number in the set. */

s32 SensorSet_addBox(ShapeSet *self, s32 uses, const simd::Octaword *name, const simd::Octaword *bone, const Matrix *place)
{
    ModelShapeList *list = self->list;
    ModelShape *shape = new ModelBox(uses, *name, *bone, *place);
    ModelShape **end = list->last;
    if (end != list->limit) {
        if (end)
            *end = shape;
        list->last = end + 1;
    } else
        vector_insert_Sensor(list, end, &shape);
    return (list->last - list->first) - 1;
}

s32 SensorSet_addSphere(ShapeSet *self, s32 uses, const simd::Octaword *name, const simd::Octaword *bone, u128 sphere)
{
    ModelShapeList *list = self->list;
    ModelShape *shape = new ModelSphere(uses, *name, *bone, sphere);
    vector_pushBack_Sensor(list, &shape);
    return (list->last - list->first) - 1;
}

s32 SensorSet_addCylinder(ShapeSet *self, s32 uses, const simd::Octaword *name, const simd::Octaword *bone, const Matrix *place)
{
    ModelShapeList *list = self->list;
    ModelShape *shape = new ModelCylinder(uses, *name, *bone, *place);
    vector_pushBack_Sensor(list, &shape);
    return (list->last - list->first) - 1;
}

s32 SensorSet_submit(ShapeSet *self, void *object, s32 uses, s32 firstNumber)
{
    return SensorList_submit(self->list, object, uses, firstNumber, 0);
}

/* The same with the matrix of the model alone, as if all shapes belonged to its root. */
s32 SensorSet_submitAtModel(ShapeSet *self, void *object, s32 uses, s32 firstNumber)
{
    return SensorList_submit(self->list, object, uses, firstNumber, 1);
}

/* For debugging; bits of what: 2, a second box a little larger. */
void SensorSet_draw(ShapeSet *self, s32 what)
{
    ModelShapeList *list = self->list;
    ShapeIterator it = list->first;
    for (; it != list->last; ++it)
        (*it)->draw(list->model, what);
}

void SensorSet_setTransform(ShapeSet *self, s32 number, const Matrix *place)
{
    ModelShape **shape = self->list->first;
    shape += number;
    (*shape)->setPlace(place);
}

void SensorSet_getTransform(ShapeSet *self, s32 number, Matrix *place)
{
    ModelShape **shape = self->list->first;
    shape += number;
    (*shape)->getPlace(place);
}

const simd::Octaword *SensorSet_getName(ShapeSet *self, s32 number)
{
    ModelShape **shape = self->list->first;
    shape += number;
    return &(*shape)->name;
}

}

/* ====== Inline functions of the file ======
 * ModelBox::draw and SensorList_submit stand in files of their own in object_shapes/. */

void ModelBox::enter(ShapedModel *model, void *object, s32 number, s32 wanted, u8 withoutBones)
{
    if (boneNumber < 0)
        boneNumber = Animator_findNode(model, &bone);
    Matrix turn, world;
    if (boneNumber >= 0 && !withoutBones) {
        Matrix &moved = Animator_getModelMtxArray(model)[boneNumber];
        world = model->world * moved * place;
    } else {
        world = model->world * place;
    }
    simd::Vector size;
    Matrix_splitScale(&turn, &size, &world);
    collision_addBox(uses & wanted, turn.row[3], &turn, size, object, number);
}

void ModelBox::setPlace(const Matrix *where)
{
    place = *where;
}

void ModelBox::getPlace(Matrix *where)
{
    *where = place;
}

void ModelSphere::draw(ShapedModel *, s32)
{
}

void ModelSphere::enter(ShapedModel *model, void *object, s32 number, s32 wanted, u8 withoutBones)
{
    if (boneNumber < 0)
        boneNumber = Animator_findNode(model, &bone);
    Vec position;
    if (boneNumber >= 0 && !withoutBones) {
        Matrix &moved = Animator_getModelMtxArray(model)[boneNumber];
        position = transformPoint(model->world * moved, sphere);
    } else {
        /* matching device: the rows are read directly. */
        Vec point = sphere;
        Vec v = __builtin_mips5900_vmulbc(15, model->world.row[0], point, 1, point);
        v = __builtin_mips5900_vmaddbc(15, v, model->world.row[1], point, 2, v);
        v = __builtin_mips5900_vmaddbc(15, v, model->world.row[2], point, 4, v);
        position = __builtin_mips5900_vmaddbc(15, v, model->world.row[3], vecUnit, 8, v);
    }
    collision_addSphere(uses & wanted, (u128)position, lane(sphere, 3), object, number);
}

void ModelSphere::setPlace(const Matrix *where)
{
    lane(sphere, 0) = lane(where->row[3], 0);
    lane(sphere, 1) = lane(where->row[3], 1);
    lane(sphere, 2) = lane(where->row[3], 2);
}

void ModelSphere::getPlace(Matrix *where)
{
    *where = translation(sphere);
}

void ModelCylinder::draw(ShapedModel *, s32)
{
}

void ModelCylinder::enter(ShapedModel *model, void *object, s32 number, s32 wanted, u8 withoutBones)
{
    if (boneNumber < 0)
        boneNumber = Animator_findNode(model, &bone);
    Matrix world, turn;
    if (boneNumber >= 0 && !withoutBones) {
        Matrix &moved = Animator_getModelMtxArray(model)[boneNumber];
        world = model->world * moved * place;
    } else {
        world = model->world * place;
    }
    simd::Vector size;
    simd::Vector *radius = &size;   /* x */
    Matrix_splitScale(&turn, radius, &world);
    collision_addCapsule(uses & wanted, asBits(subtract(world.row[3], world.row[1])), Lane(radius, 0),
                             asBits(scale(world.row[1], 2.0f)), object, number);
}

void ModelCylinder::setPlace(const Matrix *where)
{
    place = *where;
}

void ModelCylinder::getPlace(Matrix *where)
{
    *where = place;
}

extern "C" {

void vector_construct_Sensor(ModelShapeList *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

void free(void *);

void vector_free_Sensor(ModelShapeList *self)
{
    ModelShape **first = self->first;
    if (self->limit - first != 0)
        free(first);
}

/* matching device: the end is an argument by reference, which keeps the last call from becoming a jump. */
static inline void appendAt(ModelShapeList *self, ModelShape **const &end, ModelShape *const *shape)
{
    if (end != self->limit) {
        if (end)
            *end = *shape;
        ++self->last;
    } else
        vector_insert_Sensor(self, end, shape);
}

void vector_pushBack_Sensor(ModelShapeList *self, ModelShape *const *shape)
{
    ModelShape **end = self->last;
    appendAt(self, end, shape);
}

}

/*
 * What is drawn: Model, a thing in the world with its levels of detail; RemoraObject, a model that hangs on another one;
 * ModelOverrides, what is different for one model alone. Behind them stand the occluders of a scene, which hide what is
 * behind them, and the fades of the whole picture.
 *
 * include/game/models/remora_object.h explains the classes. Angles are in radians, times in seconds.
 */
#include "game/models/remora_object.h"
#include "game/models/animator.h"
#include "game/models/scene.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

typedef simd::Octaword Name;
typedef simd::Vector Vector;
typedef simd::Floats Floats;
typedef int Ints __attribute__((vector_size(16)));
typedef m2c_ee_v2di Longs;

/* matching device: the constant (0, 0, 0, 1) of the vector unit. */
register Floats unit asm("vf0");

/* The data of the graphics library for one camera. */
struct RenderView {
    u8 unknown_00[0xE0];
    Matrix view;                /* 0xE0: from the world to the space of the camera */
    u8 unknown_120[0x3A0 - 0x120];
    Matrix camera;              /* 0x3A0: where the camera stands */
};

/* The times that go to the graphics library with a model. The bits of mask say which ones are given. */
struct RenderTimes {
    s32 mask;
    f32 times[5];
};

struct I3dManager;              /* the models that are loaded, by name */
struct TextureDatabase;
struct DebugDraw;
struct MotionTable;

extern "C" {
void *memcpy(void *, const void *, u32);
void *memmove(void *, const void *, u32);
void *malloc(u32);
void free(void *);
s32 strcmp(const char *, const char *);
s32 strncmp(const char *, const char *, u32);
f32 fastSin(f32);
f32 fastCos(f32);
Name Octaword_fromText(const char *text) throw();

/* Vectors: one of four elements; one element replaced; made of four numbers; with another last element. */
f32 simd_Vector_get(u128 vector, s32 index) throw();
u128 simd_Vector_with(u128 vector, s32 index, f32 value) throw();
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w) throw();
s128 simd_withW(s128 vector, f32 w) throw();
/* The product of two quaternions, and the matrix of a turn that is given as one. */
s128 simd_multiplyQuaternions(s128 a, s128 b) throw();
Matrix *Matrix_fromQuaternion(Matrix *out, s128 quaternion) throw();
/* Takes a matrix apart into a rotation and the scale. */
void Matrix_splitScale(Matrix *rotation, Vector *scale, const Matrix *matrix);
void ModelBounds_clear(void *bounds) throw();                   /* clears a ball and a box */
void ModelBounds_updateSphere(void *bounds);                           /* the ball around the box behind it */

I3dManager *i3rTable();
s32 I3rTable_find(I3dManager *self, const Name *type);      /* the number of a model, -1 if it is not loaded */
I3dModelData *I3rTable_getData(I3dManager *self, s32 number, s32 level);
I3dModelData *I3rTable_findData(I3dManager *self, const Name *type, s32 level);
void I3dModel_construct(I3dModel *self) throw();                 /* constructor of a level of detail */
void I3dModel_destruct(I3dModel *self) throw();                 /* its destructor, which is empty */
s32 I3dModel_setData(I3dModel *self, I3dModelData *data, const Name *owner);
void MotionTable_remove(MotionTable *table, const Name *motion, s32);

void SensorSet_construct(ModelShapes *self, Animator *animator);  /* constructors and destructors */
void ShapeSet_destruct(ModelShapes *self);
void ModelCollision_construct(ModelCollision *self, Animator *animator);
void ModelCollision_destruct(ModelCollision *self);
void LocatorSet_construct(ModelMarks *self, Animator *animator);
void LocatorSet_destruct(ModelMarks *self);

/* The graphics library */
extern struct RenderMemory *i3dRender;
u32 I3dRender_getFreeMemory(RenderMemory *self);                      /* how many bytes are free */
RenderView *RenderContext_getCamera(RenderContext *context);
/* 0: a ball is outside of the view. depth: may be 0; gets how far away it is. */
s32 I3dPreparedCamera_testSphere(RenderView *view, const Vector *center, f32 *depth, f32 radius);
s32 i3d_drawModel(RenderContext *context, I3dModelData *data, const Matrix *nodes, const Matrix *matrix,
                  const RenderTimes *times);

/* Drawing for debugging */
void DbgDraw_construct(DebugDraw *self) throw();                /* constructor */
void DbgDraw_addAxes(DebugDraw *self, const Matrix *matrix) throw();  /* the axes of a matrix */
void DbgDraw_addTextWithDepth(DebugDraw *self, s128 position, const char *text, s32) throw();

extern f32 game_pictureTime;          /* seconds for each frame */
extern bool playDemo_hidesModels;         /* models are not drawn for the moment; not in the Japanese version */

/* This file */
s32 Model_reset(Model *self);
void Model_updateMatrix(Model *self);
ModelOverrides *Model_findOverrides(Model *self);
s32 Model_hasBillboards(Model *self);
RemoraObject *Model_findAttached(Model *self, const Name *type);
void BoundingBox_construct(void *self);
void RemoraObject_construct(RemoraObject *self, const Name *type, Model *owner);
void RemoraObject_destruct(RemoraObject *self);
RemoraObject *RemoraObject_setNext(RemoraObject *self, RemoraObject *next);
RemoraObject *RemoraObject_getNext(RemoraObject *self) throw();
s32 RemoraObject_draw(RemoraObject *self, RenderContext *context, bool usesDrawScale);
void RemoraObject_show(RemoraObject *self, s32 shown);
const Name *RemoraObject_getName(RemoraObject *self) throw();
void ModelOverrides_construct(ModelOverrides *self);
void ModelOverrides_destruct(ModelOverrides *self);
s32 ModelOverrides_changesData(ModelOverrides *self);
void ModelOverrides_apply(ModelOverrides *self, I3dModelData *data, s32 level);
void ModelOverrides_restore(ModelOverrides *self, I3dModelData *data);
void ModelOverrides_turnBillboards(ModelOverrides *self, Animator *animator, RenderContext *context);
}

/* ---- Vectors ---- */

/* The first element. */
static inline f32 getX(Ints v)
{
    f32 x;
    /* matching device: a move from an integer to a float register that keeps the lower word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getX(u128 v) { return getX((Ints)v); }
static inline f32 getX(s128 v) { return getX((Ints)v); }
static inline f32 getX(Floats v) { return getX((Ints)v); }
static inline f32 getY(u128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(u128 v) { return getX(m2c_ee_pcpyud(v, 0)); }
static inline f32 getY(Floats v) { return getX(__builtin_mips5900_prot3w((Ints)v)); }
static inline f32 getZ(Floats v) { return getX((Ints)__builtin_mips5900_pcpyud((Longs)v, (Longs)(s128)0)); }

/* One element of a vector, by its number. */
struct Element {
    Vector *const vector;
    const s32 index;

    Element(Vector *v, s32 i) : vector(v), index(i) {}
    f32 get() const
    {
        u128 t;
        /* matching device: the shift by a number of bytes has no builtin; the waiting instructions are part of it. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->quad));
        return getX(t);
    }
    /* The same as a call. */
    operator f32() const { return simd_Vector_get(vector->quad, index); }
    const Element &operator=(f32 value) const
    {
        vector->quad = simd_Vector_with(vector->quad, index, value);
        return *this;
    }
    const Element &operator=(const Element &other) const { return *this = (f32)other; }
    /* The same as =, in place. */
    const Element &insert(f32 value) const
    {
        u128 old = vector->quad;
        Longs mask, word;
        s32 shift = 16 - index * 4;
        mask = (Longs)(u128)0xFFFFFFFF;
        /* matching device: the float goes into the mask as it is, without a register of its own. */
        asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
        /* matching device: turns the value and its mask by the same number of bytes; there is no builtin. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(shift));
        mask = __builtin_mips5900_pnor(mask, (Longs)(u128)0);
        vector->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Longs)old, mask), word);
        return *this;
    }
};

static inline Element element(Vector &v, s32 index) { return Element(&v, index); }

/* matching device: a matrix that is copied through the registers of the vector unit. */
struct FloatMatrix {
    Floats row[4];

    FloatMatrix(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

/* The square of the length, in the first element. */
static inline Floats lengthSquared(Floats v)
{
    Floats sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}
static inline f32 length(Floats v) { return __builtin_sqrtf(getX(lengthSquared(v))); }

static inline Floats transform(const FloatMatrix &m, Floats v)
{
    Floats sum = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], v, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, m.row[3], v, 8, sum);
}

/* The same with 1 for the last element of v. */
static inline Floats transformPoint(const Matrix &m, Floats v)
{
    Floats sum = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], v, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, m.row[3], unit, 8, sum);
}

/* matching device: a row of a matrix as a type of its own, so that its store does not wait for the stores of vectors. */
struct Row {
    s128 quad;
};

/* ---- Model ---- */

Model::Model()
{
    BoundingBox_construct(&boxMin);
    Model_reset(this);
}

Model::~Model() {}

static inline bool operator==(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline Name noName()
{
    Name name;
    name.lo = 0;
    name.hi = 0;
    return name;
}

static inline Row makeRow(s128 quad)
{
    Row row;
    row.quad = quad;
    return row;
}

/* matching device: a flag as a character: the compiler does not move its store past the ones around it. */
static inline u8 &asByte(bool &flag) { return (u8 &)flag; }

/* Bodies, points and shapes of the nodes: here only as far as Model makes and deletes them. */
struct ModelShapes {
    void *impl;

    ModelShapes(Animator *animator) { SensorSet_construct(this, animator); }
    ~ModelShapes() { ShapeSet_destruct(this); }
};

struct ModelCollision {
    void *impl;

    ModelCollision(Animator *animator) { ModelCollision_construct(this, animator); }
    ~ModelCollision() { ModelCollision_destruct(this); }
};

struct ModelMarks {
    void *impl;

    ModelMarks(Animator *animator) { LocatorSet_construct(this, animator); }
    ~ModelMarks() { LocatorSet_destruct(this); }
};

/* I3dModel as an element of an array: with its constructor and destructor, which i3d.h does not have. */
struct ModelLevel {
    u8 bytes[sizeof(I3dModel)];

    ModelLevel() { I3dModel_construct((I3dModel *)this); }
    ~ModelLevel() { I3dModel_destruct((I3dModel *)this); }
} __attribute__((aligned(16)));

static inline void deleteOverrides(ModelOverrides *overrides)
{
    if (overrides) {
        ModelOverrides_destruct(overrides);
        operator delete(overrides);
    }
}

static inline void deleteLevel(I3dModel *model)
{
    if (model) {
        I3dModel_destruct(model);
        operator delete(model);
    }
}

static inline void deleteRemora(RemoraObject *remora)
{
    if (remora) {
        RemoraObject_destruct(remora);
        operator delete(remora);
    }
}

/* The object that draws lines and texts for debugging. It is made when it is first needed. */
struct DebugDraw {
    u8 unknown_00[0x10];

    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &GetD_0072C6E0()
{
    static DebugDraw debugDraw;
    return debugDraw;
}

extern "C" {

/* Everything as in a new model: without data, shown, at the origin with size 1. Deletes nothing. */
s32 Model_reset(Model *self)
{
    asByte(self->shown) = true;
    self->levels = 0;
    /* The matrix that changes nothing. */
    Longs zero = (Longs)(u128)0;
    Longs w = __builtin_mips5900_pcpyud(zero, (Longs)__builtin_mips5900_prot3w((Ints)unit));
    (Row &)self->matrix.row[3] = makeRow((s128)w);
    Longs y = __builtin_mips5900_pcpyud(w, zero);
    (Row &)self->matrix.row[1] = makeRow((s128)y);
    Ints x = __builtin_mips5900_prot3w((Ints)y);
    (Row &)self->matrix.row[0] = makeRow((s128)x);
    Ints z = __builtin_mips5900_prot3w(x);
    (Row &)self->matrix.row[2] = makeRow((s128)z);
    self->name = noName();
    ModelBounds_clear(&self->sphere);
    element(self->position, 0) = element(self->position, 1) = element(self->position, 2) =
        element(self->position, 3).insert(0.0f).get();
    element(self->rotation, 0) = element(self->rotation, 1) = element(self->rotation, 2) = element(self->rotation, 3) = 0.0f;
    element(self->scale, 0) = element(self->scale, 1) = element(self->scale, 2) = element(self->scale, 3) = 1.0f;
    /* matching device: the order of these assignments. */
    self->order = 1000;
    self->rate = 1.0f;
    self->playMode = MODEL_TIME_SET;
    self->animator = 0;
    asByte(self->isLit) = true;
    self->shapes = 0;
    self->marks = 0;
    self->collision = 0;
    self->time = 0.0f;
    self->attached = 0;
    self->overrides = 0;
    asByte(self->culls) = false;
    asByte(self->hasFog) = true;
    self->lightMask = 1;
    asByte(self->isVisible) = true;
    self->drawScale = 1.0f;
    self->mask = -1;
    return 1;
}

/* Only the count of levels is used. */
bool Model_createLevels(Model *self, const ModelLevels *levels)
{
    I3dModel **slot = &self->levels;
    memcpy(&self->levelCount, levels, sizeof(ModelLevels));
    if (*slot)
        return false;
    *slot = (I3dModel *)new ModelLevel[self->levelCount];
    return true;
}

/* The same as Model_setLevel, for the finest data of a type. The type has to be loaded. */
u8 Model_setLevelByName(Model *self, s32 level, const Name *type, s32 format)
{
    return Model_setLevel(self, level, I3rTable_findData(i3rTable(), type, 0), format);
}

u8 Model_setLevel(Model *self, s32 level, I3dModelData *data, s32 format)
{
    switch (format) {
    case MODEL_FORMAT_I3D:
        I3dModel_setData(&self->levels[level], data, &self->name);
        self->format = MODEL_FORMAT_I3D;
        if (!self->animator)
            self->animator = new Animator(self);
        if (level > 0)
            Animator_connectLod(self->animator, level);
        break;
    }
    return true;
}

void Model_setLevelRange(Model *self, s32 level, f32 nearest, f32 farthest)
{
    I3dModel *model = &self->levels[level];
    model->nearDistance = nearest;
    model->farDistance = farthest;
}

/* Plays a motion again and again from now on, without a Puppet. */
s32 Model_playMotion(Model *self, const char *motion, s32 format)
{
    switch (format) {
    case MODEL_FORMAT_I3D:
        Name name = Octaword_fromText(motion);
        Animator_setMotionByName(self->animator, &name);
        self->animator->playMode = PLAY_LOOP;
        break;
    }
    return 1;
}

/* Takes a motion out of the table of the loaded ones, for all models. */
s32 Model_unloadMotion(Model *self, const char *motion)
{
    MotionTable *table = getMotionTable();
    Name name = Octaword_fromText(motion);
    MotionTable_remove(table, &name, 0);
    return 1;
}

s32 Model_clear(Model *self)
{
    delete[] (ModelLevel *)self->levels;
    delete self->animator;
    delete self->shapes;
    delete self->marks;
    delete self->collision;
    deleteRemora(self->attached);
    deleteOverrides(self->overrides);
    Model_reset(self);
    return 1;
}

s32 Model_setMatrix(Model *self, const Matrix *matrix)
{
    self->matrix = *matrix;
    if (self->animator)
        self->animator->world = *matrix;
    return 1;
}

}

/* ---- Model: matrix from position, rotation and scale ---- */

extern "C" {

/* Model_updateMatrix: see remora_object/Model_updateMatrix.cpp. */

/* Model_draw: see remora_object/Model_draw.cpp. */

/* Nobody calls it. */
s32 Model_getWordAfterLevelCount(Model *self)
{
    return self->unknown_44;
}

s32 Model_setPosition(Model *self, f32 x, f32 y, f32 z)
{
    element(self->position, 0) = x;
    element(self->position, 1) = y;
    element(self->position, 2) = z;
    Model_updateMatrix(self);
    return 1;
}

u128 Model_getPosition(Model *self)
{
    return self->position;
}

s32 Model_setRotation(Model *self, f32 x, f32 y, f32 z)
{
    element(self->rotation, 0) = x;
    element(self->rotation, 1) = y;
    element(self->rotation, 2) = z;
    Model_updateMatrix(self);
    return 1;
}

u128 Model_getRotation(Model *self)
{
    return self->rotation;
}

s32 Model_setScale(Model *self, f32 x, f32 y, f32 z)
{
    element(self->scale, 0) = x;
    element(self->scale, 1) = y;
    element(self->scale, 2) = z;
    Model_updateMatrix(self);
    return 1;
}

I3dModel *Model_getLevel(void *self, s32 level)
{
    return &((Model *)self)->levels[level];
}

ModelShapes *Model_getShapes(Model *self)
{
    if (self->shapes)
        return self->shapes;
    ModelShapes *made = new ModelShapes(self->animator);
    self->shapes = made;
    return made;
}

ModelCollision *Model_getCollision(Model *self)
{
    if (!self->collision)
        self->collision = new ModelCollision(self->animator);
    return self->collision;
}

ModelMarks *Model_getMarks(Model *self)
{
    if (self->marks)
        return self->marks;
    ModelMarks *made = new ModelMarks(self->animator);
    self->marks = made;
    return made;
}

f32 Model_getTime(Model *self)
{
    return self->time;
}

s32 Model_setTime(Model *self, f32 seconds)
{
    self->time = seconds;
    return 1;
}

s32 Model_setRate(Model *self, f32 rate)
{
    self->rate = rate;
    return 1;
}

f32 Model_getRate(Model *self)
{
    return self->rate;
}

s32 Model_getPlayMode(Model *self)
{
    return self->playMode;
}

/* mode: ModelPlayMode */
void Model_setPlayMode(Model *self, s32 mode)
{
    self->playMode = mode;
}

/* The new one becomes the first of the list. The same type can hang on it twice. */
s32 Model_attach(Model *self, const Name *type)
{
    if (I3rTable_find(i3rTable(), type) < 0)
        return 0;
    RemoraObject *remora = (RemoraObject *)operator new(sizeof(RemoraObject));
    RemoraObject_construct(remora, type, self);
    self->attached = RemoraObject_setNext(remora, self->attached);
    return 1;
}

/* The first one of this type. */
s32 Model_detach(Model *self, const Name *type)
{
    RemoraObject *remora = self->attached;
    if (remora) {
        if (*RemoraObject_getName(remora) == *type) {
            self->attached = RemoraObject_getNext(remora);
            RemoraObject_setNext(remora, 0);
            deleteRemora(remora);
            return 1;
        }
        RemoraObject *previous = remora;
        for (remora = RemoraObject_getNext(previous); remora; previous = remora, remora = RemoraObject_getNext(remora)) {
            if (*RemoraObject_getName(remora) == *type) {
                RemoraObject_setNext(previous, RemoraObject_getNext(remora));
                RemoraObject_setNext(remora, 0);
                deleteRemora(remora);
                return 1;
            }
        }
    }
    return 0;
}

s32 Model_showAttached(Model *self, const Name *type, u8 shown)
{
    RemoraObject *remora = Model_findAttached(self, type);
    if (remora) {
        RemoraObject_show(remora, shown);
        return 1;
    }
    return 0;
}

/* For debugging: the axes and the name of each node. Nobody calls it. */
void Model_drawSkeleton(Model *self)
{
    Animator *animator = self->animator;
    const Matrix *nodes = Animator_getModelMtxArray(animator);
    for (s32 i = 0; i < animator->nodeSet.count; i++) {
        Matrix matrix;
        Matrix_multiply(&matrix, &self->matrix, &nodes[i]);
        DbgDraw_addAxes(&GetD_0072C6E0(), &matrix);
        const char *name = (const char *)&Animator_getNode(animator, i)->name;
        s128 position = matrix.row[3].quad;
        DbgDraw_addTextWithDepth(&GetD_0072C6E0(), position, name, -2);
    }
}

}

/* ---- RemoraObject ---- */

/* The table of nodes begins with the count of the nodes of the owner. -1: the remora has no node with this name. */
struct RemoraNodes {
    s16 count;
    s16 nodes[1];
};

/* matching device: a matrix whose copy may change numbers of two bytes. */
union MatrixWords {
    s128 rows[4];
    u16 halves[32];
};

struct RemoraObjectImpl {
    Name name;                  /* 0x00: the type of the model */
    Model *owner;               /* 0x20 */
    I3dModel *model;            /* 0x24: a remora has one level of detail */
    RemoraObject *next;         /* 0x28: the next one of the same owner; this one deletes it */
    Matrix *localMtx;           /* 0x2C: one for each node */
    Matrix *modelMtx;           /* 0x30 */
    bool ready;                 /* 0x34: nodes is up to date */
    bool shown;                 /* 0x35 */
    s32 capacity;               /* 0x38: of nodes */
    RemoraNodes *nodes;         /* 0x3C: for each node of the owner the one of the remora that takes its matrix */

    RemoraObjectImpl(const simd::Octaword &type, Model *model);
    ~RemoraObjectImpl()
    {
        MemoryManager_free(nodes);
        deleteLevel(model);
        deleteRemora(next);
        MemoryManager_free(localMtx);
        MemoryManager_free(modelMtx);
    }
    void updateAnim();
};

extern "C" {
extern const char D_006ECE40[], D_006ECE58[], D_006ECDD8[];     /* texts for messages about memory */
extern const char D_006ECE98[], D_006ECE70[];
extern const Name D_006ECE20;                                   /* the name of the node to which new ones without a parent go */
}

/* RemoraObjectImpl_construct: see remora_object/RemoraObjectImpl_construct.cpp. */

extern "C" {

void RemoraObjectImpl_setNext(RemoraObjectImpl *self, RemoraObject *next)
{
    self->next = next;
}

/*
 * Each node stands where the node of the owner with the same name stands; the others stand as the model was built. A texture that
 * is replaced for the owner is also replaced here. Draws the next ones of the list too.
 */
bool RemoraObjectImpl_draw(RemoraObjectImpl *self, RenderContext *context, bool usesDrawScale)
{
    if (!self->ready)
        self->updateAnim();
    I3dModelData *data = self->model->data;
    Animator *animator = self->owner->animator;
    I3dModelData_getLocalMatrices(data, self->localMtx);
    I3dModelData_composeMatrices(data, self->modelMtx, self->localMtx);
    const Matrix *source = Animator_getModelMtxArray(animator);
    const u16 *nodes = (const u16 *)self->nodes;
    for (s32 i = 0; i < nodes[0]; i++) {
        u16 node = nodes[i + 1];
        if (node != 0xFFFF)
            (MatrixWords &)self->modelMtx[node] = (const MatrixWords &)*source;
        source++;
    }
    Matrix matrix = Model_getDrawMatrix(self->owner, usesDrawScale);
    if (self->shown) {
        I3dModelData *changed = 0;
        if (self->owner->overrides) {
            if (ModelOverrides_changesData(Model_getOverrides(self->owner))) {
                changed = data;
                ModelOverrides_apply(Model_getOverrides(self->owner), data, 0);
            }
        }
        i3d_drawModel(context, data, self->modelMtx, &matrix, 0);
        if (changed)
            ModelOverrides_restore(Model_getOverrides(self->owner), changed);
    }
    if (self->next)
        RemoraObject_draw(self->next, context, usesDrawScale);
    return true;
}

}

/* Works out which node of the owner belongs to which one of the remora, by their names; for the rest of the list too. */
void RemoraObjectImpl::updateAnim()
{
    if (ready)
        return;

    Animator *animator = owner->animator;
    s32 count = I3dModel_getNodeCount(model);
    s32 ownerCount = Animator_getNodeCount(animator);
    s32 needed = ownerCount + 1;
    if (capacity < needed) {
        MemoryManager_free(nodes);
        /* Too few bytes for that many numbers of two bytes: one is missing. The memory comes in blocks of 128 bytes. */
        nodes = (RemoraNodes *)MemoryManager_allocate(ownerCount * 2 + 1, D_006ECE98, D_006ECE70);
        capacity = needed;
    }
    nodes->count = ownerCount;
    for (s32 i = 0; i < ownerCount; i++) {
        Name nodeName = Animator_getNodeName(animator, i);
        const char *text = (const char *)&nodeName;
        nodes->nodes[i] = -1;
        for (s32 j = 0; j < count; j++) {
            if (strcmp(I3dModel_getNodeName(model, j), text) == 0) {
                nodes->nodes[i] = j;
                break;
            }
        }
    }
    ready = true;
    if (next)
        RemoraObject_updateAnim(next);
}

extern "C" {

/* The constructor and the destructor stand twice in the executable, as those of all classes. */
void RemoraObject_construct_base(RemoraObject *self, const Name *type, Model *owner)
{
    self->impl = new RemoraObjectImpl(*type, owner);
}

void RemoraObject_construct(RemoraObject *self, const Name *type, Model *owner)
{
    self->impl = new RemoraObjectImpl(*type, owner);
}

void RemoraObject_destruct_base(RemoraObject *self)
{
    delete self->impl;
}

void RemoraObject_destruct(RemoraObject *self)
{
    delete self->impl;
}

/* Returns the object itself. The next one will be deleted with it. */
RemoraObject *RemoraObject_setNext(RemoraObject *self, RemoraObject *next)
{
    RemoraObjectImpl_setNext(self->impl, next);
    return self;
}

RemoraObject *RemoraObject_getNext(RemoraObject *self) throw()
{
    return self->impl->next;
}

s32 RemoraObject_draw(RemoraObject *self, RenderContext *context, bool usesDrawScale)
{
    return RemoraObjectImpl_draw(self->impl, context, usesDrawScale);
}

void RemoraObject_updateAnim(RemoraObject *self) throw()
{
    self->impl->updateAnim();
}

/* A hidden one still works out its nodes. */
void RemoraObject_show(RemoraObject *self, s32 shown)
{
    (u8 &)self->impl->shown = shown;
}

const Name *RemoraObject_getName(RemoraObject *self) throw()
{
    return &self->impl->name;
}

}

/* ---- Lists: std::vector as the compiler's library writes it ---- */

template <class T>
class Iterator {
protected:
    T *current;
public:
    Iterator() : current(0) {}
    explicit Iterator(T *const &p) : current(p) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    T *operator->() const { return current; }
    Iterator &operator++() { ++current; return *this; }
    Iterator operator+(const int &count) const { return Iterator(current + count); }
};
template <class T, class U>
static inline bool operator!=(const Iterator<T> &a, const Iterator<U> &b) { return a.base() != b.base(); }
template <class T, class U>
static inline int operator-(const Iterator<T> &a, const Iterator<U> &b) { return a.base() - b.base(); }

/* The argument that a constructor of std::vector has by default; its copy takes a place on the stack. */
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};

/* Says that the elements have a constructor for copies. */
struct CopyTag {};

template <class T>
struct List {
    T *first, *last, *limit;

    explicit List(const Allocator & = Allocator()) : first(0), last(0), limit(0) {}
    Iterator<T> begin() { return Iterator<T>(first); }
    Iterator<T> end() { return Iterator<T>(last); }
    Iterator<const T> begin() const { return Iterator<const T>(first); }
    Iterator<const T> end() const { return Iterator<const T>(last); }
    u32 size() const { return u32(end() - begin()); }
    T &at(u32 i) { return first[i]; }
    u32 count() const { return u32(last - first); }     /* the same, for functions that match only without the iterators */
    T &operator[](u32 i) { return *(begin() + i); }
};

template <class T>
static inline bool hasEntries(const List<T> *list)
{
    bool result = false;
    if (list)
        result = list->last - list->first != 0;
    return result;
}

/* ---- ModelOverrides ---- */

/* The first 16 letters count. */
static inline bool isEmpty(const Name &name) { return sameNameAsm2(name.lo, 0); }

struct ElementRef {
    Vector *vector;
    s32 index;
};

static inline f32 getElement(Ints v, s32 index)
{
    u128 t;
    /* matching device: the shift by a number of bytes has no builtin; the waiting instructions are part of it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(v));
    f32 x;
    /* matching device: a move from an integer to a float register that keeps the lower word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(t));
    return x;
}

/* A texture in the data of the graphics library. */
struct TextureRef {
    u8 unknown_00[0x1C];
    s32 number;                 /* 0x1C: in the texture database */
};

/* A part of a shape that is drawn on its own. */
struct ShapePart {
    u8 unknown_00[4];
    s16 shape;                  /* 0x04: the number of the shape to which it belongs */
    u8 unknown_06[2];
    u8 enabled;                 /* 0x08 */
};

/* A material, or a group of shape parts, in the data of the graphics library. */
struct MaterialRef {
    struct Head {
        u8 unknown_00[0xC];
        u8 changed;             /* 0x0C: probably: the packets of the material have to be made anew */
    } *head;
    u8 unknown_04[0xC];
};

/* A texture that is exchanged for another one. */
struct TextureSwap {
    Name material;              /* 0x00: only in this material; empty: in the first one that has the texture */
    s32 texture;                /* 0x20: the number of the texture */
    s32 other;                  /* 0x24: and of the one that is drawn instead */
    TextureRef *target;         /* 0x28: the place in the shared data; 0 while nothing is changed */
    s32 level;                  /* 0x2C: from this level of detail on */
    bool disabled;              /* 0x30: never set here */
};                              /* 0x40 */

/* A layer of a material whose texture is moved or turned. */
struct LayerChange {
    struct Values { f32 x, y, z, w; } __attribute__((aligned(16)));

    Name material;              /* 0x00 */
    u32 layer;                  /* 0x20 */
    void *target;               /* 0x24: the layer in the shared data; 0 while nothing is changed */
    s32 original;               /* 0x28: what stood there before */
    Values values;              /* 0x30: the offset, or the angles in radians */

    LayerChange() {}
    LayerChange(const LayerChange &other)
        : material(other.material), layer(other.layer), target(other.target), original(other.original), values(other.values) {}
};                              /* 0x40 */

struct HiddenShape {
    Name shape;                 /* 0x00 */
    ShapePart *part;            /* 0x20: the last part that was switched off */

    HiddenShape() {}
    HiddenShape(const HiddenShape &other) : shape(other.shape), part(other.part) {}
};                              /* 0x30 */

struct Billboard {
    Name node;                  /* 0x00 */
    s32 mode;                   /* 0x20: ModelBillboard */
    s32 number;                 /* 0x24: of the node; -1: not yet looked up */

    Billboard() {}
    Billboard(const Billboard &other) : node(other.node), mode(other.mode), number(other.number) {}
};                              /* 0x30 */

/* The lists are 0 until they are needed. */
struct ModelOverridesImpl {
    bool hasTint;               /* 0x00 */
    f32 tintShare;              /* 0x04 */
    bool hasFog;                /* 0x08 */
    f32 fogDensity;             /* 0x0C */
    bool hasContext;            /* 0x10 */
    s32 context;                /* 0x14: index in renderContexts */
    Vector tintColor;           /* 0x20 */
    Vector fogColor;            /* 0x30 */
    List<TextureSwap> *textures;        /* 0x40 */
    List<LayerChange> *offsets;         /* 0x44 */
    List<LayerChange> *rotations;       /* 0x48 */
    List<HiddenShape> *hiddenShapes;    /* 0x4C */
    List<Billboard> *billboards;        /* 0x50 */
};                              /* 0x60 */

extern "C" {
/* The materials of a model: how many, one by number, whether there is one with this name, and that one. */
u32 I3dRoot_getMaterialCount(I3dModelData::Tables *tables);
MaterialRef *I3dRoot_getMaterial(I3dModelData::Tables *tables, u32 index);
s32 I3dRoot_hasMaterial(I3dModelData::Tables *tables, const Name *name);
MaterialRef *I3dRoot_findMaterial(I3dModelData::Tables *tables, const Name *name);
/* The number of the shape with this name, -1 if there is none; the groups of shape parts. */
s32 I3dRoot_findShapeIndex(I3dModelData::Tables *tables, const Name *name);
u32 I3dRoot_getNodeCount(I3dModelData::Tables *tables);
MaterialRef *I3dRoot_getNode(I3dModelData::Tables *tables, u32 index);
/* The layers of a material, and the parts of a group. */
u32 I3dMaterial_getLayerCount(MaterialRef *material);
void **I3dMaterial_getLayer(MaterialRef *material, u32 layer);
u32 I3dModelNode_getPartCount(MaterialRef *group);
ShapePart **I3dModelNode_getPart(MaterialRef *group, u32 index);
/* The offset and the rotation of the texture in a layer: get (0: the layer has none) and set. */
s32 I3dLayer_getTextureOffset(void *layer);
s32 I3dLayer_getTextureRotation(void *layer);
s32 I3dLayer_setTextureOffset(void *layer, const void *offset);
s32 I3dLayer_setTextureRotation(void *layer, const void *rotation);
/* To be called when parts were switched on or off. */
s32 I3dModelData_renewChangedMaterials(I3dModelData *data);
const Matrix *I3dPreparedCamera_getViewToWorld(RenderView *view);                  /* RenderView::camera, the matrix of the camera in the world */
TextureDatabase *getTexDb();
s32 TexDb_find(TextureDatabase *self, const Name *texture);  /* the number of a texture, -1 if there is none */

/* Functions of the lists; they stand at the end of the file. */
void TextureSwap_construct_copy(TextureSwap *self, const TextureSwap *other);
void TextureSwapVector_insert(List<TextureSwap> *self, TextureSwap *position, const TextureSwap &value);   /* insert, with new memory */
void TextureOffsetVector_pushBack(List<LayerChange> *self, const LayerChange &value);
void TextureRotationVector_pushBack(List<LayerChange> *self, const LayerChange &value);
Iterator<HiddenShape> HiddenShapeVector_erase(List<HiddenShape> *self, Iterator<HiddenShape> position);
void HiddenShapeVector_pushBack(List<HiddenShape> *self, const HiddenShape &value);
void BillboardVector_pushBack(List<Billboard> *self, const Billboard &value);
void TextureSwapVector_free(List<TextureSwap> *self);
void TextureSwap_destructRange(TextureSwap *first, TextureSwap *last, s32);
void TextureOffsetVector_destruct(List<LayerChange> *self);
void TextureRotationVector_destruct(List<LayerChange> *self);
void HiddenShapeVector_destruct(List<HiddenShape> *self);
void BillboardVector_destruct(List<Billboard> *self);
void ModelOverridesImpl_setTextureOffset(ModelOverridesImpl *self, const Name &material, s32 layer, Floats offset);
void ModelOverridesImpl_setTextureRotation(ModelOverridesImpl *self, const Name &material, s32 layer, Floats angles);
void ModelOverridesImpl_showShape(ModelOverridesImpl *self, const Name &shape, u8 shown);
void ModelOverridesImpl_setBillboard(ModelOverridesImpl *self, const Name &node, s32 mode);

}

static inline void pushBack(List<TextureSwap> *list, const TextureSwap &swap)
{
    if (list->last != list->limit) {
        if (list->last)
            TextureSwap_construct_copy(list->last, &swap);
        ++list->last;
    } else {
        TextureSwapVector_insert(list, list->last, swap);
    }
}

extern "C" {

/*
 * Writes the changes into the data that all models of the type share. What was not found stays as it is. ModelOverridesImpl_restore
 * has to be called after the drawing.
 */
void ModelOverridesImpl_apply(ModelOverridesImpl *self, I3dModelData *data, s32 level)
{
    I3dModelData::Tables *tables = &data->tables;
    u32 count = I3dRoot_getMaterialCount(tables);
    if (self->textures) {
        for (u32 i = 0; i < self->textures->size(); i++) {
            TextureSwap &swap = (*self->textures)[i];
            if (level < swap.level)
                continue;
            if (swap.disabled)
                continue;
            if (!swap.target) {
                for (u32 m = 0; m < count; m++) {
                    MaterialRef *material;
                    if (!isEmpty(swap.material)) {
                        if (!I3dRoot_hasMaterial(tables, &swap.material))
                            break;
                        material = I3dRoot_findMaterial(tables, &swap.material);
                        m = count;
                    } else {
                        material = I3dRoot_getMaterial(tables, m);
                    }
                    u32 layers = I3dMaterial_getLayerCount(material);
                    for (u32 k = 0; k < layers; k++) {
                        TextureRef *texture = *(TextureRef **)I3dMaterial_getLayer(material, k);
                        if (texture->number == swap.texture) {
                            swap.target = texture;
                            material->head->changed = 1;
                            break;
                        }
                    }
                    if (swap.target)
                        break;
                }
            }
            if (swap.target)
                swap.target->number = swap.other;
        }
    }
    if (self->offsets) {
        for (u32 i = 0; i < self->offsets->size();) {
            LayerChange &change = (*self->offsets)[i++];
            if (!change.target) {
                if (I3dRoot_hasMaterial(tables, &change.material)) {
                    MaterialRef *material = I3dRoot_findMaterial(tables, &change.material);
                    if (change.layer < I3dMaterial_getLayerCount(material)) {
                        void *layer = I3dMaterial_getLayer(material, change.layer);
                        change.original = I3dLayer_getTextureOffset(layer);
                        if (change.original) {
                            change.target = layer;
                            material->head->changed = 1;
                        }
                    }
                }
            }
            if (change.target)
                I3dLayer_setTextureOffset(change.target, &change.values);
        }
    }
    if (self->rotations) {
        for (u32 i = 0; i < self->rotations->size();) {
            LayerChange &change = (*self->rotations)[i++];
            if (!change.target) {
                if (I3dRoot_hasMaterial(tables, &change.material)) {
                    MaterialRef *material = I3dRoot_findMaterial(tables, &change.material);
                    if (change.layer < I3dMaterial_getLayerCount(material)) {
                        void *layer = I3dMaterial_getLayer(material, change.layer);
                        change.original = I3dLayer_getTextureRotation(layer);
                        if (change.original) {
                            change.target = layer;
                            material->head->changed = 1;
                        }
                    }
                }
            }
            if (change.target)
                I3dLayer_setTextureRotation(change.target, &change.values);
        }
    }
    if (self->hiddenShapes) {
        for (u32 i = 0; i < self->hiddenShapes->size(); i++) {
            HiddenShape &hidden = (*self->hiddenShapes)[i];
            s32 shape = I3dRoot_findShapeIndex(tables, &hidden.shape);
            if (shape >= 0) {
                u32 groups = I3dRoot_getNodeCount(tables);
                for (u32 g = 0; g < groups; g++) {
                    MaterialRef *group = I3dRoot_getNode(tables, g);
                    u32 parts = I3dModelNode_getPartCount(group);
                    for (u32 k = 0; k < parts; k++) {
                        ShapePart *part = *I3dModelNode_getPart(group, k);
                        if (part->shape == shape) {
                            part->enabled = 0;
                            hidden.part = part;
                        }
                    }
                }
            }
        }
    }
    I3dModelData_renewChangedMaterials(data);
}

/* Puts back what ModelOverridesImpl_apply changed. Of a hidden shape with several parts only the last one is switched on again. */
void ModelOverridesImpl_restore(ModelOverridesImpl *self, I3dModelData *data)
{
    if (self->textures) {
        for (u32 i = 0; i < self->textures->size();) {
            TextureSwap &swap = (*self->textures)[i++];
            if (swap.target) {
                swap.target->number = swap.texture;
                swap.target = 0;
            }
        }
    }
    if (self->offsets) {
        for (u32 i = 0; i < self->offsets->size();) {
            LayerChange &change = (*self->offsets)[i++];
            if (change.target) {
                I3dLayer_setTextureOffset(change.target, (const void *)change.original);
                change.target = 0;
            }
        }
    }
    if (self->rotations) {
        for (u32 i = 0; i < self->rotations->size();) {
            LayerChange &change = (*self->rotations)[i++];
            if (change.target) {
                I3dLayer_setTextureRotation(change.target, (const void *)change.original);
                change.target = 0;
            }
        }
    }
    if (self->hiddenShapes) {
        for (u32 i = 0; i < self->hiddenShapes->size(); i++) {
            HiddenShape &hidden = (*self->hiddenShapes)[i];
            if (hidden.part)
                hidden.part->enabled = 1;
        }
        I3dModelData_renewChangedMaterials(data);
    }
}

/* material: empty for all of them. */
u8 ModelOverridesImpl_replaceTexture(ModelOverridesImpl *self, s32 texture, s32 other, const Name &material, s32 level)
{
    if (!self->textures)
        self->textures = new List<TextureSwap>;
    TextureSwap swap;
    /* matching device: the order of these assignments. */
    swap.other = other;
    swap.disabled = false;
    swap.material = material;
    swap.level = level;
    swap.texture = texture;
    swap.target = 0;
    for (Iterator<TextureSwap> it = self->textures->begin(); it != self->textures->end(); ++it) {
        if (it->texture == texture && it->material == material) {
            *it = swap;
            return 1;
        }
    }
    pushBack(self->textures, swap);
    return 1;
}

/* matching device: Fog with numbers of its own instead of a vector. */
struct FogNumbers {
    f32 red, green, blue, unknown_0C;
    s32 nearest;
    f32 nearestDensity, farthest, farthestDensity;
};

/* A fog that is as dense everywhere. */
void ModelOverridesImpl_getFog(ModelOverridesImpl *self, FogData *data)
{
    Ints color = (Ints)self->fogColor.quad;
    FogNumbers *out = (FogNumbers *)data;
    /* matching device: three references that are never read. */
    ElementRef r = {&self->fogColor, 0};
    ElementRef g = {&self->fogColor, 1};
    ElementRef b = {&self->fogColor, 2};
    out->nearest = 0;
    out->red = getElement(color, 0);
    out->green = getElement(color, 1);
    out->blue = getElement(color, 2);
    out->nearestDensity = self->fogDensity;
    out->farthest = 100000000.0f;
    out->farthestDensity = self->fogDensity;
}

}

/* ModelOverridesImpl_turnBillboards: see remora_object/ModelOverridesImpl_turnBillboards.cpp. */

/* ---- The handle ModelOverrides ---- */

/* The default for a material: all of them. */
struct EmptyName : Name {
    EmptyName() { lo = 0; hi = 0; }
};

/* matching device: reads the pointer before the empty name is written. */
union ImplPointer {
    ModelOverridesImpl *impl;
    u128 quad;
};
static inline ModelOverridesImpl *implOf(ModelOverrides *self) { return ((ImplPointer &)self->impl).impl; }

/* What 0x40 bytes of a list are for the function that empties it. */
struct ListEntry {
    s32 words[16];
};
static inline void destroy(ListEntry *) {}

template <class T>
static inline __attribute__((always_inline)) T *copyEntries(T *first, T *last, T *out)
{
    for (s32 count = last - first; count > 0; --count) {
        *out = *first;
        ++first;
        ++out;
    }
    return out;
}

static inline __attribute__((always_inline)) void destroyEntries(Iterator<ListEntry> first, Iterator<ListEntry> last, s32)
{
    for (; first != last; ++first)
        destroy(&*first);
}
static inline __attribute__((always_inline)) void destroyEntries(Iterator<ListEntry> first, Iterator<ListEntry> last)
{
    destroyEntries(first, last, 0);
}

/* matching device: always_inline here and below, because there are three uses.
 * std::vector::erase from first to last: moves what is behind them. */
static inline __attribute__((always_inline)) Iterator<ListEntry> eraseEntries(List<ListEntry> *list, Iterator<ListEntry> first, Iterator<ListEntry> last)
{
    Iterator<ListEntry> end(copyEntries(last.base(), list->end().base(), first.base()));
    destroyEntries(end, list->end());
    list->last = list->last - (last - first);
    return first;
}

/* The memory stays. */
static inline __attribute__((always_inline)) void clearList(List<ListEntry> *list) { eraseEntries(list, list->begin(), list->end()); }

extern "C" {
void ModelOverridesImpl_turnBillboards(ModelOverridesImpl *self, Animator *animator, RenderContext *context);
/* A list of names in the model file (I3dPoseData, 0x18 and 0x2C). */
s32 I3dModelData_getNameCount(I3dModelData *data);
const char *I3dModelData_getName(I3dModelData *data, s32 index);
}

extern "C" {

void ModelOverrides_getFog(ModelOverrides *self, FogData *out)
{
    ModelOverridesImpl_getFog(self->impl, out);
}

/* ModelOverrides_construct_base: see remora_object/ModelOverrides_construct_base.c. */

/* ModelOverrides_construct: see remora_object/ModelOverrides_construct.c. */

/* ModelOverrides_destruct_base: see remora_object/o2/ModelOverrides_destruct_base.c. */

void ModelOverrides_destruct(ModelOverrides *self)
{
    ModelOverridesImpl *impl = self->impl;
    if (impl) {
        List<TextureSwap> *textures = impl->textures;
        if (textures) {
            TextureSwap *first = textures->first, *last = textures->last;
            TextureSwap_destructRange(first, last, 0);
            TextureSwapVector_free(textures);
            operator delete(textures);
        }
        List<LayerChange> *offsets = impl->offsets;
        if (offsets) {
            TextureOffsetVector_destruct(offsets);
            operator delete(offsets);
        }
        List<LayerChange> *rotations = impl->rotations;
        if (rotations) {
            TextureRotationVector_destruct(rotations);
            operator delete(rotations);
        }
        List<HiddenShape> *hiddenShapes = impl->hiddenShapes;
        if (hiddenShapes) {
            HiddenShapeVector_destruct(hiddenShapes);
            operator delete(hiddenShapes);
        }
        List<Billboard> *billboards = impl->billboards;
        if (billboards) {
            BillboardVector_destruct(billboards);
            operator delete(billboards);
        }
        operator delete(impl);
    }
}

/* Makes the overrides if the model has none yet. */
ModelOverrides *Model_getOverrides(Model *self)
{
    if (!self->overrides) {
        ModelOverrides *made = (ModelOverrides *)operator new(sizeof(ModelOverrides));
        ModelOverrides_construct(made);
        self->overrides = made;
    }
    return self->overrides;
}

/* 0 if the model has none. */
ModelOverrides *Model_findOverrides(Model *self)
{
    return self->overrides;
}

void ModelOverrides_setTint(ModelOverrides *self, u128 color, f32 share)
{
    ModelOverridesImpl *impl = self->impl;
    impl->tintColor.quad = color;
    impl->tintShare = share;
    impl->hasTint = true;
}

void ModelOverrides_setTintColor(ModelOverrides *self, u128 color)
{
    self->impl->tintColor.quad = color;
}

void ModelOverrides_setTintShare(ModelOverrides *self, f32 share)
{
    self->impl->tintShare = share;
}

void ModelOverrides_enableTint(ModelOverrides *self, s32 enabled)
{
    (u8 &)self->impl->hasTint = enabled;
}

s32 ModelOverrides_hasTint(ModelOverrides *self)
{
    return self->impl->hasTint;
}

/* ModelOverrides_mixTint: see remora_object/ModelOverrides_mixTint.c. */

void ModelOverrides_setFog(ModelOverrides *self, u128 color, f32 density)
{
    ModelOverridesImpl *impl = self->impl;
    impl->fogColor.quad = color;
    impl->fogDensity = density;
    impl->hasFog = true;
}

void ModelOverrides_setFogColor(ModelOverrides *self, u128 color)
{
    self->impl->fogColor.quad = color;
}

void ModelOverrides_setFogDensity(ModelOverrides *self, f32 density)
{
    self->impl->fogDensity = density;
}

void ModelOverrides_enableFog(ModelOverrides *self, s32 enabled)
{
    (u8 &)self->impl->hasFog = enabled;
}

s32 ModelOverrides_hasFog(ModelOverrides *self)
{
    return self->impl->hasFog;
}

/* In all materials. level: from this level of detail on. */
u8 ModelOverrides_replaceTexture(ModelOverrides *self, const Name *texture, const Name *other, s32 level)
{
    TextureDatabase *database = getTexDb();
    s32 number = TexDb_find(database, texture);
    s32 otherNumber = TexDb_find(database, other);
    u8 done = 0;
    if ((number | otherNumber) >= 0)
        done = ModelOverridesImpl_replaceTexture(implOf(self), number, otherNumber, EmptyName(), level);
    return done;
}

u8 ModelOverrides_replaceTextureIn(ModelOverrides *self, const Name *texture, const Name *other, const Name *material, s32 level)
{
    TextureDatabase *database = getTexDb();
    s32 number = TexDb_find(database, texture);
    s32 otherNumber = TexDb_find(database, other);
    u8 done = 0;
    if ((number | otherNumber) >= 0)
        done = ModelOverridesImpl_replaceTexture(self->impl, number, otherNumber, *material, level);
    return done;
}

u8 ModelOverrides_replaceTextureNumber(ModelOverrides *self, s32 texture, s32 other, s32 level)
{
    return ModelOverridesImpl_replaceTexture(implOf(self), texture, other, EmptyName(), level);
}

u8 ModelOverrides_replaceTextureNumberIn(ModelOverrides *self, s32 texture, s32 other, const Name *material, s32 level)
{
    return ModelOverridesImpl_replaceTexture(self->impl, texture, other, *material, level);
}

void ModelOverrides_restoreTextures(ModelOverrides *self)
{
    List<TextureSwap> *list = self->impl->textures;
    if (list)
        clearList((List<ListEntry> *)list);
}

bool ModelOverrides_hasTextures(ModelOverrides *self)
{
    return hasEntries(self->impl->textures);
}

void ModelOverrides_setTextureOffset(ModelOverrides *self, const Name *material, s32 layer, u128 offset)
{
    ModelOverridesImpl_setTextureOffset(self->impl, *material, layer, (Floats)offset);
}

bool ModelOverrides_hasTextureOffsets(ModelOverrides *self)
{
    return hasEntries(self->impl->offsets);
}

void ModelOverrides_clearTextureOffsets(ModelOverrides *self)
{
    List<LayerChange> *list = self->impl->offsets;
    if (list)
        clearList((List<ListEntry> *)list);
}

/* Whether something in the shared data has to be changed for the drawing. (A tint does not change it, but counts too.) */
s32 ModelOverrides_changesData(ModelOverrides *self)
{
    ModelOverridesImpl *impl = self->impl;
    s32 result = 0;
    if (hasEntries(impl->offsets) || hasEntries(impl->textures) || impl->hasTint || hasEntries(impl->rotations) ||
        hasEntries(impl->hiddenShapes))
        result = 1;
    return (u8)result;
}

/* Always returns 0; nobody calls it, so its purpose is lost. */
/* Nobody calls it. */
s32 ModelOverrides_returnZero()
{
    return 0;
}

void ModelOverrides_setTextureRotation(ModelOverrides *self, const Name *material, s32 layer, u128 angles)
{
    ModelOverridesImpl_setTextureRotation(self->impl, *material, layer, (Floats)angles);
}

bool ModelOverrides_hasTextureRotations(ModelOverrides *self)
{
    return hasEntries(self->impl->rotations);
}

void ModelOverrides_clearTextureRotations(ModelOverrides *self)
{
    List<LayerChange> *list = self->impl->rotations;
    if (list)
        clearList((List<ListEntry> *)list);
}

void ModelOverrides_apply(ModelOverrides *self, I3dModelData *data, s32 level)
{
    ModelOverridesImpl_apply(self->impl, data, level);
}

void ModelOverrides_restore(ModelOverrides *self, I3dModelData *data)
{
    ModelOverridesImpl_restore(self->impl, data);
}

void ModelOverrides_showShape(ModelOverrides *self, const Name *shape, u8 shown)
{
    ModelOverridesImpl_showShape(self->impl, *shape, shown);
}

void ModelOverrides_setBillboard(ModelOverrides *self, const Name *node, s32 mode)
{
    ModelOverridesImpl_setBillboard(self->impl, *node, mode);
}

bool ModelOverrides_hasBillboards(ModelOverrides *self)
{
    return hasEntries(self->impl->billboards);
}

void ModelOverrides_turnBillboards(ModelOverrides *self, Animator *animator, RenderContext *context)
{
    ModelOverridesImpl_turnBillboards(self->impl, animator, context);
}

void ModelOverrides_setContext(ModelOverrides *self, s32 context)
{
    ModelOverridesImpl *impl = self->impl;
    (u8 &)impl->hasContext = true;
    impl->context = context;
}

s32 ModelOverrides_hasContext(ModelOverrides *self)
{
    return self->impl->hasContext;
}

s32 ModelOverrides_getContext(ModelOverrides *self)
{
    return self->impl->context;
}

void ModelOverrides_clearContext(ModelOverrides *self)
{
    self->impl->hasContext = false;
}

/* ---- The same functions for a Model. Those that set something make the overrides; those that ask do not. ---- */

void Model_setTint(Model *self, u128 color, f32 share)
{
    ModelOverrides_setTint(Model_getOverrides(self), color, share);
}

void Model_setTintColor(Model *self, u128 color)
{
    ModelOverrides_setTintColor(Model_getOverrides(self), color);
}

void Model_setTintShare(Model *self, f32 share)
{
    ModelOverrides_setTintShare(Model_getOverrides(self), share);
}

void Model_enableTint(Model *self, u8 enabled)
{
    ModelOverrides_enableTint(Model_getOverrides(self), enabled);
}

s32 Model_hasTint(Model *self)
{
    s32 result = 0;
    if (self->overrides)
        result = ModelOverrides_hasTint(self->overrides);
    return result;
}

u8 Model_replaceTexture(Model *self, const Name *texture, const Name *other)
{
    return ModelOverrides_replaceTexture(Model_getOverrides(self), texture, other, 0);
}

u8 Model_replaceTextureFrom(Model *self, const Name *texture, const Name *other, s32 level)
{
    return ModelOverrides_replaceTexture(Model_getOverrides(self), texture, other, level);
}

u8 Model_replaceTextureIn(Model *self, const Name *texture, const Name *other, const Name *material, s32 level)
{
    return ModelOverrides_replaceTextureIn(Model_getOverrides(self), texture, other, material, level);
}

u8 Model_replaceTextureNumber(Model *self, s32 texture, s32 other)
{
    return ModelOverrides_replaceTextureNumber(Model_getOverrides(self), texture, other, 0);
}

u8 Model_replaceTextureNumberFrom(Model *self, s32 texture, s32 other, s32 level)
{
    return ModelOverrides_replaceTextureNumber(Model_getOverrides(self), texture, other, level);
}

u8 Model_replaceTextureNumberIn(Model *self, s32 texture, s32 other, const Name *material, s32 level)
{
    return ModelOverrides_replaceTextureNumberIn(Model_getOverrides(self), texture, other, material, level);
}

void Model_restoreTextures(Model *self)
{
    ModelOverrides_restoreTextures(Model_getOverrides(self));
}

void Model_setTextureOffset(Model *self, const Name *material, s32 layer, u128 offset)
{
    ModelOverrides_setTextureOffset(Model_getOverrides(self), material, layer, offset);
}

s32 Model_hasTextureOffsets(Model *self)
{
    s32 result = 0;
    if (self->overrides)
        result = ModelOverrides_hasTextureOffsets(self->overrides);
    return result;
}

void Model_clearTextureOffsets(Model *self)
{
    ModelOverrides_clearTextureOffsets(Model_getOverrides(self));
}

void Model_setTextureRotation(Model *self, const Name *material, s32 layer, u128 angles)
{
    ModelOverrides_setTextureRotation(Model_getOverrides(self), material, layer, angles);
}

s32 Model_hasTextureRotations(Model *self)
{
    s32 result = 0;
    if (self->overrides)
        result = ModelOverrides_hasTextureRotations(self->overrides);
    return result;
}

void Model_clearTextureRotations(Model *self)
{
    ModelOverrides_clearTextureRotations(Model_getOverrides(self));
}

void Model_setFog(Model *self, u128 color, f32 density)
{
    ModelOverrides_setFog(Model_getOverrides(self), color, density);
}

void Model_setFogColor(Model *self, u128 color)
{
    ModelOverrides_setFogColor(Model_getOverrides(self), color);
}

void Model_setFogDensity(Model *self, f32 density)
{
    ModelOverrides_setFogDensity(Model_getOverrides(self), density);
}

void Model_enableFog(Model *self, u8 enabled)
{
    ModelOverrides_enableFog(Model_getOverrides(self), enabled);
}

s32 Model_hasFogOfItsOwn(Model *self)
{
    s32 result = 0;
    if (self->overrides)
        result = ModelOverrides_hasFog(self->overrides);
    return result;
}

void Model_showShape(Model *self, const Name *shape, u8 shown)
{
    ModelOverrides_showShape(Model_getOverrides(self), shape, shown);
}

void Model_setBillboard(Model *self, const Name *node, s32 mode)
{
    ModelOverrides_setBillboard(Model_getOverrides(self), node, mode);
}

s32 Model_hasBillboards(Model *self)
{
    s32 result = 0;
    if (self->overrides)
        result = ModelOverrides_hasBillboards(self->overrides);
    return result;
}

s32 Model_createSimulations(Model *self)
{
    s32 made = 0;
    s32 count = self->animator->nodeSet.count;
    for (s32 i = 0; i < count; i++) {
        if (AnimSim_create(self->animator, (const char *)&Animator_getNode(self->animator, i)->name))
            made++;
    }
    return made;
}

void Model_setContext(Model *self, s32 context)
{
    ModelOverrides_setContext(Model_getOverrides(self), context);
}

s32 Model_hasContext(Model *self)
{
    s32 result = 0;
    if (self->overrides)
        result = ModelOverrides_hasContext(self->overrides);
    return result;
}

/* Only after Model_hasContext: the model must have overrides. */
s32 Model_getContext(Model *self)
{
    return ModelOverrides_getContext(self->overrides);
}

void Model_clearContext(Model *self)
{
    ModelOverrides_clearContext(Model_getOverrides(self));
}

/* Model_getDrawMatrix: see remora_object/Model_getDrawMatrix.cpp. */

s32 Model_createBillboards(Model *self)
{
    s32 made = 0;
    s32 count = self->animator->nodeSet.count;
    for (s32 i = 0; i < count; i++) {
        const Name *node = &Animator_getNode(self->animator, i)->name;
        const char *text = (const char *)node;
        if (*text == 'p') {
            if (strncmp(text, "prg_billXYZ_", 12) == 0) {
                Model_setBillboard(self, node, BILLBOARD_FULL);
                ++made;
            } else if (strncmp(text, "prg_billY_", 10) == 0) {
                Model_setBillboard(self, node, BILLBOARD_UPRIGHT);
                ++made;
            }
        }
    }
    return made;
}

/* The first one of this type, 0 if there is none. */
RemoraObject *Model_findAttached(Model *self, const Name *type)
{
    RemoraObject *remora = self->attached;
    while (remora) {
        if (*RemoraObject_getName(remora) == *type)
            return remora;
        remora = RemoraObject_getNext(remora);
    }
    return 0;
}

/* Whether a name is in a list of names in the model file. Which names these are is unknown. Nobody calls the next four. */
s32 Model_hasListedName(Model *self, const char *name)
{
    if (self->format == MODEL_FORMAT_I3D) {
        s32 count = I3dModelData_getNameCount(self->levels->data);
        for (s32 i = 0; i < count; i++) {
            if (strcmp(I3dModelData_getName(self->levels->data, i), name) == 0)
                return 1;
        }
    }
    return 0;
}

/* How many names the list has for a level of detail. */
s32 Model_getListedNameCount(Model *self, s32 level)
{
    if (self->format != MODEL_FORMAT_I3D)
        return 0;
    I3dModel *model = self->levels;
    model += level;
    return I3dModelData_getNameCount(model->data);
}

/* Returns one name from the name list in the model file for a level of detail, or 0 for another file format; nobody
 * calls it. */
/* One of the names. */
const char *Model_getListedName(Model *self, s32 level, s32 index)
{
    if (self->format == MODEL_FORMAT_I3D) {
        I3dModel *model = self->levels;
        model += level;
        return I3dModelData_getName(model->data, index);
    }
    return 0;
}

/* Sets a number in each layer of each material: 2, or 0 if mode is 0. What it does is unknown. */
void Model_setMaterialLayerModes(Model *self, u8 mode)
{
    I3dModelData::Tables *tables = &self->levels->data->tables;
    u32 count = I3dRoot_getMaterialCount(tables);
    for (u32 i = 0; i < count; i++) {
        MaterialRef *material = I3dRoot_getMaterial(tables, i);
        u32 layers = I3dMaterial_getLayerCount(material);
        for (u32 k = 0; k < layers; k++) {
            u8 **layer = (u8 **)I3dMaterial_getLayer(material, k);
            (*layer)[0x30] = (mode != 0) * 2;
            material->head->changed = 1;
        }
    }
}

}

/* ---- Occluders ---- */

/* The points in front of a plane: normal * point + (last element) > 0. */
struct Plane {
    s128 values;

    Plane(const Plane &other) : values(other.values) {}
};

/* The border between two points, as numbers of vertices. */
struct Edge {
    s16 from, to;

    Edge(s16 a, s16 b) : from(a), to(b) {}
};

struct OccluderFace {
    s16 vertices[4];            /* the fourth is negative in a triangle */
};

/* A ball and a box around something. */
struct Bounds {
    Vector ball;                /* the radius in the last element */
    Vector boxMin, boxMax;
};

/* What is hidden behind an occluder: all that is in front of each of these planes. */
struct OccluderOutline {
    List<Plane> planes;         /* 0x00: the faces that are turned to the eye, and one through the eye for each border edge */
    List<Edge> edges;           /* 0x0C: the border of these faces */
};

/* An occluder in the file. Behind it stand its vertices and then its faces, filled up to an even number. */
struct OccluderData {
    Name name;                  /* 0x00 */
    s32 vertexCount;            /* 0x20 */
    s32 faceCount;              /* 0x24 */
    s32 unknown_28[2];
    Vector boxMin, boxMax;      /* 0x30 */
    Vector vertices[1];         /* 0x50 */
};

/* A closed body with flat faces that hides what is behind it. */
struct Occluder {
    Name name;                  /* 0x00 */
    Bounds bounds;              /* 0x20 */
    List<Plane> planes;         /* 0x50: one for each face */
    const OccluderFace *faces;  /* 0x5C: this and the next one stand in the file */
    const Vector *vertices;     /* 0x60 */
    OccluderOutline *outline;   /* 0x64: 0 if the camera does not see the occluder */
    s32 vertexCount;            /* 0x68 */
    s32 faceCount;              /* 0x6C */
};                              /* 0x70 */

struct OccluderList {
    List<Occluder *> occluders; /* 0x00 */
    void *view;                 /* 0x0C: of the last update; SceneOccluders_isVisible also looks whether it sees the ball */
    Vector eye;                 /* 0x10: of the last update */
};                              /* 0x20 */

extern "C" void Occluder_destruct(Occluder *self) throw();
struct DeleteOccluder {
    void operator()(Occluder *occluder) const
    {
        if (occluder) {
            Occluder_destruct(occluder);
            operator delete(occluder);
        }
    }
};

extern "C" {
Plane Plane_construct(u128 a, u128 b, u128 c) throw();
void PlaneVector_reserve(List<Plane> *self, u32 count) throw();
void Occluder_construct(Occluder *self, const OccluderData *data);
void Occluder_update(Occluder *self, u128 eye);
void Occluder_clear(Occluder *self);
void Occluder_drawDebug(Occluder *self);
void OccluderList_load(OccluderList *self, const u8 *data);
void OccluderList_destruct(OccluderList *self);
void OccluderList_update(OccluderList *self, void *view, u128 eye);
bool OccluderList_isVisible(OccluderList *self, const Matrix *matrix, const Vector *sphere);
void OccluderList_drawDebug(OccluderList *self);
void PlaneVector_free(List<Plane> *self);
void Plane_destructRange(Plane *first, Plane *last, s32);
void EdgeVector_destruct(List<Edge> *self);
Iterator<Edge> EdgeVector_erase(List<Edge> *self, Iterator<Edge> position);
void EdgeVector_pushBack(List<Edge> *self, const Edge &value);
void OccluderVector_construct(List<Occluder *> *self, const void *allocator);
/* Deletes the occluders from first to last. */
DeleteOccluder occluders_deleteRange(Iterator<Occluder *> first, Iterator<Occluder *> last, DeleteOccluder remove) throw();
void OccluderArray_free(Occluder **memory, u32 count) throw();
/* Lines and triangles with a color for each corner */
void DbgDraw_addTriangle(DebugDraw *self, Ints a, Ints colorA, Ints b, Ints colorB, Ints c, Ints colorC, s32) throw();
void DbgDraw_addLine(DebugDraw *self, Ints a, Ints colorA, Ints b, Ints colorB) throw();
}

/* The destructor of the list of occluders and that of its base, which owns the memory. */
struct OccludersMemory : List<Occluder *> {
    void deallocate(Occluder **memory, u32 count) { OccluderArray_free(memory, count); }
    ~OccludersMemory() { deallocate(first, limit - first); }
};
struct OccludersOwner : OccludersMemory {
    ~OccludersOwner() { occluders_deleteRange(begin(), end(), DeleteOccluder()); }
};

/* matching device: names and boxes that are copied as bytes. */
struct NameText { char text[32]; } __attribute__((aligned(16)));
struct BoxPair { u128 min, max; };

extern "C" {
void *malloc_alloc_oom_malloc(u32 size);                              /* memory after malloc has failed: tries again or stops the game */
Plane *Plane_copyArray(const Plane *first, const Plane *last, Plane *out, s32);
void PlaneArray_free(Plane *memory, u32 count);
}

static inline void *allocate(u32 size)
{
    void *memory = malloc(size);
    if (!memory)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

static inline Ints makeInts(f32 x, f32 y, f32 z, f32 w)
{
    Ints xy, zw;
    /* matching device: packs two floats without a register of the other kind. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline Ints getVertex(Occluder *occluder, s32 i)
{
    return *(Ints *)((u8 *)occluder->vertices + (i << 4));
}

/* matching device: always_inline: the constructor that stands twice has this in both. */
static inline __attribute__((always_inline)) void readOccluder(Occluder *self, const OccluderData *data, Bounds *bounds)
{
    Bounds copy;
    (BoxPair &)copy.boxMin = (const BoxPair &)data->boxMin;
    (BoxPair &)self->bounds.boxMin = (BoxPair &)copy.boxMin;
    (NameText &)self->name = (const NameText &)data->name;
    self->planes.first = 0;
    self->planes.last = 0;
    self->planes.limit = 0;
    self->outline = 0;
    ModelBounds_updateSphere(bounds);
    self->vertexCount = data->vertexCount;
    self->faceCount = data->faceCount;
    self->vertices = data->vertices;
    self->faces = (const OccluderFace *)(self->vertices + self->vertexCount);
}

static inline __attribute__((always_inline)) void makePlanes(Occluder *self)
{
    for (s32 i = 0; i < self->faceCount; i++)
        self->planes.at(i) = Plane_construct(self->vertices[self->faces[i].vertices[0]].quad,
                                             self->vertices[self->faces[i].vertices[1]].quad,
                                             self->vertices[self->faces[i].vertices[2]].quad);
}

/* PlaneVector_reserve, in place. */
static inline __attribute__((always_inline)) void growPlanes(List<Plane> *self, Plane *from, Plane *to, u32 capacity)
{
    u32 count = to - from;
    Plane *memory = capacity != 0 ? (Plane *)allocate(capacity * sizeof(Plane)) : 0;
    Plane_copyArray(from, to, memory, 0);
    Plane_destructRange(self->first, self->last, 0);
    PlaneArray_free(self->first, self->limit - self->first);
    self->first = memory;
    self->last = memory + count;
    self->limit = memory + capacity;
}

extern "C" {

/* The vertices and faces stay in the file, which has to stay in memory. */
void Occluder_construct_base(Occluder *self, const OccluderData *data)
{
    Bounds *bounds = &self->bounds;
    BoundingBox_construct(&bounds->boxMin);
    List<Plane> *planes = &self->planes;
    readOccluder(self, data, bounds);
    if (u32(self->planes.limit - self->planes.first) < u32(self->faceCount))
        growPlanes(planes, self->planes.first, self->planes.last, self->faceCount);
    makePlanes(self);
}

void Occluder_construct(Occluder *self, const OccluderData *data)
{
    Bounds *bounds = &self->bounds;
    BoundingBox_construct(&bounds->boxMin);
    List<Plane> *planes = &self->planes;
    readOccluder(self, data, bounds);
    PlaneVector_reserve(planes, self->faceCount);
    makePlanes(self);
}

/* Hides nothing until the next update. */
void Occluder_clear(Occluder *self)
{
    OccluderOutline *outline = self->outline;
    if (outline) {
        EdgeVector_destruct(&outline->edges);
        Plane *first = outline->planes.first;
        Plane_destructRange(first, outline->planes.last, 0);
        PlaneVector_free(&outline->planes);
        operator delete(outline);
    }
    self->outline = 0;
}

/* For debugging: the faces in transparent blue, the border as the camera sees it in red. */
void Occluder_drawDebug(Occluder *self)
{
    const OccluderFace *face = self->faces;
    DebugDraw &draw = GetD_0072C6E0();
    Ints blue = makeInts(0.0f, 0.0f, 1.0f, 0.2f);
    for (s32 i = 0; i < self->faceCount; i++, face++) {
        DbgDraw_addTriangle(&draw, getVertex(self, face->vertices[0]), blue, getVertex(self, face->vertices[1]), blue,
                      getVertex(self, face->vertices[2]), blue, 1);
        if (face->vertices[3] >= 0)
            DbgDraw_addTriangle(&draw, getVertex(self, face->vertices[2]), blue, getVertex(self, face->vertices[3]), blue,
                          getVertex(self, face->vertices[0]), blue, 1);
    }
    OccluderOutline *outline = self->outline;
    if (outline) {
        List<Edge> &edges = outline->edges;
        Iterator<Edge> it;
        it = edges.begin();
        Ints red = makeInts(1.0f, 0.0f, 0.0f, 1.0f);
        for (; it != edges.end(); ++it)
            DbgDraw_addLine(&draw, getVertex(self, (*it).from), red, getVertex(self, (*it).to), red);
    }
}

void OccluderList_destruct_base(OccluderList *self)
{
    Iterator<Occluder *> first(self->occluders.first);
    occluders_deleteRange(first, self->occluders.end(), DeleteOccluder());
    Occluder **memory = self->occluders.first;
    if (self->occluders.limit - memory) {
        free(memory);
        /* matching device: keeps the call from becoming a jump. */
        asm("");
    }
}

void OccluderList_destruct(OccluderList *self)
{
    ((OccludersOwner *)self)->~OccludersOwner();
}

/* Works out for a camera what is hidden. An occluder that the camera does not see hides nothing. */
void OccluderList_update(OccluderList *self, void *view, u128 eye)
{
    Occluder **p = self->occluders.first;
    /* matching device: a second pointer to the same place, in the register of retail. */
    register Occluder **at asm("t5") = p;
    while (p != self->occluders.last) {
        Vector center = (*at)->bounds.ball;
        Vector depth;
        element(center, 3) = 1.0f;
        if (I3dPreparedCamera_testSphere((RenderView *)view, &center, (f32 *)&depth, element((*p)->bounds.ball, 3)) == 0) {
            /* matching device: keeps the two cases apart. */
            asm volatile("");
            ((void (*)(Occluder *, u128))Occluder_clear)(*p, eye);
        } else {
            Occluder_update(*p, eye);
        }
        ++p;
        at = p;
    }
    /* matching device: the view in the register of retail, and before the store of the vector. */
    register void *held asm("t4") = view;
    asm("" : "+r"(held));
    self->view = held;
    self->eye.quad = eye;
}

/* OccluderList_isVisible: see remora_object/OccluderList_isVisible.cpp. */

void OccluderList_drawDebug(OccluderList *self)
{
    List<Occluder *> &occluders = self->occluders;
    for (Iterator<Occluder *> it = occluders.begin(); it != occluders.end(); ++it)
        Occluder_drawDebug(*it);
}

/* The constructor and the destructor stand twice in the executable, as those of all classes. */
void SceneOccluders_construct_base(SceneOccluders *self)
{
    Allocator allocator;
    OccluderList *list = (OccluderList *)operator new(sizeof(OccluderList));
    self->impl = list;
    list->occluders.last = 0;
    list->occluders.limit = 0;
    list->occluders.first = 0;
}

void SceneOccluders_construct(SceneOccluders *self)
{
    u8 allocator[0x10];
    OccluderList *list = (OccluderList *)operator new(sizeof(OccluderList));
    OccluderVector_construct(&list->occluders, allocator);
    self->impl = list;
}

void SceneOccluders_destruct_base(SceneOccluders *self)
{
    OccluderList *list = self->impl;
    if (list) {
        OccluderList_destruct(list);
        operator delete(list);
    }
}

void SceneOccluders_destruct(SceneOccluders *self)
{
    OccluderList *list = self->impl;
    if (list) {
        OccluderList_destruct(list);
        operator delete(list);
    }
}

void SceneOccluders_load(SceneOccluders *self, const u8 *data)
{
    OccluderList_load(self->impl, data);
}

void SceneOccluders_update(SceneOccluders *self, void *view, u128 eye)
{
    OccluderList_update(self->impl, view, eye);
}

s32 SceneOccluders_isVisible(SceneOccluders *self, const Matrix *matrix, const Vector *sphere)
{
    return OccluderList_isVisible(self->impl, matrix, sphere);
}

/* Nobody calls it. */
void SceneOccluders_drawDebug(SceneOccluders *self)
{
    OccluderList_drawDebug(self->impl);
}

}

/* ---- A color as one number ---- */

/* matching device: the lower word of a packed value as an integer. */
static inline s32 getInt(Ints v)
{
    s32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}
/* matching device: the greater and the smaller one of two integers with one instruction for four of them. */
static inline s32 maxInt(s32 a, s32 b)
{
    Ints result;
    asm("pmaxw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return getInt(result);
}
static inline s32 minInt(s32 a, s32 b)
{
    Ints result;
    asm("pminw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return getInt(result);
}

static inline s32 toByte(f32 share) { return minInt(maxInt((s32)(u64)(share * 255.0f), 0), 255); }

extern "C" {

/* Red in the lowest byte, then green and blue. color: from 0 to 1. */
u64 packColor24(Ints color)
{
    u64 red = toByte(getX(color));
    u64 green = toByte(getX(__builtin_mips5900_prot3w(color)));
    u64 blue = toByte(getX((Ints)__builtin_mips5900_pcpyud((Longs)color, (Longs)(s128)0)));
    /* matching device: keeps the sign extension of blue apart from its shift. */
    asm("" : "+r"(blue));
    return red + (green << 8) + (blue << 16);
}

}

/* ---- What lies over the whole picture ---- */

struct Stage;

extern "C" {
extern f32 game_pictureRate;          /* frames for each second */

/* The wipes (screen/wipe): constructor, destructor, choosing one, removing all, stopping (empty), starting, drawing; the last
 * one moves it on and says whether it still runs. */
void SceneWipe_construct(u8 *wipe);
void SceneWipe_destruct(u8 *wipe);
void SceneWipe_setArea(u8 *wipe, s32 number);
void SceneWipe_clear(u8 *wipe);
void SceneWipe_stop(u8 *wipe);
void SceneWipe_start(u8 *wipe);
void SceneWipe_draw(u8 *wipe);
s32 SceneWipe_update(u8 *wipe);
s32 *findArea(s32 stage);
s32 screen_isPictureDropped();
/* The movie or picture of the screen behind the spiral: unknown. */
s32 screen_setCopyOff(s32);
s32 screen_setMixByAlpha(s32, f32 frames);
void screen_setShare(s64);

void ScreenFade_drawBars(ScreenFadeValue *self);
void ScreenFade_drawCover(s32 *color);
void ScreenFade_drawSpiral(ScreenFadeValue *self);
void ScreenFade_construct(ScreenFade *self);
void ScreenFade_advance(ScreenFade *self);
s32 ScreenFadeValue_advanceSpiral(ScreenFadeValue *self);

void screenFade_create()
{
    ScreenFade *fade = (ScreenFade *)operator new(sizeof(ScreenFade));
    ScreenFade_construct(fade);
    screenFade = fade;
}

void screenFade_delete()
{
    ScreenFade **variable = &screenFade;
    ScreenFade *fade = screenFade;
    if (fade) {
        SceneWipe_destruct(&fade->wipe);
        operator delete(fade);
    }
    *variable = 0;
}

/* Chooses the wipe that belongs to a stage. */
void screenFade_prepareWipe(s32 stage)
{
    s32 *data = findArea(stage);
    SceneWipe_setArea(&screenFade->wipe, data[26]);
}

/* Also removes the wipe. */
void screenFade_removeBars()
{
    SceneWipe_clear(&screenFade->wipe);
    screenFade->bars.value = 0.0f;
    screenFade->bars.step = 0.0f;
}

void screenFade_draw()
{
#ifndef VERSION_SCPS_15096
    if (!screenFade)
        return;
#endif
    if (screen_isPictureDropped())
        return;
    ScreenFade *fade = screenFade;
    ScreenFade_drawBars(&fade->bars);
    ScreenFade_drawCover(&fade->red);
    SceneWipe_draw(&fade->wipe);
    ScreenFade_drawSpiral(&fade->spiral);
}

void screenFade_update()
{
#ifndef VERSION_SCPS_15096
    if (!screenFade)
        return;
#endif
    ScreenFade_advance(screenFade);
}

s32 screenFade_isBusy()
{
    return screenFade->busy != 0;
}

void screenFade_showBars(u8 atOnce)
{
    ScreenFade *fade = screenFade;
    if (atOnce) {
        fade->bars.step = 0.0f;
        fade->bars.value = 1.0f;
    } else {
        fade->bars.step = game_pictureTime + game_pictureTime;
    }
    screenFade->busy = 2;
}

void screenFade_hideBars()
{
    screenFade->busy = 2;
    screenFade->bars.step = game_pictureTime * -2.0f;
}

void screenFade_toBlack(f32 seconds)
{
    ScreenFade *fade = screenFade;
    fade->red = 0;
    fade->green = 0;
    fade->blue = 0;
    if (seconds != 0.0f) {
        fade->cover.value = 0.0f;
        fade->cover.step = 1.0f / (seconds * game_pictureRate);
    } else {
        fade->cover.step = 0.0f;
        fade->cover.value = 1.0f;
    }
    fade = screenFade;
    asByte(fade->isWhite) = false;
    fade->busy = 2;
}

void screenFade_fromBlack(f32 seconds)
{
    ScreenFade *fade = screenFade;
    fade->red = 0;
    fade->green = 0;
    fade->blue = 0;
    if (seconds != 0.0f) {
        fade->cover.step = -1.0f / (seconds * game_pictureRate);
        fade->cover.value = 1.0f;
    } else {
        fade->cover.value = 0.0f;
        fade->cover.step = 0.0f;
    }
    screenFade->busy = 2;
}

void screenFade_toWhite(f32 seconds)
{
    ScreenFade *fade = screenFade;
    fade->red = 255;
    fade->green = 255;
    fade->blue = 255;
    if (seconds != 0.0f) {
        fade->cover.value = 0.0f;
        fade->cover.step = 1.0f / (seconds * game_pictureRate);
    } else {
        fade->cover.step = 0.0f;
        fade->cover.value = 1.0f;
    }
    ScreenFade *same = screenFade;
    asByte(same->isWhite) = true;
    same->busy = 2;
}

void screenFade_fromWhite(f32 seconds)
{
    ScreenFade *fade = screenFade;
    fade->red = 255;
    fade->green = 255;
    fade->blue = 255;
    if (seconds != 0.0f) {
        fade->cover.step = -1.0f / (seconds * game_pictureRate);
        fade->cover.value = 1.0f;
    } else {
        fade->cover.value = 0.0f;
        fade->cover.step = 0.0f;
    }
    screenFade->busy = 2;
}

void screenFade_startWipe()
{
    SceneWipe_start(&screenFade->wipe);
    screenFade->busy = 2;
    asByte(screenFade->isWhite) = false;
}

/* The function for the wipe is empty: it goes on. */
void screenFade_stopWipe()
{
    SceneWipe_stop(&screenFade->wipe);
    screenFade->busy = 2;
}

void screenFade_fromLast(f32 seconds)
{
    if (screenFade->isWhite) {
        screenFade_fromWhite(seconds);
        return;
    }
    screenFade_fromBlack(seconds);
}

/* The black spiral grows until the picture is black. */
void screenFade_toSpiral(f32 seconds)
{
    f32 frames = seconds * game_pictureRate;
    screenFade->spiral.value = 0.0f;
    screenFade->spiral.step = 1.0f / frames;
    screen_setMixByAlpha(1, frames);
    screenFade->busy = 2;
}

}

/* ---- Functions of the lists and of the fades that stand at the end of the executable ---- */

extern "C" {

void PlaneArray_free(Plane *memory, u32 count);
Plane *Plane_copyArray(const Plane *first, const Plane *last, Plane *out, s32);
Plane *PlaneVector_allocateAndCopy(List<Plane> *self, u32 capacity, const Plane *first, const Plane *last);
void PlaneVector_insert(List<Plane> *self, Iterator<Plane> position, const Plane &value);
Edge *Edge_moveDown(Edge *first, Edge *last, Edge *out, s32);
HiddenShape *HiddenShape_moveDown(HiddenShape *first, HiddenShape *last, HiddenShape *out, s32);

/* The constructor of an empty box, which does nothing. */
void BoundingBox_construct(void *)
{
}

/* ModelOverridesImpl_setTextureOffset: see remora_object/ModelOverridesImpl_setTextureOffset.cpp. */

/* ModelOverridesImpl_setTextureRotation: see the same file. */

/* Takes a shape out of the list of the hidden ones, or adds it. */
void ModelOverridesImpl_showShape(ModelOverridesImpl *self, const Name &shape, u8 shown)
{
    if (!self->hiddenShapes)
        self->hiddenShapes = new List<HiddenShape>;
    if (shown) {
        Iterator<HiddenShape> it = self->hiddenShapes->begin();
        while (it != self->hiddenShapes->end()) {
            if (it->shape == shape)
                it = HiddenShapeVector_erase(self->hiddenShapes, it);
            else
                ++it;
        }
    } else {
        Iterator<HiddenShape> it;
        for (it = self->hiddenShapes->begin(); it != self->hiddenShapes->end(); ++it)
            if (it->shape == shape)
                return;
        HiddenShape hidden;
        hidden.shape = shape;
        hidden.part = 0;
        HiddenShapeVector_pushBack(self->hiddenShapes, hidden);
    }
}

/* A node that is in the list already gets the new mode; it is looked up again. */
void ModelOverridesImpl_setBillboard(ModelOverridesImpl *self, const Name &node, s32 mode)
{
    if (!self->billboards)
        self->billboards = new List<Billboard>;
    for (u32 i = 0;; i++) {
        if (i >= self->billboards->count()) {
        store:      /* matching device: the search jumps back to here */
            Billboard billboard;
            billboard.node = node;
            billboard.mode = mode;
            billboard.number = -1;
            if (i == self->billboards->count())
                BillboardVector_pushBack(self->billboards, billboard);
            else
                self->billboards->at(i) = billboard;
            return;
        }
        if (self->billboards->at(i).node == node)
            goto store;
    }
}

/* ---- What the compiler made of std::vector: free gives back the memory, destructRange calls the empty destructors. ---- */

void TextureSwapVector_free(List<TextureSwap> *self)
{
    TextureSwap *memory = self->first;
    if (self->limit - memory != 0)
        free(memory);
}

void TextureSwap_destructRange(TextureSwap *first, TextureSwap *last, s32)
{
    while (first != last)
        first++;
}

}

/* The destructor of std::vector and, below it, that of its base, which owns the memory. */
template <class T>
struct ListMemory : List<T> {
    ~ListMemory()
    {
        if (this->limit - this->first)
            free(this->first);
    }
};
template <class T>
struct ListOwner : ListMemory<T> {
    ~ListOwner()
    {
        for (T *p = this->first; p != this->last; ++p)
            p->~T();
    }
};

extern "C" {

void TextureOffsetVector_destruct(List<LayerChange> *self) { ((ListOwner<LayerChange> *)self)->~ListOwner(); }
void TextureRotationVector_destruct(List<LayerChange> *self) { ((ListOwner<LayerChange> *)self)->~ListOwner(); }
void HiddenShapeVector_destruct(List<HiddenShape> *self) { ((ListOwner<HiddenShape> *)self)->~ListOwner(); }
void BillboardVector_destruct(List<Billboard> *self) { ((ListOwner<Billboard> *)self)->~ListOwner(); }

/* Returns the place of the next one. */
Iterator<HiddenShape> HiddenShapeVector_erase(List<HiddenShape> *self, Iterator<HiddenShape> position)
{
    HiddenShape *at = position.base();
    HiddenShape *next = at + 1;
    HiddenShape *last = self->last;
    if (next != last)
        HiddenShape_moveDown(next, last, at, 0);
    self->last = self->last - 1;
    return Iterator<HiddenShape>(at);
}

}

template <class T>
static inline void constructCopy(T *place, const T &value) { new (place) T(value); }

extern "C" {

}

template <class T>
static inline __attribute__((always_inline)) T *copyRange(Iterator<T> first, Iterator<T> last, T *out)
{
    for (; first != last; ++first, ++out)
        constructCopy(out, *first);
    return out;
}

extern "C" {

/* The functions ..._insert of the lists: see remora_object/ and remora_object/exceptions/. */

/* Copies to memory that holds nothing yet. */
LayerChange *TextureOffset_copyRange(Iterator<LayerChange> first, Iterator<LayerChange> last, LayerChange *out, CopyTag)
{
    return copyRange(first, last, out);
}

LayerChange *TextureRotation_copyRange(Iterator<LayerChange> first, Iterator<LayerChange> last, LayerChange *out, CopyTag)
{
    return copyRange(first, last, out);
}

HiddenShape *HiddenShape_copyRange(Iterator<HiddenShape> first, Iterator<HiddenShape> last, HiddenShape *out, CopyTag)
{
    return copyRange(first, last, out);
}

Billboard *Billboard_copyRange(Iterator<Billboard> first, Iterator<Billboard> last, Billboard *out, CopyTag)
{
    return copyRange(first, last, out);
}

Plane *Plane_copyArray(const Plane *first, const Plane *last, Plane *out, s32)
{
    while (first != last) {
        if (out)
            *out = *first;
        ++first;
        ++out;
    }
    return out;
}

/* Deletes each occluder of the range (std::for_each). */
DeleteOccluder occluders_deleteRange(Iterator<Occluder *> first, Iterator<Occluder *> last, DeleteOccluder remove) throw()
{
    for (; first != last; ++first)
        remove(*first);
    return remove;
}

Iterator<Plane> Plane_copyRange(Iterator<Plane> first, Iterator<Plane> last, Iterator<Plane> out, CopyTag)
{
    Plane *place = out.base();
    for (; first != last; ++first, ++place)
        constructCopy(place, *first);
    return Iterator<Plane>(place);
}

}

static inline bool isSameEdge(const Edge &a, const Edge &b)
{
    return (a.from == b.from && a.to == b.to) || (a.from == b.to && a.to == b.from);
}

extern "C" {

/* An edge between two faces that are both turned to the eye comes twice and goes again: only the border stays. */
void OccluderOutline_toggleEdge(OccluderOutline *self, const Edge &edge)
{
    for (Iterator<Edge> it = self->edges.begin(); it != self->edges.end(); ++it) {
        if (isSameEdge(*it, edge)) {
            EdgeVector_erase(&self->edges, it);
            return;
        }
    }
    EdgeVector_pushBack(&self->edges, edge);
}

void PlaneVector_free(List<Plane> *self)
{
    Plane *memory = self->first;
    if (self->limit - memory != 0)
        free(memory);
}

void PlaneArray_free(Plane *memory, u32 count)
{
    if (count != 0)
        free(memory);
}

void Plane_destructRange(Plane *first, Plane *last, s32)
{
    while (first != last)
        first++;
}

void EdgeVector_destruct(List<Edge> *self) { ((ListOwner<Edge> *)self)->~ListOwner(); }

void PlaneVector_construct(List<Plane> *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

void PlaneVector_reserve(List<Plane> *self, u32 count) throw()
{
    Plane *first = self->first;
    if ((u32)(self->limit - first) < count) {
        Plane *last = self->last;
        s32 used = last - first;
        Plane *memory = PlaneVector_allocateAndCopy(self, count, first, last);
        Plane_destructRange(self->first, self->last, 0);
        PlaneArray_free(self->first, self->limit - self->first);
        self->last = memory + used;
        self->first = memory;
        self->limit = memory + count;
    }
}

}

extern "C" {

Plane *PlaneVector_allocateAndCopy(List<Plane> *, u32 capacity, const Plane *first, const Plane *last)
{
    Plane *memory;
    if (capacity != 0)
        memory = (Plane *)allocate(capacity * sizeof(Plane));
    else
        memory = 0;
    Plane_copyArray(first, last, memory, 0);
    return memory;
}

void PlaneVector_pushBack(List<Plane> *self, const Plane &value)
{
    if (self->last != self->limit) {
        new (self->last) Plane(value);
        ++self->last;
    } else {
        PlaneVector_insert(self, self->end(), value);
    }
}

void OccluderArray_free(Occluder **memory, u32 count) throw()
{
    if (count != 0)
        free(memory);
}

void OccluderVector_construct(List<Occluder *> *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

/* Returns the place of the next one. */
Iterator<Edge> EdgeVector_erase(List<Edge> *self, Iterator<Edge> position)
{
    Edge *at = position.base();
    if (at + 1 != self->last)
        Edge_moveDown(at + 1, self->last, at, 0);
    self->last--;
    return Iterator<Edge>(at);
}

Edge *Edge_copyRange(Iterator<Edge> first, Iterator<Edge> last, Edge *out, CopyTag)
{
    return copyRange(first, last, out);
}

/* ---- What lies over the whole picture ---- */

/* The picture has 512 x pictureHeight points; its middle is at (0x800, 0x800), in sixteenths of a point. */
extern s32 pictureHeight;
extern struct RenderContexts *renderContexts;       /* the queues */
s32 GsState_construct(void *settings);              /* the settings of a queue as they are at the start */
s32 RenderContext_getState(s32 queue, void *settings);
s32 RenderContext_useState(s32 queue, s32 settings);
u32 RenderContext_beginPacket(s32 queue, f32 depth);        /* the place where the next command goes; RenderContext_endPacket gives back the end */
void RenderContext_endPacket(s32 queue, s32 end);
u64 *dmaPacket_addGsRegister(u64 *out, u64 registerNumber, u64 value);
/* A rectangle from corner a to corner b, and a triangle, of one color. */
u64 *dmaPacket_addSprite(u64 *out, u64 a, u64 b, u64 color);
u64 *dmaPacket_addTriangle(u64 *out, u64 a, u64 b, u64 c, u64 color);
u64 gs_packXyz(s32 x, s32 y, s32 depth);
u64 gs_packRgbaq(s32 red, s32 green, s32 blue, s32 alpha, f32 q);
u64 __fixunssfdi(f32 value);

/* Two bars, each a tenth of the height of the picture. The value takes light away: 1 is black. */
void ScreenFade_drawBars(ScreenFadeValue *self)
{
    u8 settings[0x20];

    if (self->value != 0.0f) {
        s32 queue = ((s32 *)renderContexts)[0x34 / 4];
        GsState_construct(settings);
        RenderContext_useState(queue, RenderContext_getState(queue, settings));
        u64 *out = (u64 *)RenderContext_beginPacket(queue, 0.0f);
        out = dmaPacket_addGsRegister(out, 0x47, 0x3000D);    /* TEST_1 */
        out = dmaPacket_addGsRegister(out, 0x42, 0x42);       /* ALPHA_1: the picture minus its part */
        s32 half = pictureHeight / 2;
        u64 color = (__fixunssfdi(self->value * 128.0f) << 24) + 0xFFFFFF;
        u64 a = gs_packXyz(0x7000, (0x800 - half) << 4, 0);
        s32 inner = (s32)((f32)half * 0.8f);
        u64 b = gs_packXyz(0x9000, (0x800 - inner) << 4, 0x2FFFFFF);
        out = dmaPacket_addSprite(out, a, b, color);
        out = dmaPacket_addSprite(out, gs_packXyz(0x7000, (inner + 0x800) << 4, 0),
                            gs_packXyz(0x9000, (half + 0x800) << 4, 0x2FFFFFF), color);
        RenderContext_endPacket(queue, (s32)out);
    }
}

/* The color over the whole picture. color: ScreenFade::red and what follows, up to cover. */
void ScreenFade_drawCover(s32 *color)
{
    struct Cover { s32 red, green, blue; f32 share; } *self = (Cover *)color;
    u8 settings[0x20];

    if (self->share != 0.0f) {
        s32 queue = ((s32 *)renderContexts)[0x3C / 4];
        GsState_construct(settings);
        RenderContext_useState(queue, RenderContext_getState(queue, settings));
        u64 *out = dmaPacket_addGsRegister(dmaPacket_addGsRegister((u64 *)RenderContext_beginPacket(queue, 0.0f), 0x47, 0x3000D), 0x42, 0x44);
        s32 height = pictureHeight;
        s32 top = 0x800 - height / 2;
        u64 a = gs_packXyz(0x7000, top << 4, 0x2FFFFFF);
        u64 b = gs_packXyz(0x9000, (top + height) << 4, 0x2FFFFFF);
        u64 packed = gs_packRgbaq(self->red, self->green, self->blue, (s32)(u64)(self->share * 128.0f), 0.0f);
        out = dmaPacket_addSprite(out, a, b, packed);
        RenderContext_endPacket(queue, (s32)out);
    }
}

/* ScreenFade_drawSpiral: see remora_object/ScreenFade_drawSpiral.c. */

/* The color stays unset: nothing is drawn with it before a fade begins. */
void ScreenFade_construct(ScreenFade *self)
{
    self->busy = 0;
    asByte(self->isWhite) = false;
    self->bars.value = 0.0f;
    self->bars.step = 0.0f;
    self->cover.value = 0.0f;
    self->cover.step = 0.0f;
    self->spiral.value = 0.0f;
    self->spiral.step = 0.0f;
    SceneWipe_construct(&self->wipe);
}

}

/* One step, not beyond 0 and 1. 1 while the value lies between them. */
static inline s32 advance(ScreenFadeValue *self)
{
    s32 moves = 0;
    self->value = (self->value + self->step) >? 0.0f <? 1.0f;
    if (0.0f < self->value && self->value < 1.0f)
        moves = 1;
    return moves;
}

extern "C" {

void ScreenFade_advance(ScreenFade *self)
{
    s32 moves = 0;
    moves |= advance(&self->bars);
    moves |= advance(&self->cover);
    moves = (moves | SceneWipe_update(&self->wipe)) != 0;
    if (moves | ScreenFadeValue_advanceSpiral(&self->spiral))
        self->busy = 2;
    else if (self->busy > 0)
        self->busy--;
}

/* ScreenFadeValue_advanceSpiral: see remora_object/ScreenFadeValue_advanceSpiral.cpp. */

}

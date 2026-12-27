/*
 * Pictures of the screen for the developers, and the sensors: the volumes by which objects notice each other. The original file
 * had both.
 *
 * The functions screenShot_, fineShot_, FoundObjects_, collision_ and SensorSet_ are for the rest of the game; the classes behind
 * them follow in the second half.
 */
#include "game/screen/screen_shot.h"
#include "game/screen/screen.h"
#include "file_system.h"

typedef unsigned int size_t;
typedef simd::Floats Vec;
typedef s32 Words __attribute__((vector_size(16)));
typedef long long Halves __attribute__((vector_size(16)));

inline void *operator new(size_t, void *place) throw() { return place; }

struct sceGsStoreImage { u8 packet[0x70]; } __attribute__((aligned(16)));

/* The clock of the console; two decimal digits in each byte (0x59 is 59). */
struct CdClock {
    u8 status, second, minute, hour, unused, day, month, year;
};

/* The renderer, as far as it is needed here. */
struct Renderer {
    u8 unknown_00[0x28];
    void *layer;                /* 0x28: the drawing list that the offset of the picture is written into */
};

/* The class behind it is in the original file collision_detector. */
struct CollisionDetector {
    void *implementation;
};

struct Row {
    u128 quad;
    Row() {}
};

struct Matrix {
    Row x, y, z, w;             /* the three axes and the position */

    Matrix();                   /* the unit matrix */
    Matrix &operator=(const Matrix &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};

typedef Sensor *SensorPointer;

/* A model with bones, as far as it is needed here. */
struct AnimatedModel {
    u8 unknown_00[0x80];
    Matrix world;               /* 0x80 */
};

/* matching device: a name as numbers, so that its copies may change places with those of the other fields. */
struct NameAsFloats {
    f32 parts[8];
} __attribute__((aligned(16)));

struct MatrixAsFloats {
    f32 parts[16];
} __attribute__((aligned(16)));

extern "C" const u8 BoxSensor_vtable[], SphereSensor_vtable[], CylinderSensor_vtable[], Sensor_vtable[];

struct BoxSensor : Sensor {
    MatrixAsFloats transform;   /* 0x60: a box with edges of length 1, relative to the bone */

    BoxSensor(s32 groups_, const simd::Octaword &name_, const simd::Octaword &node_, const Matrix &transform_)
    {
        (NameAsFloats &)name = (const NameAsFloats &)name_;
        (NameAsFloats &)node = (const NameAsFloats &)node_;
        kind = SENSOR_BOX;
        nodeIndex = -1;
        groups = groups_;
        vtable = BoxSensor_vtable;
        transform = (const MatrixAsFloats &)transform_;
    }
    Matrix &getMatrix() { return (Matrix &)transform; }
};

struct SphereSensor : Sensor {
    Row sphere;                 /* 0x60: the center relative to the bone, and the radius in w */

    SphereSensor(s32 groups_, const simd::Octaword &name_, const simd::Octaword &node_, u128 sphere_)
    {
        (NameAsFloats &)name = (const NameAsFloats &)name_;
        (NameAsFloats &)node = (const NameAsFloats &)node_;
        kind = SENSOR_SPHERE;
        nodeIndex = -1;
        groups = groups_;
        vtable = SphereSensor_vtable;
        sphere.quad = sphere_;
    }
};

/* The axis is y, from -1 to 1; the radius is the length of x. */
struct CylinderSensor : Sensor {
    MatrixAsFloats transform;   /* 0x60 */

    CylinderSensor(s32 groups_, const simd::Octaword &name_, const simd::Octaword &node_, const Matrix &transform_)
    {
        (NameAsFloats &)name = (const NameAsFloats &)name_;
        (NameAsFloats &)node = (const NameAsFloats &)node_;
        kind = SENSOR_CYLINDER;
        nodeIndex = -1;
        groups = groups_;
        vtable = CylinderSensor_vtable;
        transform = (const MatrixAsFloats &)transform_;
    }
    Matrix &getMatrix() { return (Matrix &)transform; }
};

/* A sensor as its virtual functions see it. */
struct SensorMethods {
    virtual ~SensorMethods();
    virtual void draw(AnimatedModel *model, s32 colors) = 0;
    virtual void submit(AnimatedModel *model, Entity *owner, s32 number, s32 mask, s32 atModel) = 0;
    virtual void setTransform(const Matrix *transform) = 0;
    virtual void getTransform(Matrix *transform) = 0;
};

/* Write only, make the file, empty it. */
enum { FILE_WRITE_NEW = 0x602, FILE_ALL_MAY_USE = 0777 };
/* How FileSystem_wait waits. */
enum { UNTIL_DONE = 1 };

enum { SCREEN_WIDTH = 512, BYTES_PER_PIXEL = 3 };

extern "C" {
extern Renderer *renderContexts;
extern CollisionDetector *theCollisionDetector;
extern const char *D_0063526C;          /* the name for pictures from the preferences */
extern f32 D_006EE194, D_006EE198;      /* height divided by width: 0.75 and 0.5625 */
extern const char D_006EE158[];         /* "hrs" */
extern const char D_006EE160[];         /* "%s.%s" */
extern const char D_006EE168[];         /* "lrs" */
extern const char D_006EE170[];         /* "capture/%s_%02x%02x%02x%02x%02x.%s" */
extern const char D_006EE1A0[];         /* the signature of ImageGrabber::getAndWrite */
extern const char D_006EE1F8[];         /* "ScreenShooter" */

void *_Znwj(u32);
void _ZdlPv(void *);
void free(void *);
s32 sprintf(char *text, const char *format, ...);

/* The file system. Each operation gets a number; one waits for it, reads the result and gives the number back. */
#ifdef VERSION_SCPS_15096
bool FileSystem_open(FileSystem *, s32 *operation, const char *path, s32 mode, s32 rights, s32 size);
void screenShot_makePath(char *path, const char *name, u8 fine);
#else
bool FileSystem_open(FileSystem *, s32 *operation, const char *path, s32 mode, s32 rights, s32 size, s32, s32);
#endif
bool FileSystem_close(FileSystem *, s32 *operation, s32 file);         /* closes a file */
bool FileSystem_write(FileSystem *, s32 *operation, s32 file, const void *data, s32 size, bool); /* writes */
bool FileSystem_wait(FileSystem *, s32 operation, u8 how, s32);       /* waits */
bool FileSystem_getResult(FileSystem *, s32 operation, s32 *result);
bool FileSystem_release(FileSystem *, s32 operation);                    /* gives the number back */

/* memory */
s32 MemoryManager_getLargestFree();                    /* the size of the largest free block */
void *MemoryManager_allocate(s32 size, const char *name, const char *function);
void MemoryManager_free(void *);

/* the library of the console */
s32 sceCdReadClock(CdClock *clock);
void FlushCache(s32);
s32 sceGsSyncPath(s32, s32);
s32 sceGsSyncV(s32);
s32 sceGsSetDefStoreImage(sceGsStoreImage *, s16 page, s16 bufferWidth, s16 format, s16 x, s16 y, s16 width, s16 height);
s32 sceGsExecStoreImage(sceGsStoreImage *, void *target);

/* the drawing list of a layer: the place of its end, and its new end */
u32 RenderContext_beginFirstPacket(void *layer);
s32 RenderContext_endFirstPacket(void *layer, s32 end);

/* the methods of the collision detector */
void CollisionDetector_construct(CollisionDetector *, s32 capacity);              /* constructor */
void CollisionDetector_destruct(CollisionDetector *);                            /* destructor */
void CollisionDetector_addSphere(CollisionDetector *, s32 groups, u128 center, Entity *owner, s32 number, f32 radius);
void CollisionDetector_addBox(CollisionDetector *, s32 groups, u128 center, const Matrix *rotation, u128 size, Entity *owner, s32 number);
void CollisionDetector_addCylinder(CollisionDetector *, s32 groups, u128 start, u128 axis, f32 radius, Entity *owner, s32 number);
bool CollisionDetector_findAtPoint(CollisionDetector *, u128 point, u8 groups, u8 without, Entity *ignored, FoundObjects *found);
bool CollisionDetector_findAtSphere(CollisionDetector *, u128 center, u8 groups, u8 without, Entity *ignored, FoundObjects *found, f32 radius);
bool CollisionDetector_findOnLine(CollisionDetector *, u128 start, u128 end, u8 groups, u8 without, Entity *ignored, FoundObjects *found);
bool CollisionDetector_findOnPath(CollisionDetector *, u128 start, u128 end, u8 groups, u8 without, Entity *ignored, FoundObjects *found,
                  f32 radius);
void CollisionDetector_clear(CollisionDetector *);
void CollisionDetector_draw(CollisionDetector *, s32 tree);
void CollisionDetector_build(CollisionDetector *);
extern const char D_006EE208[];         /* the name of a section for measuring time */
void profiler_beginSection(const char *name, u32 color);                    /* does nothing in the finished game */
void profiler_endSection(const char *name);

/* models and matrices */
struct DbgDraw;
s32 Animator_findNode(AnimatedModel *, const simd::Octaword *name);     /* the number of a bone, -1 if there is none */
Matrix *Animator_getModelMtxArray(AnimatedModel *);                             /* the matrices of all bones */
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);    /* the product */
void Matrix_construct(void *);                                         /* the constructor of a matrix */
void Matrix_splitScale(Matrix *rotation, Row *scale, const Matrix *);   /* splits a matrix */
f32 simd_Vector_get(u128, s32 part);
u128 simd_Vector_with(u128, s32 part, f32 value);
u128 simd_Vector_make(f32, f32, f32, f32);
void DbgDraw_construct(DbgDraw *) throw();
void DbgDraw_addBox(DbgDraw *, const Matrix *box, u128 color, s32);

void vector_construct_Sensor(SensorVector *self, const void *allocator);
void vector_pushBack_Sensor(SensorVector *self, Sensor *const &sensor);
s32 SensorList_submit(SensorList *self, Entity *owner, s32 mask, s32 number, s32 atModel);

/* Called when a button of the second controller is pressed (debug_saveScreenShot), and for each frame of a recorded scene
 * (playDemo_captureFrame). */
void screenShot_save(const char *name)
{
    FileWriter writer;
    s32 operation;
    s32 result;

    writer.name = name;
    FileWriter_open(&writer, false);
    FileWriter_grabScreen(&writer);
    FileSystem *files = fileSystem();
    if (FileSystem_close(files, &operation, writer.file) && FileSystem_wait(files, operation, UNTIL_DONE, 0))
        FileSystem_getResult(files, operation, &result);
    FileSystem_release(files, operation);
}

extern "C++" inline FineShot &getFineShot()
{
    static FineShot shot;
    return shot;
}

/* Begins the fine picture: the next frame is drawn at the first of the 16 places. */
s32 fineShot_start()
{
    getFineShot().step = 0;
    screen_setOffset(6, -10);
    void *layer = renderContexts->layer;
    u64 *end = screen_addDrawEnvironment((void *)RenderContext_beginFirstPacket(layer));
    return RenderContext_endFirstPacket(layer, (s32)end);
}

/* The argument by reference keeps the compiler from ending fineShot_update with a jump. */
static inline void takeNext(FineShot *const &shot)
{
    FineShot_takeNext(shot);
}

/* Takes the next picture of the 16; does nothing when none was begun. */
void fineShot_update()
{
    takeNext(&getFineShot());
}

/* Each search is there twice: the compiler makes two copies of a constructor. No caller was found for the first ones
 * (..._base), and the order of their parameters is only a guess. */
void FoundObjects_constructAtPoint_base(FoundObjects *self, u128 point, Entity *ignored, u8 groups)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findAtPoint(theCollisionDetector, point, groups, 0, ignored, self);
}

void FoundObjects_constructAtPoint(FoundObjects *self, u128 point, Entity *ignored, u8 groups)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findAtPoint(theCollisionDetector, point, groups, 0, ignored, self);
}

void FoundObjects_constructInSphere_base(FoundObjects *self, u128 center, Entity *ignored, u8 groups, f32 radius)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findAtSphere(theCollisionDetector, center, groups, 0, ignored, self, radius);
}

void FoundObjects_constructInSphere(FoundObjects *self, u128 center, f32 radius, Entity *ignored, u8 groups)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findAtSphere(theCollisionDetector, center, groups, 0, ignored, self, radius);
}

void FoundObjects_constructOnLine_base(FoundObjects *self, u128 start, u128 end, Entity *ignored, u8 groups)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findOnLine(theCollisionDetector, start, end, groups, 0, ignored, self);
}

void FoundObjects_constructOnLine(FoundObjects *self, u128 start, u128 end, Entity *ignored, u8 groups)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findOnLine(theCollisionDetector, start, end, groups, 0, ignored, self);
}

void FoundObjects_constructInCapsule_base(FoundObjects *self, u128 start, u128 end, Entity *ignored, u8 groups, f32 radius)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findOnPath(theCollisionDetector, start, end, groups, 0, ignored, self, radius);
}

void FoundObjects_constructInCapsule(FoundObjects *self, u128 start, u128 end, f32 radius, Entity *ignored, u8 groups)
{
    self->entries = 0;
    self->count = 0;
    self->found = CollisionDetector_findOnPath(theCollisionDetector, start, end, groups, 0, ignored, self, radius);
}

/* Called when a stage is loaded. The detector takes up to 256 volumes. */
void collision_create()
{
    CollisionDetector *detector = (CollisionDetector *)_Znwj(sizeof(CollisionDetector));
    CollisionDetector_construct(detector, 256);
    theCollisionDetector = detector;
}

/* Called at the end of a stage. */
void collision_destroy()
{
    CollisionDetector *detector = theCollisionDetector;
    if (detector) {
        CollisionDetector_destruct(detector);
        _ZdlPv(detector);
    }
    theCollisionDetector = 0;
}

/* The size is that of whole edges. */
void collision_addBox(s32 groups, u128 center, const Matrix *rotation, u128 size, Entity *owner, s32 number)
{
    CollisionDetector_addBox(theCollisionDetector, groups & 0xFF, center, rotation, size, owner, number);
}

void collision_addSphere(s32 groups, u128 center, f32 radius, Entity *owner, s32 number)
{
    CollisionDetector_addSphere(theCollisionDetector, groups & 0xFF, center, owner, number, radius);
}

/* All points that are nearer than the radius to the line from start to start + axis. */
void collision_addCapsule(s32 groups, u128 start, f32 radius, u128 axis, Entity *owner, s32 number)
{
    CollisionDetector_addCylinder(theCollisionDetector, groups & 0xFF, start, axis, radius, owner, number);
}

/* Forgets the volumes of the last frame. */
void collision_clear()
{
    CollisionDetector_clear(theCollisionDetector);
}

void collision_buildTree()
{
    profiler_beginSection(D_006EE208, 0x80000080);
    CollisionDetector_build(theCollisionDetector);
    profiler_endSection(D_006EE208);
}

void collision_draw(s32 tree)
{
    CollisionDetector_draw(theCollisionDetector, tree & 0xFF);
}

/* Makes an empty set. No caller was found for this copy of the constructor. */
void SensorSet_construct_base(SensorSet *self, AnimatedModel *model)
{
    u8 allocator[16];           /* matching device: not used, but it has its place on the stack */
    SensorList *list = (SensorList *)_Znwj(sizeof(SensorList));
    self->list = list;
    list->model = model;
    list->last = 0;
    list->end = 0;
    list->first = 0;
}

/* Makes an empty set (Model_getShapes, when the model is first asked for its sensors). */
void SensorSet_construct(SensorSet *self, AnimatedModel *model)
{
    u8 allocator[16];
    SensorList *list = (SensorList *)_Znwj(sizeof(SensorList));
    vector_construct_Sensor(list, allocator);
    list->model = model;
    self->list = list;
}

}

/* Deletes the sensors and the list. */
SensorSet::~SensorSet()
{
}

extern "C" {

s32 SensorSet_getCount(SensorSet *self)
{
    SensorList *list = self->list;
    return list->last - list->first;
}

void vector_insert_Sensor(SensorVector *self, Sensor **place, Sensor *const &sensor);

/* transform is a box with edges of length 1. The code of push_back is built in here. */
s32 SensorSet_addBox(SensorSet *self, s32 groups, const simd::Octaword &name, const simd::Octaword &node, const Matrix &transform)
{
    SensorList *list = self->list;
    Sensor *added = new BoxSensor(groups, name, node, transform);
    if (list->last != list->end) {
        new (list->last) SensorPointer(added);
        ++list->last;
    } else {
        vector_insert_Sensor(list, list->last, added);
    }
    return (list->last - list->first) - 1;
}

/* sphere has the center in x, y, z and the radius in w. */
s32 SensorSet_addSphere(SensorSet *self, s32 groups, const simd::Octaword &name, const simd::Octaword &node, u128 sphere)
{
    SensorList *list = self->list;
    Sensor *added = new SphereSensor(groups, name, node, sphere);
    vector_pushBack_Sensor(list, added);
    return (list->last - list->first) - 1;
}

/* transform: y is half of the axis, the length of x the radius. */
s32 SensorSet_addCylinder(SensorSet *self, s32 groups, const simd::Octaword &name, const simd::Octaword &node,
                          const Matrix &transform)
{
    SensorList *list = self->list;
    Sensor *added = new CylinderSensor(groups, name, node, transform);
    vector_pushBack_Sensor(list, added);
    return (list->last - list->first) - 1;
}

s32 SensorSet_submit(SensorSet *self, Entity *owner, s32 mask, s32 firstNumber)
{
    return SensorList_submit(self->list, owner, mask, firstNumber, false);
}

/* The same without the bones: the sensors are taken relative to the model. No caller was found. */
s32 SensorSet_submitAtModel(SensorSet *self, Entity *owner, s32 mask, s32 firstNumber)
{
    return SensorList_submit(self->list, owner, mask, firstNumber, true);
}

struct SensorIterator {
    Sensor **current;
    SensorIterator(Sensor **place) : current(place) {}
    void operator++() { ++current; }
    SensorMethods *operator*() const { return (SensorMethods *)*current; }
    bool operator!=(const SensorIterator &other) const { return current != other.current; }
};

/* Shows the sensors for debugging. Only boxes can be seen. */
void SensorSet_draw(SensorSet *self, s32 colors)
{
    SensorList *list = self->list;
    SensorIterator i = list->first;
    for (; i != list->last; ++i)
        (*i)->draw(list->model, colors);
}

void SensorSet_setTransform(SensorSet *self, s32 i, const Matrix *transform)
{
    Sensor **sensor = self->list->first;
    sensor += i;
    ((SensorMethods *)*sensor)->setTransform(transform);
}

void SensorSet_getTransform(SensorSet *self, s32 i, Matrix *transform)
{
    Sensor **sensor = self->list->first;
    sensor += i;
    ((SensorMethods *)*sensor)->getTransform(transform);
}

const simd::Octaword *SensorSet_getName(SensorSet *self, s32 i)
{
    Sensor **sensor = self->list->first;
    sensor += i;
    return &(*sensor)->name;
}

/* ---- the file of a picture ---- */

/* Makes the file and writes its head. fine: room for the 16 parts of a fine picture, and the ending "hrs" in place of "lrs". A
 * writer without a name gets one in the folder "capture", with month, day, hour, minute and second. In the Japanese version another
 * function makes the path. */
void FileWriter_open(FileWriter *self, u8 fine)
{
    ShotHeader header;
    char path[0x80];
#ifndef VERSION_SCPS_15096
    CdClock clock;
#endif
    s32 operation;
    s32 size;
    s32 pixels;
    s32 *number;
    const char *ending;
    s32 bytes;
    s32 total;
    const char *name;
    char *target;
    FileSystem *files;

    header.height = pictureHeight;
    header.width = SCREEN_WIDTH;
    header.aspect = *(isWideScreen == 0 ? &D_006EE194 : &D_006EE198);
    pixels = header.width * header.height;
    bytes = pixels * BYTES_PER_PIXEL;
    size = fine ? pixels * (BYTES_PER_PIXEL * FINE_SHOT_PICTURES) : bytes;
    total = size + (s32)sizeof(header);
#ifdef VERSION_SCPS_15096
    files = fileSystem();
    target = path;
    screenShot_makePath(target, self->name, fine);
    number = &operation;
    if (!FileSystem_open(files, number, target, FILE_WRITE_NEW, FILE_ALL_MAY_USE, total) ||
#else
    target = path;
    name = self->name;
    if (name) {
        sprintf(target, D_006EE160, name, fine ? D_006EE158 : D_006EE168);
    } else {
        sceCdReadClock(&clock);
        name = D_0063526C;
        ending = fine ? D_006EE158 : D_006EE168;
        sprintf(target, D_006EE170, name, clock.month, clock.day, clock.hour, clock.minute, clock.second, ending);
    }
    files = getFileSystem();
    number = &operation;
    if (!FileSystem_open(files, number, target, FILE_WRITE_NEW, FILE_ALL_MAY_USE, total, 0, 0) ||
#endif
        !FileSystem_wait(files, operation, UNTIL_DONE, 0) || !FileSystem_getResult(files, operation, &self->file) || self->file < 0)
        self->file = -1;
    FileSystem_release(files, operation);
    FileWriter_write(self, &header, sizeof(header));
}

}

/* The class name and that of its function are from a text of the game. */
struct ImageGrabber {
    static inline s32 bytes(s32 width, s32 height) { return width * height * BYTES_PER_PIXEL; }

    /* Reads some lines of the draw buffer back from the graphics processor and writes them to the file. */
    static inline void getAndWrite(FileWriter &writer, int y, int height)
    {
        sceGsStoreImage image;
        sceGsSyncPath(0, 0);
        sceGsSyncV(0);
        s32 size = bytes(SCREEN_WIDTH, height);
        void *pixels = MemoryManager_allocate(size, D_006EE1F8, D_006EE1A0);
        sceGsSetDefStoreImage(&image, 0, SCREEN_WIDTH / 64, 1, 0, y, SCREEN_WIDTH, height);
        FlushCache(0);
        sceGsExecStoreImage(&image, pixels);
        sceGsSyncPath(0, 0);
        sceGsSyncV(0);
        FileWriter_write(&writer, pixels, size);
        MemoryManager_free(pixels);
    }
};

static inline bool fits(s32 size) { return size < MemoryManager_getLargestFree(); }

extern "C" {

/* Writes the picture that was drawn last: at once, or in four strips when there is not enough free memory. */
void FileWriter_grabScreen(FileWriter *self)
{
    s32 height = pictureHeight;
    if (fits(ImageGrabber::bytes(SCREEN_WIDTH, height))) {
        ImageGrabber::getAndWrite(*self, 0, height);
    } else {
        for (s32 i = 0; i < 4; i++)
            ImageGrabber::getAndWrite(*self, i * height / 4, height / 4);
    }
}

#ifndef VERSION_SCPS_15096
/* An out-of-line copy of fileSystem(). The Japanese version has none. */
FileSystem *getFileSystem()
{
    return fileSystem();
}
#endif

/* Writes a block and waits until it is written. */
void FileWriter_write(FileWriter *self, const void *data, s32 size)
{
    s32 operation;
    s32 result;

    if (self->file < 0)
        return;
    FileSystem *files = fileSystem();
    if (FileSystem_write(files, &operation, self->file, data, size, 0)) {
        if (FileSystem_wait(files, operation, UNTIL_DONE, 0))
            FileSystem_getResult(files, operation, &result);
    }
    FileSystem_release(files, operation);
}

}

/* ---- the three kinds of sensors ---- */

inline void DeleteSensor::operator()(Sensor *sensor) const
{
    delete (SensorMethods *)sensor;
}

/* std::for_each with a delete for each sensor. */
DeleteSensor deleteSensors(SensorPlace place, SensorPlace last, DeleteSensor function) throw()
{
    for (; place != last; ++place)
        function(*place);
    return function;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

/* matching device: the constant (0, 0, 0, 1) in its register. */
register Vec unit asm("vf0");

/* A point in the space of a matrix. */
static inline Vec transformPoint(const Matrix &m, Vec point)
{
    Vec v = __builtin_mips5900_vmulbc(15, (Vec)m.x.quad, point, 1, point);
    v = __builtin_mips5900_vmaddbc(15, v, (Vec)m.y.quad, point, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, (Vec)m.z.quad, point, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, (Vec)m.w.quad, unit, 8, v);
}

/* One of the four numbers of a vector, by its index. */
struct Part {
    Row *const row;
    const s32 i;

    Part(Row *row_, s32 i_) : row(row_), i(i_) {}
    operator f32() const
    {
        u128 shifted;
        /* matching device: turns the register by i numbers, as retail does even for a constant i. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(i * 4), "r"(row->quad));
        f32 value;
        /* matching device: takes the lowest word. */
        asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
        return value;
    }
};

/* The object that draws lines and boxes for debugging, made on the first use. */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Rows {
    Vec x, y, z, w;
};

struct ScaleMatrix {
    Vec rows[4];

    ScaleMatrix() {}
    void scale(Vec factors)
    {
        Vec z = __builtin_mips5900_vsub(11, factors, factors, factors);
        Vec x = __builtin_mips5900_vsub(14, factors, factors, factors);
        factors = __builtin_mips5900_vsub(13, factors, factors, factors);
        rows[1] = factors;
        rows[0] = x;
        rows[2] = z;
        rows[3] = unit;
    }
};

/* A matrix that makes everything larger. matching device: the matrix and the copy that is returned are two objects. */
static inline Rows scaling(f32 factor)
{
    ScaleMatrix m;
    Rows rows;
    Matrix_construct(&m);
    u128 factors = simd_Vector_make(factor, factor, factor, 0);
    rows.w = unit;
    m.scale((Vec)factors);
    rows.x = m.rows[0];
    rows.y = m.rows[1];
    rows.z = m.rows[2];
    return rows;
}

static inline Matrix operator*(const Matrix &a, const Rows &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, (const Matrix *)&b);
    return result;
}

/* matching device: packs the parts of a color in pairs. */
static inline u128 makeColor(f32 red, f32 green, f32 blue, f32 alpha)
{
    Words low;
    u128 high;
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(green), "r"(red));
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(alpha), "r"(blue));
    return (u128)__builtin_mips5900_ppacw((Words)high, low);
}

extern "C" {

void BoxSensor_destruct(Sensor *self)
{
    self->vtable = Sensor_vtable;
}

void BoxSensor_delete(Sensor *self)
{
    self->vtable = Sensor_vtable;
    _ZdlPv(self);
}

/* Draws the edges of the box, for each color of SENSOR_DRAW_... a little larger. A bone that does not exist is replaced by the
 * first one from here on. */
void BoxSensor_draw(BoxSensor *self, AnimatedModel *model, s32 colors)
{
    if (self->nodeIndex < 0) {
        s32 index = Animator_findNode(model, &self->node);
        self->nodeIndex = index < 0 ? 0 : index;
    }
    Matrix &bone = Animator_getModelMtxArray(model)[self->nodeIndex];
    Matrix world = model->world * bone * self->getMatrix();
    if (colors & SENSOR_DRAW_CYAN) {
        u128 color = makeColor(0, 1, 1, 1);
        Matrix box = world * scaling(1.1f);
        DbgDraw_addBox(&GetD_0072C6E0(), &box, color, 0);
    }
    if ((u8)(colors & SENSOR_DRAW_MAGENTA)) {
        u128 color = makeColor(1, 0, 1, 1);
        Matrix box = world * scaling(1.05f);
        DbgDraw_addBox(&GetD_0072C6E0(), &box, color, 0);
    }
}

/* Enters the box at its present place. atModel, or a bone that does not exist: relative to the model. */
void BoxSensor_submit(BoxSensor *self, AnimatedModel *model, Entity *owner, s32 number, s32 mask, u8 atModel)
{
    if (self->nodeIndex < 0)
        self->nodeIndex = Animator_findNode(model, &self->node);
    Matrix rotation, world;
    if (self->nodeIndex >= 0 && !atModel) {
        Matrix &bone = Animator_getModelMtxArray(model)[self->nodeIndex];
        world = model->world * bone * self->getMatrix();
    } else {
        world = model->world * self->getMatrix();
    }
    Row size;
    Matrix_splitScale(&rotation, &size, &world);
    collision_addBox(self->groups & mask, rotation.w.quad, &rotation, size.quad, owner, number);
}

void BoxSensor_setTransform(BoxSensor *self, const Matrix *transform)
{
    /* matching device: copied as plain vectors, which keeps each load beside its store. */
    (Vec &)self->transform.parts[0] = (const Vec &)transform->x;
    (Vec &)self->transform.parts[4] = (const Vec &)transform->y;
    (Vec &)self->transform.parts[8] = (const Vec &)transform->z;
    (Vec &)self->transform.parts[12] = (const Vec &)transform->w;
}

void BoxSensor_getTransform(BoxSensor *self, Matrix *transform)
{
    /* matching device: copied as plain vectors, which keeps each load beside its store. */
    (Vec &)transform->x = (const Vec &)self->transform.parts[0];
    (Vec &)transform->y = (const Vec &)self->transform.parts[4];
    (Vec &)transform->z = (const Vec &)self->transform.parts[8];
    (Vec &)transform->w = (const Vec &)self->transform.parts[12];
}

void SphereSensor_destruct(Sensor *self)
{
    self->vtable = Sensor_vtable;
}

void SphereSensor_delete(Sensor *self)
{
    self->vtable = Sensor_vtable;
    _ZdlPv(self);
}

void SphereSensor_draw(SphereSensor *, AnimatedModel *, s32)
{
}

/* Enters the sphere. Its radius does not grow with the model. */
void SphereSensor_submit(SphereSensor *self, AnimatedModel *model, Entity *owner, s32 number, s32 mask, u8 atModel)
{
    if (self->nodeIndex < 0)
        self->nodeIndex = Animator_findNode(model, &self->node);
    Vec center;
    if (self->nodeIndex >= 0 && !atModel) {
        Matrix &bone = Animator_getModelMtxArray(model)[self->nodeIndex];
        center = transformPoint(model->world * bone, (Vec)self->sphere.quad);
    } else {
        /* matching device: written out, or the address of the matrix is calculated by itself. */
        Vec point = (Vec)self->sphere.quad;
        Vec v = __builtin_mips5900_vmulbc(15, (Vec)model->world.x.quad, point, 1, point);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)model->world.y.quad, point, 2, v);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)model->world.z.quad, point, 4, v);
        center = __builtin_mips5900_vmaddbc(15, v, (Vec)model->world.w.quad, unit, 8, v);
    }
    collision_addSphere(self->groups & mask, (u128)center, Part(&self->sphere, 3), owner, number);
}

/* One number of a vector that can be read and written. */
struct PartReference {
    u128 *vector;
    s32 i;

    PartReference() {}
    operator f32() const { return simd_Vector_get(*vector, i); }
    void set(f32 value) { u128 *target = vector; *target = simd_Vector_with(*target, i, value); }
};

/* Takes the position of the matrix as the center; the radius stays. */
void SphereSensor_setTransform(SphereSensor *self, Matrix *transform)
{
    PartReference x, fromX, y, fromY, z, fromZ;
    x.vector = &self->sphere.quad;
    fromX.vector = &transform->w.quad;
    x.i = 0;
    fromX.i = 0;
    x.set(fromX);
    y.i = 1;
    fromY.i = 1;
    y.vector = &self->sphere.quad;
    fromY.vector = &transform->w.quad;
    y.set(fromY);
    z.vector = &self->sphere.quad;
    fromZ.vector = &transform->w.quad;
    z.i = 2;
    fromZ.i = 2;
    z.set(fromZ);
}

struct UnitRows {
    Halves x, y, z;
    Vec w;
};

/* The unit matrix with the center as its position. */
void SphereSensor_getTransform(const u8 *self, UnitRows *transform)
{
    /* matching device: two places on the stack, of which only the second is used. */
    UnitRows unused;
    UnitRows local;
    Words center = *(const Words *)&((const SphereSensor *)self)->sphere;
    Matrix_construct(&local);
    Vec position;
    position = __builtin_mips5900_vmove(7, (Vec)center, position);
    position = __builtin_mips5900_vmove(8, unit, position);
    Halves zero = (Halves)(__int128_t)0;
    Halves high = __builtin_mips5900_pcpyud(zero, (Halves)__builtin_mips5900_prot3w((Words)unit));
    Halves y = __builtin_mips5900_pcpyud(high, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    transform->y = y;
    transform->x = (Halves)x;
    transform->z = (Halves)z;
    transform->w = position;
}

void CylinderSensor_destruct(Sensor *self)
{
    self->vtable = Sensor_vtable;
}

void CylinderSensor_delete(Sensor *self)
{
    self->vtable = Sensor_vtable;
    _ZdlPv(self);
}

void CylinderSensor_draw(CylinderSensor *, AnimatedModel *, s32)
{
}

/* matching device: collision_addCapsule under a second name, with vectors for the compiler in place of 128-bit numbers. */
void addCapsule(s32 groups, Vec start, f32 radius, Vec axis, Entity *owner, s32 number) asm("collision_addCapsule");

/* Enters the cylinder as a capsule: its axis from one end to the other, with the length of x as the radius around it. */
void CylinderSensor_submit(CylinderSensor *self, AnimatedModel *model, Entity *owner, s32 number, s32 mask, u8 atModel)
{
    if (self->nodeIndex < 0)
        self->nodeIndex = Animator_findNode(model, &self->node);
    Matrix world, rotation;
    if (self->nodeIndex >= 0 && !atModel) {
        Matrix &bone = Animator_getModelMtxArray(model)[self->nodeIndex];
        world = model->world * bone * self->getMatrix();
    } else {
        world = model->world * self->getMatrix();
    }
    Row size;
    Matrix_splitScale(&rotation, &size, &world);
    Vec axis = __builtin_mips5900_vmulf(15, (Vec)world.y.quad, 2.0f, (Vec)world.y.quad);
    addCapsule(self->groups & mask,
               __builtin_mips5900_vsub(15, (Vec)world.w.quad, (Vec)world.y.quad, (Vec)world.w.quad),
               Part(&size, 0), axis, owner, number);
}

void CylinderSensor_setTransform(CylinderSensor *self, const Matrix *transform)
{
    /* matching device: copied as plain vectors, which keeps each load beside its store. */
    (Vec &)self->transform.parts[0] = (const Vec &)transform->x;
    (Vec &)self->transform.parts[4] = (const Vec &)transform->y;
    (Vec &)self->transform.parts[8] = (const Vec &)transform->z;
    (Vec &)self->transform.parts[12] = (const Vec &)transform->w;
}

void CylinderSensor_getTransform(CylinderSensor *self, Matrix *transform)
{
    /* matching device: copied as plain vectors, which keeps each load beside its store. */
    (Vec &)transform->x = (const Vec &)self->transform.parts[0];
    (Vec &)transform->y = (const Vec &)self->transform.parts[4];
    (Vec &)transform->z = (const Vec &)self->transform.parts[8];
    (Vec &)transform->w = (const Vec &)self->transform.parts[12];
}

/* Every sensor counts for the number, also those that are not in one of the groups: so it is the place in the set. */
s32 SensorList_submit(SensorList *self, Entity *owner, s32 mask, s32 number, s32 atModel)
{
    s32 count = 0;
    s32 relativeToModel = atModel & 0xFF;
    Sensor **i = self->first;
    /* matching device: the test stands behind the loop, without a copy in front of it. */
    goto test;
next:
    {
        Sensor *sensor = *i;
        s32 groups = sensor->groups;
        ++i;
        if (groups & mask) {
            ((SensorMethods *)sensor)->submit(self->model, owner, number, mask, relativeToModel);
            ++count;
        }
        ++number;
    }
test:
    if (i != self->last)
        goto next;
    return count;
}

/* The constructor of the vector; the allocator holds nothing. */
void vector_construct_Sensor(SensorVector *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->end = 0;
}

void vector_free_Sensor(SensorVector *self) throw()
{
    Sensor **first = self->first;
    if (self->end - first != 0)
        free(first);
}

void Sensor_destruct(Sensor *self)
{
    self->vtable = Sensor_vtable;
}

void Sensor_delete(Sensor *self)
{
    self->vtable = Sensor_vtable;
    _ZdlPv(self);
}

void Sensor_draw(Sensor *, AnimatedModel *, s32)
{
}

}

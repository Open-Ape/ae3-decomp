#ifndef GAME_SCREEN_SCREEN_SHOT_H
#define GAME_SCREEN_SCREEN_SHOT_H

/*
 * Two things that have nothing to do with each other stand in this original file:
 *
 *   1. Pictures of the screen, written to a file for the developers (screenShot_save, FineShot).
 *   2. Sensors: the volumes by which objects notice each other. Each model has a SensorSet with boxes, spheres and cylinders
 *      that move with its bones. In each frame an object enters them into the collision detector (SensorSet_submit), and others
 *      ask it which objects are at a place (FoundObjects). The detector itself is the original file collision_detector.
 */

#include "game/types.h"

struct Entity;
struct Matrix;
struct AnimatedModel;

/* ---- pictures of the screen ---- */

/* The head of a picture file. The pixels follow, three bytes each, 512 in a line. */
struct ShotHeader {
    s32 width, height;
    f32 aspect;                 /* height divided by width, as the television shows it: 0.75 or 0.5625 */
};

/* A picture file that is being written. The class name is from a text of the game. */
struct FileWriter {
    const char *name;           /* 0x00: 0 makes a name from the date and the time */
    s32 file;                   /* 0x04: number of the open file, -1 for none; then nothing is written */

    FileWriter() : name(0), file(-1) {}
};

/*
 * A picture with four times the width and height: 16 pictures of the scene, each moved by a quarter of a pixel, one after the
 * other in one file ("hrs"; an ordinary picture is "lrs"). One is taken in each frame.
 */
struct FineShot {
    s32 step;                   /* 0x00: 0 before the first picture, then how many were begun; -1 when nothing is going on */
    FileWriter writer;          /* 0x04 */

    FineShot() : step(-1) {}
};

enum { FINE_SHOT_PICTURES = 16 };

/* ---- sensors ---- */

/* What a sensor is for. The names are those of the shape files, where each can be "true" for a sensor. A search names the
 * groups it wants. */
enum SensorGroup {
    SENSOR_TOUCH = 0x01,
    SENSOR_DRAG = 0x02,
    SENSOR_DAMAGE = 0x04,
    SENSOR_GETYOU = 0x08,       /* probably: can be caught with the net ("getyou" is the catching) */
    SENSOR_SOLID = 0x10
};

enum SensorKind {
    SENSOR_BOX = 0,
    SENSOR_SPHERE = 1,
    SENSOR_CYLINDER = 2
};

/* The bits of the argument of SensorSet_draw. */
enum {
    SENSOR_DRAW_MAGENTA = 1,    /* 5 percent larger than the box */
    SENSOR_DRAW_CYAN = 2        /* 10 percent larger */
};

/* One volume of a model. An abstract class with a table of six virtual functions:
 * 0x00 destruct, 0x04 delete, 0x08 draw, 0x0C submit, 0x10 setTransform, 0x14 getTransform. */
struct Sensor {
    const void *vtable;         /* 0x00 */
    simd::Octaword name;        /* 0x10 */
    simd::Octaword node;        /* 0x30: the name of the bone it moves with */
    s32 kind;                   /* 0x50: SensorKind */
    s32 nodeIndex;              /* 0x54: -1 until the bone was looked up */
    s32 groups;                 /* 0x58: bits of SensorGroup */
};

/* std::vector<Sensor *> */
struct SensorVector {
    Sensor **first, **last, **end;
};

/* An iterator of the vector, and what is done with each sensor. */
struct SensorPlace {
    Sensor **current;
    Sensor *&operator*() const { return *current; }
    SensorPlace &operator++() { ++current; return *this; }
};

static inline bool operator!=(const SensorPlace &a, const SensorPlace &b) { return a.current != b.current; }

struct DeleteSensor {
    void operator()(Sensor *sensor) const;
};

extern "C" DeleteSensor deleteSensors(SensorPlace first, SensorPlace last, DeleteSensor function) throw();
extern "C" void vector_free_Sensor(SensorVector *) throw();

struct SensorList : SensorVector {
    AnimatedModel *model;       /* 0x0C */

    ~SensorList()
    {
        SensorPlace begin = { first }, end = { last };
        deleteSensors(begin, end, DeleteSensor());
        vector_free_Sensor(this);
    }
};

struct SensorListOwner {
    SensorList *list;

    ~SensorListOwner() { delete list; }
};

/* The sensors of one model. Model_getShapes returns that of a model and makes it on the first use. */
struct SensorSet : SensorListOwner {
    ~SensorSet();
};

/* An object that a search found. */
struct FoundObject {
    Entity *object;
    s32 sensor;                 /* the number of the sensor in the set of the object */
};

/* The result of a search: a constructor asks the collision detector. EntityHitList_destruct is the destructor. */
struct FoundObjects {
    FoundObject *entries;       /* 0x00 */
    s32 count;                  /* 0x04 */
    b8 found;                   /* 0x08 */
};

extern "C" {
/* Writes the picture on the screen to a file; name 0 takes the date and the time. Waits until it is done. */
void screenShot_save(const char *name);
/* The fine picture. No caller was found for these two. */
s32 fineShot_start();
void fineShot_update();                 /* once in each frame */
s32 FineShot_takeNext(FineShot *self);  /* returns 0 when all 16 are taken */

struct FileSystem *getFileSystem();
void FileWriter_open(FileWriter *self, u8 fine);
void FileWriter_grabScreen(FileWriter *self);
void FileWriter_write(FileWriter *self, const void *data, s32 size);

/* These find all objects with a sensor of one of the groups (bits of SensorGroup) at a place, except `ignored`. */
void FoundObjects_constructAtPoint(FoundObjects *self, u128 point, Entity *ignored, u8 groups);
void FoundObjects_constructInSphere(FoundObjects *self, u128 center, f32 radius, Entity *ignored, u8 groups);
void FoundObjects_constructOnLine(FoundObjects *self, u128 start, u128 end, Entity *ignored, u8 groups);
/* a sphere that moves from start to end */
void FoundObjects_constructInCapsule(FoundObjects *self, u128 start, u128 end, f32 radius, Entity *ignored, u8 groups);

/* The one collision detector lives as long as a stage. */
void collision_create();
void collision_destroy();
/* These enter a volume for this frame. The number is what a search returns as FoundObject::sensor. */
void collision_addBox(s32 groups, u128 center, const Matrix *rotation, u128 size, Entity *owner, s32 number);
void collision_addSphere(s32 groups, u128 center, f32 radius, Entity *owner, s32 number);
void collision_addCapsule(s32 groups, u128 start, f32 radius, u128 axis, Entity *owner, s32 number);
void collision_clear();
void collision_buildTree();             /* after the last volume was entered, before the first search */
void collision_draw(s32 tree);          /* for debugging; not 0: with the boxes of the tree */

void SensorSet_construct(SensorSet *self, AnimatedModel *model);
s32 SensorSet_getCount(SensorSet *self);
/* These return the number of the new sensor. */
s32 SensorSet_addBox(SensorSet *self, s32 groups, const simd::Octaword &name, const simd::Octaword &node, const Matrix &transform);
s32 SensorSet_addSphere(SensorSet *self, s32 groups, const simd::Octaword &name, const simd::Octaword &node, u128 sphere);
s32 SensorSet_addCylinder(SensorSet *self, s32 groups, const simd::Octaword &name, const simd::Octaword &node,
                          const Matrix &transform);
/* Enters the sensors of the groups in mask; the first one gets the number firstNumber. Returns how many. */
s32 SensorSet_submit(SensorSet *self, Entity *owner, s32 mask, s32 firstNumber);
s32 SensorSet_submitAtModel(SensorSet *self, Entity *owner, s32 mask, s32 firstNumber);
void SensorSet_draw(SensorSet *self, s32 colors);
/* The place of sensor i relative to its bone. A sphere only has a center. */
void SensorSet_setTransform(SensorSet *self, s32 i, const Matrix *transform);
void SensorSet_getTransform(SensorSet *self, s32 i, Matrix *transform);
const simd::Octaword *SensorSet_getName(SensorSet *self, s32 i);
}

#endif

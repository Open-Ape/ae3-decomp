#ifndef GAME_COLLISION_SHAPES_H
#define GAME_COLLISION_SHAPES_H

/*
 * The files with the shapes of the models: "chx" (XML) and "chb" (the same, already in binary form). For each model they list
 *
 *   <sensor name="..." parent="bone" prim="sphere" damage="true" touch="true"> <transform>16 numbers</transform> </sensor>
 *   <mark name="..." parent="bone"> ... </mark>
 *
 * A sensor is a shape that objects can hit (object_shapes.h; the attributes set to "true" are its uses, ShapeUse), a mark a
 * point with a name at which effects or gadgets are attached. The loader reads the files when it finds them in an archive;
 * whoever makes a model gives it the shapes with ShapeFiles_applyTo.
 *
 * ChxNode and ChxNodeAlloc are original names, from the text that is handed to the memory manager.
 */

#include "game/collision/collision_detector.h"

enum ChxNodeKind {
    CHX_BOX = 0,                /* also a sensor whose prim is neither sphere nor cylinder */
    CHX_SPHERE = 1,             /* the first row of the matrix is as long as the radius */
    CHX_CYLINDER = 2,
    CHX_MARK = 3,
    CHX_BOUNDS = 4              /* only in chb files: the box around the whole model */
};

/* One entry of a file. 0x90 bytes. */
struct ChxNode {
    simd::Octaword name;
    simd::Octaword parent;      /* 0x20: the bone that carries it */
    simd::Vector place[4];      /* 0x40: a matrix, seen from the bone */
    s32 kind;                   /* 0x80: ChxNodeKind */
    s32 uses;                   /* 0x84: ShapeUse; not set for a mark */
    s32 unused_88[2];
};

/* std::vector<ChxNode, ChxNodeAlloc<ChxNode> >. */
struct ChxNodeList {
    s32 allocator;
    ChxNode *first, *last, *limit;
};

/* A read file. 0x40 bytes. */
struct ShapeFile {
    simd::Octaword name;
    const char *data;           /* 0x20 */
    ChxNodeList nodes;          /* 0x24 */
};

/* A file in the table; its number leads to it, too. */
struct ShapeFileEntry {
    s32 number;
    ShapeFile *file;
    s32 unused_08[2];
    simd::Octaword name;        /* 0x10 */
};

/* The numbers of the files. */
struct ShapeFileNumbers {
    ShapeFileEntry **entries;   /* by their numbers; 0: the number is free */
    s32 *freeNumbers;           /* from count on: the numbers that are free */
    s32 count;                  /* how many files there are */
    s32 capacity;               /* 0x0C */
};

/* Room for 64 files. */
struct ShapeFileTable {
    s32 byName;                 /* a table by names (NameMap_construct) */
    BlockPool pool;             /* 0x04: the entries */
    ShapeFileNumbers numbers;   /* 0x14 */
};

/* All read files. */
struct ShapeFiles {
    ShapeFileTable *table;

    ShapeFiles();
};

/* A sphere and a box around a model, both seen from the model. */
struct ModelBounds {
    simd::Vector sphere;        /* w is the radius */
    simd::Vector low, high;     /* 0x10: the corners of the box */
};

struct BoundedModel;

extern "C" {
void ModelBounds_clear(ModelBounds *self);
/* The sphere through the corners of the box. */
void ModelBounds_updateSphere(ModelBounds *self);

ShapeFiles *getShapeFiles();
/* Reads a file; if there is one with this name already, nothing happens. Returns its number. The data must stay. */
s32 ShapeFiles_add(ShapeFiles *self, const simd::Octaword *name, const char *data, s32 size);
s32 ShapeFiles_find(ShapeFiles *self, const simd::Octaword *name);      /* its number, or -1 */
s32 ShapeFiles_remove(ShapeFiles *self, const simd::Octaword *name);    /* 0: there is none */
s32 ShapeFiles_removeNumber(ShapeFiles *self, s32 number);
/* Gives a model all shapes, marks and bounds of the file with this name. 0: there is none. */
s32 ShapeFiles_applyTo(ShapeFiles *self, const simd::Octaword *name, BoundedModel *model);
u8 ShapeFiles_applyNumberTo(ShapeFiles *self, s32 number, BoundedModel *model);
}

#endif

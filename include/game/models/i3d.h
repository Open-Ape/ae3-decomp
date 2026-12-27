#ifndef GAME_MODELS_I3D_H
#define GAME_MODELS_I3D_H

/*
 * The data of the graphics library (names in the executable: I3dManager, I3dRender, I3mPosture_s), as far as the model code
 * of the game touches it: matrices, postures, the tree of nodes of a model, and motions. The files of a model and of a motion
 * are used where they were loaded; the structs with "Data" in their name describe parts of such a file.
 *
 * Only I3mPosture_s is an original name.
 */

#include "game/types.h"

struct Matrix;

extern "C" {
/* The constructor of Matrix. It does nothing visible: the matrix is not set to anything. */
void Matrix_construct(void *matrix) throw();
}

/* Four rows: the axes x, y and z of the new space and its origin. A point is multiplied from the right: (a * b) first does b. */
struct Matrix {
    simd::Vector row[4];

    Matrix() throw() { Matrix_construct(this); }
};

/* How one node of a model stands to its parent. Motions are made of these. */
struct I3mPosture_s {
    simd::Vector position;      /* 0x00 */
    simd::Vector rotation;      /* 0x10: a quaternion */
    simd::Vector scale;         /* 0x20: x, y and z; 1 = as it was made */
};

/* The kinds of values that I3dMotion::sample writes: 0x111 stands for all three in every call of the game. */
enum { POSTURE_ALL = 0x111 };

/* One node in the file of a model. */
struct I3dNodeData {
    const s16 *parent;          /* 0x00: the number of its parent; negative: none */
    s32 unknown_04[3];
};

/* The tree of nodes in the file of a model. */
struct I3dTreeData {
    u8 unknown_00[0x34];
    u32 nodeCount : 24;         /* 0x34 */
    u32 unknown_37 : 8;
    const I3dNodeData *nodes;   /* 0x38 */
};

/* The poses and names of the nodes in the file of a model. I3dModelData_getNodeName looks a name up. */
struct I3dPoseData {
    u8 unknown_00[0x10];
    const Matrix *local;        /* 0x10: each node to its parent, as the model was built */
    u8 unknown_14[8];
    const u16 *nameKeys;        /* 0x1C: the node of each name */
    const char **names;         /* 0x20 */
    u8 unknown_24[0x2E - 0x24];
    u16 nameCount;              /* 0x2E */
};

/* The file of a model. */
struct I3dModelData {
    u8 unknown_00[0x10];
    struct Tables {
        I3dPoseData *pose;      /* 0x00 */
        s32 unknown_04;
        I3dTreeData *tree;      /* 0x08 */
    } tables;                   /* 0x10 */
};

/* A model at one level of detail. An object has an array of them, the finest first, each for a range of distances. */
struct I3dModel {
    bool unknown_00;            /* 0x00: set when the model is given */
    I3dModelData *data;         /* 0x04 */
    s32 unknown_08[2];
    simd::Octaword name;        /* 0x10: the name of the object that uses it */
    f32 nearDistance;           /* 0x30: it is drawn from this distance to the camera on, */
    f32 farDistance;            /* 0x34: up to this one */
    s32 unknown_38[2];
    Matrix unknown_40;
};                              /* 0x80 */

/*
 * A motion that can be sampled: a file of tracks, each for the node with the same name. I3dMotionHandle_construct makes one from
 * the number of the motion; the object is only a small view of the file, made for one use and deleted after it.
 */
struct I3dMotion {
    virtual ~I3dMotion() throw();                                       /* 0x00, 0x04 */
    virtual void *getData() throw();                                    /* 0x08 */
    virtual s32 getTrackCount() throw();                                /* 0x0C */
    virtual s32 findTrack(const char *name) throw();                    /* 0x10 */
    virtual const simd::Octaword *getTrackName(s32 track) throw();      /* 0x14 */
    virtual f32 getLength() throw();                                    /* 0x18: seconds */
    /* Writes one posture for each track. time in seconds, parts: POSTURE_ALL. */
    virtual void sample(I3mPosture_s *out, s32 parts, f32 time) throw(); /* 0x1C */
    /* Mixes the postures of another motion into those in out. share: what stays of those in out, 1 = all. */
    virtual void blendInto(s32 motionId, I3mPosture_s *out, s32 parts, f32 time, f32 share) throw(); /* 0x20 */
};

/* Owns a view of a motion for the time of one function. */
struct I3dMotionHandle {
    I3dMotion *motion;

    I3dMotionHandle(u32 motionId);
    I3dMotionHandle(const I3dMotionHandle &);
    ~I3dMotionHandle() { delete motion; }
};

struct MotionTable;             /* all motions that are loaded: game/models/motion_nodes.h */

extern "C" {
/* The view of a motion. Every number is -1 (no motion) or comes from MotionTable_find. */
I3dMotionHandle I3dMotionHandle_construct(u32 motionId) throw();
MotionTable *getMotionTable() throw();
/* The number of the motion with this name, -1 if it is not loaded. */
s32 MotionTable_find(MotionTable *table, const simd::Octaword *name) throw();

/* The model of an object at this level of detail. */
I3dModel *Model_getLevel(void *object, s32 level) throw();
s32 I3dModel_getNodeCount(I3dModel *model) throw();                     /* how many nodes it has */
const char *I3dModel_getNodeName(I3dModel *model, s32 node) throw();   /* the name of a node */
const char *I3dModelData_getNodeName(I3dModelData *data, s32 node) throw(); /* the same from the file */

/* The local matrices of a model as it was built. */
s32 I3dModelData_getLocalMatrices(I3dModelData *data, Matrix *local) throw();
/* From the local matrices to those in the space of the model. */
void I3dModelData_composeMatrices(I3dModelData *data, Matrix *model, const Matrix *local) throw();
/* Turns postures into matrices. targets[0] is their number; the matrix of posture i goes to node targets[i + 1], and nowhere
 * if that is 0xFFFF. */
void I3dPosture_fillMatrices(const I3mPosture_s *postures, Matrix *local, const u16 *targets) throw();

/* Between two rotations and between two vectors: share is the part of a. */
void I3dQuaternion_slerp(simd::Vector *out, const simd::Vector *a, const simd::Vector *b, f32 share) throw();
void vu0_interpolateVectors(simd::Vector *out, const simd::Vector *a, const simd::Vector *b, f32 share) throw();

/* out = a * b */
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
/* The inverse of a matrix. */
Matrix *Matrix_invert(Matrix *out, const Matrix *matrix);

/* Memory for the graphics library, in whole blocks of MemoryManager_getAlignment() = 128 bytes. The two texts are for messages. */
void *MemoryManager_allocate(u32 size, const char *what, const char *function) throw();
void MemoryManager_free(void *memory) throw();
s32 MemoryManager_getAlignment() throw();
}

#endif

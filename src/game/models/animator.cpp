/*
 * Plays and mixes the motions of a model and works out the matrices of its nodes: Animator with its helpers AnimBlender and
 * AnimLayer. Behind it stand two smaller things: the reading of option texts for sequences of motions (AnimOptions,
 * AnimSequences), and the nodes that the program moves instead of a motion (AnimSim and the classes below it).
 *
 * include/game/models/animator.h explains the classes. Rotations of this file are in radians.
 */
#include "game/models/animator.h"
#include "game/models/animator_postures.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Floats Floats;
typedef simd::Vector Vector;
typedef int Ints __attribute__((vector_size(16)));
typedef long long Longs __attribute__((vector_size(16)));

/* The model of an object in the scene, as far as the animator uses it: the object that owns the animator. */
struct DrawnObject {
    u8 unknown_00[0x40];
    s32 lodCount;               /* 0x40: how many levels of detail it has */
    u8 unknown_44[0x10C - 0x44];
    void *remora;               /* 0x10C: another model that hangs on it and moves with its nodes, or 0 */
};

enum {
    NO_NODE = 0xFFFF            /* in lists of nodes */
};

extern "C" {
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
s32 strncmp(const char *, const char *, u32);
s32 islower(s32);
s32 isdigit(s32);
f32 fastSin(f32);
f32 fastCos(f32);
simd::Octaword Octaword_fromText(const char *text) throw();

/* Vectors: from four numbers, from three elements of one and a number, with one element changed; and a random unit vector. */
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
s128 simd_withW(s128 vector, f32 w);
u128 simd_Vector_with(u128 vector, s32 index, f32 value);
u128 randomDirectionInSpace();
/* The matrix of a turn that is given as a quaternion. */
Matrix *Matrix_fromQuaternion(Matrix *out, s128 quaternion);
Matrix makeFacingMatrix(s128 position, s128 direction, s128 scale);

/* Drawing for debugging: constructor, two settings, something of a size at a point, a line, the axes of a matrix. */
struct DebugDraw;
void DbgDraw_construct(DebugDraw *self);
void DbgDraw_setDepthWrite(DebugDraw *self, s32);
void DbgDraw_setDepthTest(DebugDraw *self, s32);
void DbgDraw_addMarker(DebugDraw *self, u128 position, u128 color, f32 size);
void DbgDraw_addLine(DebugDraw *self, u128 from, u128 fromColor, u128 to, u128 toColor);
void DbgDraw_addAxes(DebugDraw *self, const Matrix *matrix);
extern u128 D_00649110, D_00649120, D_00649230;     /* colors */

/* Tells the model that hangs on an object that the nodes may be others now (RemoraObjectImpl::updateAnim). */
void RemoraObject_updateAnim(void *remora) throw();

extern f32 game_pictureTime;          /* the length of a frame in seconds */

s8 animLabel_letter(s8 letter) throw();
s32 animLabel_equal(const char *a, const char *b) throw();
void AnimLayer_free(AnimLayer *self) throw();
void AnimLayer_reserve(AnimLayer *self, s32 count) throw();
void AnimLayer_setMotion(AnimLayer *self, s32 motionId, Animator *animator, u16 *drivenNodes) throw();
void AnimBlender_setFirstMotion(AnimBlender *self, s32 motionId) throw();
void AnimBlender_addMotion(AnimBlender *self, s32 motionId) throw();
void LodHndl_reserveNodes(Animator::LodHndl *self, s32 count) throw();
Matrix *LodHndl_fillModelMtxArray(Animator::LodHndl *self, const Matrix *finest) throw();
void Animator_reset(Animator *self) throw();
void Animator_reserveNodeOfTrack(Animator *self, s32 count) throw();
void Animator_freeNodeOfTrack(Animator *self) throw();
void Animator_reserveDrivenNodes(Animator *self, s32 count) throw();
void Animator_freeDrivenNodes(Animator *self) throw();
void Animator_addSimulation(Animator *self, AnimSim *simulation) throw();
void Animator_invalidatePosture(Animator *self) throw();
void Animator_invalidateLocalMtx(Animator *self) throw();
void Animator_invalidateModelMtx(Animator *self) throw();
s32 NodeSet_find(const Animator::NodeSet *self, const simd::Octaword *name) throw();
void NodeSet_addNode(Animator::NodeSet *self, const simd::Octaword *name, const simd::Octaword *parent,
                     const Matrix *local) throw();
void NodeSet_makeModelMtxArray(const Animator::NodeSet *self, Matrix *model, const Matrix *local) throw();

/* ---- AnimLayer ---- */

void AnimLayer_free(AnimLayer *self)
{
    delete[] self->targets;
    self->targets = 0;
    self->capacity = 0;
}

/* Makes room for so many targets; those from before are lost. */
void AnimLayer_reserve(AnimLayer *self, s32 count)
{
    if (self->capacity < count) {
        AnimLayer_free(self);
        self->targets = new AnimLayer::Target[count];
        self->capacity = count;
    }
}

}

AnimLayer::~AnimLayer()
{
    AnimLayer_free(this);
}

extern "C" {

void AnimLayer_clear(AnimLayer *self)
{
    AnimLayer_free(self);
    self->targets = 0;
    self->motionId = -1;
}

/*
 * Finds the node for each track of the motion. drivenNodes is shared by all layers: a node that is in it already gets a mixture,
 * the others are entered and get the posture as it is.
 */
void AnimLayer_setMotion(AnimLayer *self, s32 motionId, Animator *animator, u16 *drivenNodes)
{
    self->motionId = motionId;
    I3dMotionHandle handle = I3dMotionHandle_construct(motionId);
    s32 trackCount = handle.motion->getTrackCount();
    AnimLayer_reserve(self, trackCount + 1);
    for (s32 i = 0; i < trackCount; ++i) {
        s32 node = Animator_lookUpNode(animator, handle.motion->getTrackName(i), 0);
        self->targets[i].node = node;
        if (node >= 0) {
            self->targets[i].mixes = drivenNodes[node + 1] != NO_NODE;
            drivenNodes[node + 1] = node;
        } else {
            self->targets[i].mixes = -1;
        }
    }
}

/* Samples the motion at this time and mixes it into `out`, which has one posture for each node. keep is the share of what stands
 * there already. `sampled` is space for one posture for each track. */
void AnimLayer_mix(AnimLayer *self, I3mPosture_s *out, I3mPosture_s *sampled, s32 parts, f32 time, f32 keep)
{
    I3dMotionHandle handle = I3dMotionHandle_construct(self->motionId);
    s32 trackCount = handle.motion->getTrackCount();
    handle.motion->sample(sampled, parts, time);
    for (s32 i = 0; i < trackCount; i++) {
        s32 node = self->targets[i].node;
        if (node >= 0) {
            if (self->targets[i].mixes == 0) {
                out[node] = sampled[i];
            } else {
                I3mPosture_s *to = &out[node];
                I3mPosture_s *from = &sampled[i];
                if (self->parts & ANIM_ROTATION)
                    I3dQuaternion_slerp(&to->rotation, &to->rotation, &from->rotation, keep);
                if (self->parts & ANIM_POSITION)
                    vu0_interpolateVectors(&to->position, &to->position, &from->position, keep);
                if (self->parts & ANIM_SCALE)
                    vu0_interpolateVectors(&to->scale, &to->scale, &from->scale, keep);
            }
        }
    }
}

/* ---- AnimBlender ---- */

/* Begins a new mixture with one motion. No node is moved by an earlier layer now. */
void AnimBlender_setFirstMotion(AnimBlender *self, s32 motionId)
{
    self->layerCount = 1;
    Animator_reserveDrivenNodes(self->animator, self->nodeCount + 1);
    u16 *drivenNodes = self->animator->drivenNodes.entries;
    drivenNodes[0] = self->nodeCount;
    for (s32 i = 0; i < self->nodeCount; i++)
        drivenNodes[i + 1] = NO_NODE;
    AnimLayer_setMotion(&self->layers[0], motionId, self->animator, drivenNodes);
}

}

AnimBlender::AnimBlender(Animator *owner, s32 firstMotion) : animator(owner)
{
    layerCount = 1;
    nodeCount = animator->nodeSet.count;
    AnimBlender_setFirstMotion(this, firstMotion);
}

extern "C" {

void AnimBlender_addMotion(AnimBlender *self, s32 motionId)
{
    AnimLayer_setMotion(&self->layers[self->layerCount++], motionId, self->animator, self->animator->drivenNodes.entries);
}

}

static inline s32 max(s32 a, s32 b)
{
    s128 t;
    /* matching device: the packed maximum and the move of its low word. */
    asm("pmaxw %0,%1,%2" : "=r"(t) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=r"(a) : "r"(t));
    return a;
}

void AnimBlender::getMotion(I3mPosture_s *out, float time0, float time1, float keep, int parts)
{
    I3dMotionHandle first = I3dMotionHandle_construct(layers[0].motionId);
    I3dMotionHandle second = I3dMotionHandle_construct(layers[1].motionId);
    s32 count = max(first.motion->getTrackCount(), second.motion->getTrackCount());
    bool small = count <= SCRATCH_POSTURES;
    I3mPosture_s *postures = takePostures(small, count, __PRETTY_FUNCTION__);
    AnimLayer_mix(&layers[0], out, postures, parts, time0, keep);
    AnimLayer_mix(&layers[1], out, postures, parts, time1, keep);
    givePostures(small, postures);
}

/* The other AnimBlender::getMotion is in animator/AnimBlender_getMotion.cpp. */

/* ---- Animator::LodHndl ---- */

extern "C" {

/* Copies the matrices of the nodes that this level has from those of the finest one. Called whenever the level is drawn. */
Matrix *LodHndl_fillModelMtxArray(Animator::LodHndl *self, const Matrix *finest)
{
    for (s32 i = 0; i < self->indexCapacity; i++) {
        if (self->nodes[i] != NO_NODE)
            self->modelMtx[i] = finest[self->nodes[i]];
    }
    return self->modelMtx;
}

void LodHndl_reserveNodes(Animator::LodHndl *self, s32 count)
{
    if (self->indexCapacity < count) {
        delete[] self->nodes;
        self->nodes = new u16[count];
        self->indexCapacity = count;
    }
}

}

void Animator::LodHndl::reserveModelMtxArray(int count)
{
    if (modelMtxCapacity < count) {
        MemoryManager_free(modelMtx);
        modelMtx = (Matrix *)MemoryManager_allocate(count * sizeof(Matrix), "LodHndl Model Matrix", __PRETTY_FUNCTION__);
        modelMtxCapacity = count;
    }
}

Animator::LodHndl::~LodHndl()
{
    delete[] nodes;
    MemoryManager_free(modelMtx);
}

/* ---- Animator: making and ending ---- */

/* matching device: vf0 is the constant (0, 0, 0, 1) of the vector unit. */
register Floats vf0 asm("vf0");

/* matching device: the rows of a matrix with the types that the shuffles return; the order of the stores depends on it. */
struct IdentityRows {
    Ints x;
    Longs y;
    Ints z, w;
};

/* matching device: Animator with the rows of its matrix as single fields of these types and its pointers as numbers, only for
 * Animator_reset. The names are those of Animator. */
struct AnimatorFields {
    s32 postureReady, localReady, modelReady, motionCount;
    s32 motionIds[4];
    f32 weights[4];
    s32 times[4];
    s32 parts[4];
    s32 playMode, playStep;
    bool unknown_58, initialized;
    s32 postureCapacity, postures, localMtxCapacity, localMtx, modelMtxCapacity, modelMtx;
    u8 unused_74[12];
    Ints worldX;
    Longs worldY;
    Ints worldZ, worldOrigin;
    u8 nodeSet[0x20];
    Matrix lastWorld;
    s32 trackCapacity, trackNodes, drivenCapacity, drivenNodes;
    s32 lods, blender;
};

extern "C" {

/* Sets the fields to the state without a motion and without arrays, with the identity as the place in the world. Only the
 * constructor calls this. */
void Animator_reset(Animator *animator)
{
    AnimatorFields *self = (AnimatorFields *)animator;
    IdentityRows copy, rows;
    Matrix_construct(&rows);
    Longs zero = (Longs)(u128)0;
    Longs lastRow = __builtin_mips5900_pcpyud(zero, (Longs)__builtin_mips5900_prot3w((Ints)vf0));
    Longs y = __builtin_mips5900_pcpyud(lastRow, zero);
    self->postureReady = 0;
    s32 *slot = (s32 *)self;
    self->localReady = 0;
    self->modelReady = 0;
    self->motionCount = 0;
    self->worldY = y;
    Ints x = __builtin_mips5900_prot3w((Ints)y);
    /* matching device: the third and fourth rows are held in the original registers t4 and t7. */
    register Ints z asm("t4") = __builtin_mips5900_prot3w(x);
    /* matching device: empty links chain the second row to the third. They emit nothing and only make the scheduler start the
     * row store and both rotates before the clears that follow. */
    asm("" : "+r"(y));
    asm("" : "+r"(y));
    asm("" : "+r"(z) : "r"(y));
    asm("" : "+r"(z));
    asm("" : "+r"(z));
    asm("" : "+r"(z));
    asm("" : "+r"(z));
    self->postureCapacity = 0;
    rows.y = y;
    s32 left = 3;
    self->postures = 0;
    self->worldZ = z;
    register Ints w asm("t7") = (Ints)lastRow;
    self->worldOrigin = w;
    self->worldX = x;
    self->localMtxCapacity = 0;
    rows.w = w;
    rows.x = x;
    rows.z = z;
    copy.x = x;
    copy.y = y;
    copy.z = z;
    copy.w = w;
    self->localMtx = 0;
    self->modelMtxCapacity = 0;
    self->modelMtx = 0;
    self->blender = 0;
    self->trackCapacity = 0;
    self->drivenCapacity = 0;
    self->trackNodes = 0;
    self->drivenNodes = 0;
    self->lods = 0;
    /* matching device: keep the rows live past their stores, so no store is moved up as a last use. */
    asm("" : : "r"(x), "r"(z), "r"(w), "r"(y));
    /* matching device: one pointer to the whole object goes through the four slots: motionIds, times, weights and parts. */
    do {
        slot[4] = -1;
        slot[12] = 0;
        ((f32 *)slot)[8] = 1.0f;
        slot[16] = ANIM_ALL;
        slot++;
    } while (--left >= 0);
    self->initialized = false;
    self->unknown_58 = false;
}

/* Makes the arrays and fills the matrices with those of the model as it was built. The functions that need the arrays call this
 * if it has not been done, so a model without a motion does without them. */
void Animator_initialize(Animator *self)
{
    s32 count = I3dModel_getNodeCount(self->model);
    I3dModelData *data = self->model->data;
    self->reservePostureArray(count);
    self->reserveLocalMtxArray(count);
    self->reserveModelMtxArray(count);
    I3dModelData_getLocalMatrices(data, self->localMtx);
    I3dModelData_composeMatrices(data, self->modelMtx, self->localMtx);
    self->initialized = true;
}

}

/* matching device: the fields are written through the owner, whose address the compiler then uses for all of them. */
inline Animator::NodeSet::NodeSet(Animator *owner)
{
    owner->nodeSet.animator = owner;
    owner->nodeSet.count = 0;
    owner->nodeSet.capacity = 0;
    owner->nodeSet.hasHistory = false;
    owner->nodeSet.nodes = 0;
    owner->nodeSet.localTransform = 0;
    owner->nodeSet.history = 0;
}

/* Takes the names and parents of the nodes from the finest level of the object's model, which must be loaded. */
Animator::Animator(void *owner) : nodeSet(this)
{
    NodeSet *set = &nodeSet;
    object = owner;
    simulations = 0;
    Animator_reset(this);
    model = Model_getLevel(owner, 0);
    s32 count = I3dModel_getNodeCount(model);
    set->reserve(count);
    nodeSet.count = count;
    I3dModelData *data = model->data;
    I3dModelData::Tables *tables = &data->tables;
    for (s32 i = 0; i < count; ++i) {
        const I3dNodeData *node = tables->tree->nodes;
        node += i;
        const s16 *parent = node->parent;
        nodeSet.nodes[i].name = Octaword_fromText(I3dModelData_getNodeName(data, i));
        nodeSet.nodes[i].parent = *parent;
    }
    Animator_reserveDrivenNodes(this, count + 1);
    u16 *driven = drivenNodes.entries;
    driven[0] = count;
    for (s32 i = 0; i < count; i++)
        driven[i + 1] = NO_NODE;
    postureReady = 2;
    modelReady = localReady = 1;
    playStep = playMode = 0;
}

extern "C" {

/* A coarser level can have nodes that the finest one does not have; they keep the matrix that is in their array. */
void Animator_connectLod(Animator *self, s32 level)
{
    if (!self->initialized)
        Animator_initialize(self);
    Animator::LodHndl **lods = &self->lods;
    I3dModel *model = Model_getLevel(self->object, level);
    s32 finestCount = self->nodeSet.count;
    s32 count = I3dModel_getNodeCount(model);
    if (!*lods)
        *lods = new Animator::LodHndl[2];
    if (finestCount < count) {
        self->reserveLocalMtxArray(count);
        self->reserveModelMtxArray(count);
    }
    LodHndl_reserveNodes(&self->lods[level - 1], count);
    self->lods[level - 1].reserveModelMtxArray(count);
    u16 *node = self->lods[level - 1].nodes;
    for (s32 i = 0; i < count; ++i, ++node) {
        *node = NO_NODE;
        simd::Octaword name = Octaword_fromText(I3dModel_getNodeName(model, i));
        s32 found = Animator_lookUpNode(self, &name, 0);
        if (found >= 0)
            *node = found;
    }
}

}

Animator::~Animator()
{
    Animator_freeNodeOfTrack(this);
    Animator_freeDrivenNodes(this);
    MemoryManager_free(postures);
    MemoryManager_free(localMtx);
    MemoryManager_free(modelMtx);
    delete[] lods;
    delete blender;
    delete simulations;
}

/* ---- Animator: its arrays ---- */

/* The number of elements that fit into the blocks that `count` of them need. */
static inline s32 fillBlocks(s32 count, s32 size, s32 blockSize)
{
    s32 blocks = (count * size + blockSize - 1) / blockSize;
    return blocks * blockSize / size;
}

extern "C" {

/* These two keep the entries from before. */
void Animator_reserveNodeOfTrack(Animator *self, s32 count)
{
    if (self->nodeOfTrack.capacity < count) {
        s32 capacity = fillBlocks(count, sizeof(u16), 16);
        u16 *entries = new u16[capacity];
        if (self->nodeOfTrack.entries) {
            memcpy(entries, self->nodeOfTrack.entries, self->nodeOfTrack.capacity * sizeof(u16));
            delete[] self->nodeOfTrack.entries;
        }
        self->nodeOfTrack.entries = entries;
        self->nodeOfTrack.capacity = capacity;
    }
}

void Animator_freeNodeOfTrack(Animator *self)
{
    delete[] self->nodeOfTrack.entries;
    self->nodeOfTrack.entries = 0;
}

void Animator_reserveDrivenNodes(Animator *self, s32 count)
{
    if (self->drivenNodes.capacity < count) {
        s32 capacity = fillBlocks(count, sizeof(u16), 16);
        u16 *entries = new u16[capacity];
        if (self->drivenNodes.entries) {
            memcpy(entries, self->drivenNodes.entries, self->drivenNodes.capacity * sizeof(u16));
            delete[] self->drivenNodes.entries;
        }
        self->drivenNodes.entries = entries;
        self->drivenNodes.capacity = capacity;
    }
}

void Animator_freeDrivenNodes(Animator *self)
{
    delete[] self->drivenNodes.entries;
    self->drivenNodes.entries = 0;
}

}

void Animator::reservePostureArray(int count)
{
    if (postureCapacity < count) {
        if (postures)
            MemoryManager_free(postures);
        count = fillBlocks(count, sizeof(I3mPosture_s), MemoryManager_getAlignment());
        I3mPosture_s *array = (I3mPosture_s *)MemoryManager_allocate(count * sizeof(I3mPosture_s), "Posture Array", __PRETTY_FUNCTION__);
        postureCapacity = count;
        postures = array;
        Animator_invalidatePosture(this);
    }
}

void Animator::reserveLocalMtxArray(int count)
{
    if (localMtxCapacity < count) {
        if (localMtx)
            MemoryManager_free(localMtx);
        count = fillBlocks(count, sizeof(Matrix), MemoryManager_getAlignment());
        Matrix *array = (Matrix *)MemoryManager_allocate(count * sizeof(Matrix), "Local Mtx Array", __PRETTY_FUNCTION__);
        localMtxCapacity = count;
        localMtx = array;
        Animator_invalidateLocalMtx(this);
    }
}

void Animator::reserveModelMtxArray(int count)
{
    if (modelMtxCapacity < count) {
        if (modelMtx)
            MemoryManager_free(modelMtx);
        Matrix *array = (Matrix *)MemoryManager_allocate(count * sizeof(Matrix), "Model Mtx Array", __PRETTY_FUNCTION__);
        modelMtxCapacity = count;
        modelMtx = array;
        Animator_invalidateModelMtx(this);
    }
}

/* ---- Animator: its nodes ---- */

extern "C" {

s32 Animator_findNode(Animator *self, const simd::Octaword *name)
{
    return NodeSet_find(&self->nodeSet, name);
}

Animator::Node *Animator_getNode(Animator *self, s32 node)
{
    return &self->nodeSet.nodes[node];
}

s32 Animator_lookUpNode(Animator *self, const simd::Octaword *name, s32)
{
    return Animator_findNode(self, name);
}

s32 Animator_getNodeCount(Animator *self)
{
    return self->nodeSet.count;
}

simd::Octaword Animator_getNodeName(Animator *self, s32 node)
{
    const Animator::Node &found = self->nodeSet.nodes[node];
    return found.name;
}

}

/* ---- Animator: its motions ---- */

/* What all functions that give the animator new motions do at the end: everything has to be worked out again. */
static inline void useBlender(Animator *self)
{
    s32 count = self->blender->nodeCount;
    Animator_reserveNodeOfTrack(self, count + 1);
    self->nodeOfTrack.entries[0] = count;
    self->reservePostureArray(count);
    self->postureReady = 0;
    self->localReady = 0;
    self->modelReady = 0;
    void *remora = ((DrawnObject *)self->object)->remora;
    if (remora)
        RemoraObject_updateAnim(remora);
}

static inline void beginBlender(Animator *self, s32 motionId)
{
    if (!self->blender)
        self->blender = new AnimBlender(self, motionId);
    else
        AnimBlender_setFirstMotion(self->blender, motionId);
}

/* The node of a track, or NO_NODE if the model has none. */
static inline void setNode(Animator::NodeList &list, s32 track, s32 node)
{
    s32 offset = track * sizeof(s16);
    s16 *entry = (s16 *)(offset + (s32)list.entries) + 1;
    /* matching device: the address of the entry is worked out before the test. */
    asm("" : "+r"(entry));
    s32 value = node;
    if (node < 0) {
        value = -1;
        /* matching device: the constant stays the signed -1. */
        asm("" : "+r"(value));
    }
    *entry = value;
}

extern "C" {

/* Plays one motion from its beginning. This way needs no blender: the postures of the tracks are copied to the nodes. */
void Animator_setMotion(Animator *self, s32 motionId)
{
    if (!self->initialized)
        Animator_initialize(self);
    Animator_setTime(self, 0, 0.0f);
    Animator_setWeight(self, 0, 1.0f);
    self->motionIds[0] = motionId;
    self->motionCount = 1;

    I3dMotionHandle handle = I3dMotionHandle_construct(motionId);
    s32 trackCount = handle.motion->getTrackCount();
    self->reservePostureArray(trackCount);
    Animator_reserveNodeOfTrack(self, trackCount + 1);
    self->nodeOfTrack.entries[0] = trackCount;
    Animator_reserveDrivenNodes(self, self->nodeSet.count + 1);
    u16 *drivenNodes = self->drivenNodes.entries;
    s32 nodeCount = self->nodeSet.count;
    drivenNodes[0] = nodeCount;
    for (s32 i = 0; i < nodeCount; ++i)
        drivenNodes[i + 1] = NO_NODE;

    for (s32 i = 0; i < trackCount; ++i) {
        simd::Octaword name = *handle.motion->getTrackName(i);
        s32 node = Animator_findNode(self, &name);
        setNode(self->nodeOfTrack, i, node);
        if (node >= 0)
            self->drivenNodes.entries[node + 1] = node;
    }

    DrawnObject *object = (DrawnObject *)self->object;
    if (object->remora)
        RemoraObject_updateAnim(object->remora);
    for (s32 level = 1; level < ((DrawnObject *)self->object)->lodCount; ++level)
        Animator_connectLod(self, level);
    self->postureReady = 0;
    self->localReady = 0;
    self->modelReady = 0;
}

void Animator_setMotionByName(Animator *self, const simd::Octaword *name)
{
    Animator_setMotion(self, MotionTable_find(getMotionTable(), name));
}

void Animator_set2Motions(Animator *self, s32 first, s32 second, f32 weight)
{
    if (!self->initialized)
        Animator_initialize(self);
    self->motionCount = 2;
    self->motionIds[0] = first;
    self->motionIds[1] = second;
    Animator_setTime(self, 0, 0.0f);
    Animator_setTime(self, 1, 0.0f);
    Animator_setWeight(self, 1, weight);
    beginBlender(self, first);
    AnimBlender_addMotion(self->blender, second);
    useBlender(self);
}

void Animator_set3Motions(Animator *self, s32 first, s32 second, s32 third)
{
    if (!self->initialized)
        Animator_initialize(self);
    self->motionCount = 3;
    self->motionIds[0] = first;
    self->motionIds[1] = second;
    self->motionIds[2] = third;
    for (s32 i = 0; i < 3; i++) {
        Animator_setTime(self, i, 0.0f);
        Animator_setWeight(self, i, 0.0f);
    }
    beginBlender(self, first);
    AnimBlender_addMotion(self->blender, second);
    AnimBlender_addMotion(self->blender, third);
    useBlender(self);
}

void Animator_set4Motions(Animator *self, s32 first, s32 second, s32 third, s32 fourth)
{
    if (!self->initialized)
        Animator_initialize(self);
    self->motionCount = 4;
    self->motionIds[0] = first;
    self->motionIds[1] = second;
    self->motionIds[2] = third;
    self->motionIds[3] = fourth;
    for (s32 i = 0; i < 4; i++) {
        Animator_setTime(self, i, 0.0f);
        Animator_setWeight(self, i, 0.0f);
    }
    beginBlender(self, first);
    AnimBlender_addMotion(self->blender, second);
    AnimBlender_addMotion(self->blender, third);
    AnimBlender_addMotion(self->blender, fourth);
    useBlender(self);
}

void Animator_setWeight(Animator *self, s32 slot, f32 weight)
{
    self->modelReady = 0;
    self->postureReady = 0;
    self->localReady = 0;
    self->weights[slot] = weight;
}

void Animator_setTime(Animator *self, s32 slot, f32 seconds)
{
    self->modelReady = 0;
    self->postureReady = 0;
    self->localReady = 0;
    self->times[slot] = seconds;
}

void Animator_setFirstTime(Animator *self, f32 seconds)
{
    if (self->times[0] != seconds) {
        self->times[0] = seconds;
        self->postureReady = 0;
        self->localReady = 0;
        self->modelReady = 0;
    }
}

/* Nothing calls this: all motions are mixed with all their parts. */
void Animator_setParts(Animator *self, s32 parts, s32 slot)
{
    self->parts[slot] = parts;
}

s32 Animator_advance(Animator *self, u8 loops, s32 slot, f32 seconds)
{
    s32 ended = 0;
    self->times[slot] += seconds;
    I3dMotionHandle handle = I3dMotionHandle_construct(self->motionIds[slot]);
    f32 length = handle.motion->getLength();
    if (self->times[slot] < 0.0f) {
        if (loops)
            self->times[slot] += length;
        else
            self->times[slot] = 0.0f;
        ended = 1;
    }
    if (length <= self->times[slot]) {
        if (loops)
            self->times[slot] -= length;
        else
            self->times[slot] = length;
        ended = 1;
    }
    self->postureReady = 0;
    self->localReady = 0;
    self->modelReady = 0;
    return ended;
}

f32 Animator_play(Animator *self)
{
    f32 time = self->times[0];
    if (self->playMode != PLAY_NOT) {
        time += self->playStep;
        I3dMotionHandle handle = I3dMotionHandle_construct(self->motionIds[0]);
        f32 length = handle.motion->getLength();
        if (length == 0.0f) {
            time = 0.0f;
        } else if (length < time) {
            if (self->playMode == PLAY_LOOP)
                time -= length;
            else
                time = length;
        } else if (time < 0.0f) {
            if (self->playMode == PLAY_LOOP)
                time += length;
            else
                time = 0.0f;
        }
        self->times[0] = time;
        self->postureReady = 0;
        self->localReady = 0;
        self->modelReady = 0;
    }
    return time;
}

s32 Animator_getMotionId(Animator *self, s32 slot)
{
    s32 id = -1;
    if (slot < self->motionCount)
        id = self->motionIds[slot];
    return id;
}

f32 Animator_getTime(Animator *self, s32 slot)
{
    return self->times[slot];
}

f32 Animator_getWeight(Animator *self, s32 slot)
{
    return self->weights[slot];
}

f32 Animator_getLength(Animator *self, s32 slot)
{
    I3dMotionHandle handle = I3dMotionHandle_construct(self->motionIds[slot]);
    return handle.motion->getLength();
}

/* The model keeps the posture that it has. */
void Animator_clearMotions(Animator *self)
{
    self->motionCount = 0;
}

}

/* ---- Animator: postures and matrices ---- */

/* Animator::getPosture is in animator/Animator_getPosture.cpp. */

extern "C" {

/* Begins with the matrices without a motion and replaces those of the nodes that a motion moves. */
Matrix *Animator_getLocalMtxArray(Animator *self)
{
    if (!self->initialized)
        Animator_initialize(self);
    if (self->localReady == 1)
        return self->localMtx;
    Matrix *basic = self->nodeSet.localTransform;
    if (basic) {
        s32 count = self->nodeSet.count;
        for (s32 i = 0; i < count; i++)
            self->localMtx[i] = basic[i];
    } else {
        I3dModelData_getLocalMatrices(self->model->data, self->localMtx);
    }
    if (self->motionCount > 0)
        I3dPosture_fillMatrices(self->getPosture(), self->localMtx, self->drivenNodes.entries);
    self->localReady = 1;
    return self->localMtx;
}

Matrix *Animator_getModelMtxArray(Animator *self)
{
    if (!self->initialized)
        Animator_initialize(self);
    if (self->modelReady != 1) {
        NodeSet_makeModelMtxArray(&self->nodeSet, self->modelMtx, Animator_getLocalMtxArray(self));
        self->modelReady = 1;
    }
    return self->modelMtx;
}

Matrix *Animator_getLodMtxArray(Animator *self, s32 level)
{
    if (!self->initialized)
        return 0;
    if (level == 0)
        return Animator_getModelMtxArray(self);
    Matrix *finest = Animator_getModelMtxArray(self);
    return LodHndl_fillModelMtxArray(&self->lods[level - 1], finest);
}

void Animator_onModelMtxChanged(Animator *)
{
}

void Animator_onLocalMtxChanged(Animator *self)
{
    self->modelReady = 0;
}

void Animator_onPostureChanged(Animator *self)
{
    self->localReady = 0;
    self->modelReady = 0;
}

/* ---- Animator: the simulated nodes ---- */

static inline void copyMatrices(Matrix *to, const Matrix *from, s32 count)
{
    for (s32 i = 0; i < count; i++)
        *to++ = *from++;
}

/* The first call only keeps the matrices: the simulations need those of the frame before. */
void Animator_updateSimulations(Animator *self)
{
    Animator::NodeSet *nodeSet = &self->nodeSet;
    if (self->nodeSet.hasHistory) {
        Animator_getModelMtxArray(self);
        for (AnimSim *simulation = self->simulations; simulation; simulation = simulation->next)
            simulation->prepare();
        for (AnimSim *simulation = self->simulations; simulation; simulation = simulation->next)
            simulation->update();
        copyMatrices(self->nodeSet.history, Animator_getModelMtxArray(self), self->nodeSet.count);
        self->lastWorld = self->world;
    } else {
        nodeSet->createHistory();
        const Matrix *model = Animator_getModelMtxArray(self);
        copyMatrices(self->nodeSet.history, model, self->nodeSet.count);
        self->lastWorld = self->world;
        self->nodeSet.hasHistory = true;
    }
}

/* Puts it at the end of the list. The animator owns it from now on. */
void Animator_addSimulation(Animator *self, AnimSim *simulation)
{
    if (!self->initialized)
        Animator_initialize(self);
    if (self->simulations) {
        AnimSim *last = self->simulations;
        while (last->next)
            last = last->next;
        last->next = simulation;
    } else {
        self->simulations = simulation;
        self->nodeSet.createBasicLocalTransform();
    }
}

void Animator_addNode(Animator *self, const simd::Octaword *name, const simd::Octaword *parent, const Matrix *local)
{
    if (!self->initialized)
        Animator_initialize(self);
    NodeSet_addNode(&self->nodeSet, name, parent, local);
    Animator_reserveNodeOfTrack(self, self->nodeSet.count);
    self->reservePostureArray(self->nodeSet.count);
    self->reserveLocalMtxArray(self->nodeSet.count);
    self->reserveModelMtxArray(self->nodeSet.count);
}

}

/* Probably told the names of the missing nodes once if there were more of them than allowed; the loop for it is empty now.
 * Nothing calls this. */
int Animator::checkAnim(int motionId, int allowed, bool report)
{
    I3dMotionHandle handle = I3dMotionHandle_construct(motionId);
    s32 count = nodeSet.count;
    s16 *driven = (s16 *)MemoryManager_allocate(count * sizeof(s16), "", __PRETTY_FUNCTION__);
    for (s32 i = 0; i < count; i++)
        driven[i] = 0;

    s32 found = 0;
    s32 trackCount = handle.motion->getTrackCount();
    for (s32 i = 0; i < trackCount; i++) {
        simd::Octaword name = *handle.motion->getTrackName(i);
        s32 node = Animator_findNode(this, &name);
        if (node >= 0) {
            driven[node] = 1;
            found++;
        }
    }

    s32 missing = count - found;
    if (allowed < missing) {
        for (s32 i = 0; i < count; i++) {
        }
    }
    MemoryManager_free(driven);
    return missing;
}

/* ---- Animator::NodeSet ---- */

void Animator::NodeSet::reserve(int newCapacity)
{
    if (capacity < newCapacity) {
        Node *newNodes = (Node *)MemoryManager_allocate(newCapacity * sizeof(Node), "Animator::NodeSet", __PRETTY_FUNCTION__);
        for (s32 i = 0; i < count; i++)
            newNodes[i] = nodes[i];
        MemoryManager_free(nodes);
        nodes = newNodes;
        capacity = newCapacity;
        if (localTransform) {
            Matrix *newLocal =
                (Matrix *)MemoryManager_allocate(newCapacity * sizeof(Matrix), "Animator::NodeSet::localTransform", __PRETTY_FUNCTION__);
            copyMatrices(newLocal, localTransform, count);
            MemoryManager_free(localTransform);
            localTransform = newLocal;
        }
    }
}

Animator::NodeSet::~NodeSet()
{
    MemoryManager_free(nodes);
    MemoryManager_free(localTransform);
    MemoryManager_free(history);
}

static inline bool operator==(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameNameAsm3(a.lo, b.lo) && sameNameAsm3(a.hi, b.hi);
}

extern "C" {

/* The number of the node with this name, or -1. */
s32 NodeSet_find(const Animator::NodeSet *self, const simd::Octaword *name)
{
    for (s32 i = 0; i < self->count; i++) {
        if (self->nodes[i].name == *name)
            return i;
    }
    return -1;
}

void NodeSet_addNode(Animator::NodeSet *self, const simd::Octaword *name, const simd::Octaword *parentName, const Matrix *local)
{
    if (NodeSet_find(self, name) >= 0)
        return;
    self->createBasicLocalTransform();
    s32 parent = NodeSet_find(self, parentName);
    self->reserve(self->count + 1);
    self->nodes[self->count] = Animator::Node(*name, parent);
    self->localTransform[self->count] = *local;
    self->count++;
}

}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

extern "C" {

/* From the matrices to the parents to those in the space of the model. A parent stands in front of its children. */
void NodeSet_makeModelMtxArray(const Animator::NodeSet *self, Matrix *model, const Matrix *local)
{
    for (s32 i = 0; i < self->count; i++) {
        s32 parent = self->nodes[i].parent;
        if (parent >= 0)
            model[i] = model[parent] * local[i];
        else
            model[i] = local[i];
    }
}

}

void Animator::NodeSet::createBasicLocalTransform()
{
    if (!localTransform) {
        localTransform = (Matrix *)MemoryManager_allocate(count * sizeof(Matrix), "local transform buffer", __PRETTY_FUNCTION__);
        I3dModelData_getLocalMatrices(animator->model->data, localTransform);
    }
}

void Animator::NodeSet::createHistory()
{
    if (history)
        MemoryManager_free(history);
    history = (Matrix *)MemoryManager_allocate(count * sizeof(Matrix), "NodeSet::history", __PRETTY_FUNCTION__);
    hasHistory = false;
}

AnimSim::~AnimSim()
{
    delete next;
}

/* ---- AnimOptions ---- */

extern "C" {

void AnimOptions_clear(AnimOptions *self)
{
    self->flags = 0;
    self->position = 0.0f;
    self->rate = 1.0f;
}

/* A letter of a label: 0 for the colon behind it, as at the end of a text. */
s8 animLabel_letter(s8 letter)
{
    return letter == ':' ? 0 : letter;
}

/* Whether two texts are the same up to their first colon. */
s32 animLabel_equal(const char *a, const char *b)
{
    while (animLabel_letter(*a) != 0) {
        s32 letter = animLabel_letter(*a++);
        if (letter != animLabel_letter(*b++))
            return 0;
    }
    return animLabel_letter(*a) == animLabel_letter(*b);
}

/* Reads a number such as "-1.5" and moves the text pointer behind it. A second sign or point gives 0 and stays unread. */
f32 animOptions_readNumber(const char **text)
{
    f32 value = 0.0f;
    f32 divisor = 0.0f;         /* 0 until the point is there, then 10 for each digit behind it */
    s32 started = 0;
    f32 sign = 1.0f;
    while (isdigit(**text) || **text == '.' || **text == '+' || **text == '-') {
        const char *place = *text;
        s8 letter = *place;
        if (letter == '+' || letter == '-') {
            if (started)
                return 0.0f;
            if (letter == '-')
                sign = -1.0f;
            started = 1;
            *text = place + 1;
            continue;
        } else {
            started = 1;
            if (letter == '.') {
                if (divisor != 0.0f)
                    return 0.0f;
                divisor = 1.0f;
            } else {
                divisor *= 10.0f;
                value = value * 10.0f + (f32)(letter - '0');
            }
        }
        *text = place + 1;
    }
    if (divisor != 0.0f)
        value /= divisor;
    return sign * value;
}

}

/* ---- AnimSequences ---- */

/* The label table ends with a 0. */
AnimSequences::AnimSequences(const simd::Octaword &tableName, const AnimClip *table, s32 clipCount, const char **labelNames,
                             bool finds)
    : name(tableName), clips(table), labels(labelNames), starts(0), labelCount(0)
{
    const char **label = labelNames;
    while (*label++)
        labelCount++;
    starts = new const AnimClip *[32];
    memset(starts, 0, 32 * sizeof(*starts));
    if (finds)
        AnimSequences_find(this, table, clipCount);
}

AnimSequences::~AnimSequences()
{
    delete[] starts;
}

extern "C" {

/* Collects the clips with the option b, then takes the first one with the right label for each state. */
void AnimSequences_find(AnimSequences *self, const AnimClip *clips, s32 clipCount)
{
    AnimOptions options;
    s32 count = 0;
    const AnimClip **begins = new const AnimClip *[clipCount];
    for (s32 i = 0; i < clipCount; i++) {
        AnimOptions_parse(clips[i].options, &options);
        if (options.flags & ANIM_OPTION_BEGIN)
            begins[count++] = &clips[i];
    }

    const char **labels = self->labels;
    s32 index = 0;
    while (*labels) {
        const char *label = *labels++;
        for (s32 i = 0; i < count; i++) {
            if (animLabel_equal(label, begins[i]->options)) {
                self->starts[index] = begins[i];
                break;
            }
        }
        ++index;
    }
    delete[] begins;
}

/* A label in capital letters may stand in front of the options, with a colon behind it. */
s32 AnimOptions_parse(const char *text, AnimOptions *self)
{
    const char *p;
    memset(self, 0, sizeof(AnimOptions));
    AnimOptions_clear(self);
    p = text;
    while (u8 letter = *p) {
        if (p == text && !islower((s8)letter)) {
            while (*p && *p != ':')
                p++;
            if (*p == ':')
                p++;
            if (!*p)
                break;
        }
        switch (*p++) {
        case 'b':
            self->flags |= ANIM_OPTION_BEGIN;
            break;
        case 'e':
            self->flags |= ANIM_OPTION_END;
            break;
        case 'i':
            if (self->flags & ANIM_OPTION_I)
                return text - p;
            self->flags |= ANIM_OPTION_I;
            self->unknown_20 = animOptions_readNumber(&p);
            break;
        default:
            return text - p;
        case 'j':
            switch (*p++) {
            case 'f':
                self->flags |= ANIM_OPTION_JUMP_FORWARD;
                break;
            case 'b':
                self->flags |= ANIM_OPTION_JUMP_BACK;
                break;
            default:
                return text - p;
            }
            if ((self->flags & (ANIM_OPTION_JUMP_FORWARD | ANIM_OPTION_JUMP_BACK))
                == (ANIM_OPTION_JUMP_FORWARD | ANIM_OPTION_JUMP_BACK))
                return text - p;
            self->jumpLabel = p;
            while (*p && *p != ':')
                p++;
            if (*p)
                p++;
            break;
        case 'l': {
            if (self->flags & ANIM_OPTION_TIME)
                return text - p;
            self->flags |= ANIM_OPTION_LOOPS;
            s32 loops = 0;
            while (isdigit(*p)) {
                loops = loops * 10 + *p - '0';
                p++;
            }
            self->loops = loops;
            break;
        }
        case 'p':
            if (self->flags & ANIM_OPTION_POSITION)
                return text - p;
            self->flags |= ANIM_OPTION_POSITION;
            self->position = animOptions_readNumber(&p);
            break;
        case 'r':
            if (self->flags & ANIM_OPTION_RATE)
                return text - p;
            self->flags |= ANIM_OPTION_RATE;
            self->rate = animOptions_readNumber(&p);
            break;
        case 's':
            switch (*p++) {
            case 'f':
                self->startSignal = p;
                break;
            case 'l':
                self->endSignal = p;
                break;
            default:
                return text - p;
            }
            self->flags |= ANIM_OPTION_SIGNAL;
            while (*p && *p != ':')
                p++;
            if (*p)
                p++;
            break;
        case 't':
            if (self->flags & ANIM_OPTION_LOOPS)
                return text - p;
            self->flags |= ANIM_OPTION_TIME;
            self->time = animOptions_readNumber(&p);
            break;
        }
    }
    if (!(self->flags & (ANIM_OPTION_LOOPS | ANIM_OPTION_TIME))) {
        self->flags |= ANIM_OPTION_LOOPS;
        self->loops = 1;
    }
    return 0;
}

}

/* ---- Vectors and matrices for the simulated nodes ---- */

static inline u128 bits(Floats a) { return (u128)a; }
static inline u128 bits(Ints a) { return (u128)a; }
static inline Floats floats(u128 a) { return (Floats)a; }

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return bits(__builtin_mips5900_ppacw((Ints)zw, (Ints)xy));
}

static inline f32 firstFloat(u128 v)
{
    f32 x;
    /* matching device: read the low word as a float without conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Floats add(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Floats subtract(Floats a, Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Floats scaled(Floats a, f32 factor) { return __builtin_mips5900_vmulf(15, a, factor, a); }

static inline Floats normalized(Floats v)
{
    Floats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

/* The products of all three axes are added up. */
static inline f32 dot(const u128 &a, const u128 &b)
{
    Floats d;
    d = __builtin_mips5900_vmul(15, floats(a), floats(b), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return firstFloat(bits(d));
}

static inline f32 length(u128 v) { return __builtin_sqrtf(dot(v, v)); }

static inline Matrix inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*Matrix_invert(&m, &a));
}

/* A point (w = 1) or a direction (w = 0) in the space that the matrix leads to. */
static inline Floats transform(const Matrix &m, Floats v)
{
    Floats t = v;
    t = __builtin_mips5900_vmulbc(15, floats(m.row[0]), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, floats(m.row[1]), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, floats(m.row[2]), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, floats(m.row[3]), v, 8, t);
}

/* Turns about one axis. The first row is made in place, the others by the function for it. */
static inline Matrix turnX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVector(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

static inline Matrix turnY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVector(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

static inline Matrix turnZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVector(c, s, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* ---- The debug menu of the springs ---- */

extern "C" {
/* A list of things for a menu. */
struct DebugMenuEntries;
void _ZN14DebugMenuItemsC1Ev(DebugMenuEntries *items) throw();
void DebugMenuItems_destruct(DebugMenuEntries *items) throw();
struct DebugMenuItem;
void DebugMenuItems_add(DebugMenuEntries *items, const DebugMenuItem &item) throw();       /* adds a copy */

/* The debug menu: open it with these items, close it, is it open. */
struct DebugMenu;
DebugMenu *debugMenu_get() throw();
s32 DebugMenu_open(DebugMenu *menu, int x, int y, int width, int height, DebugMenuEntries *items) throw();
void DebugMenu_close(DebugMenu *menu) throw();
s32 DebugMenu_isOpen(DebugMenu *menu) throw();

/* The tables of virtual functions of the kinds of items. */
extern int DebugMenuItem_vtable, DebugMenuItemFloat_vtable, DebugMenuItemBool_vtable;

/* The labels of the items, in Japanese: centre of gravity, gravity, damping, correction angle, correction rate, random, debug. */
extern char D_006EA310[], D_006EA318[], D_006EA320[], D_006EA330[], D_006EA340[], D_006EA350[], D_006EA360[];

extern bool D_00635548;         /* the game is paused by a debug function */

/* The menu writes here. All springs take these settings in place of their own once the menu has been made. */
struct SpringDebugSettings {
    f32 damping;                /* 0x00 */
    f32 minCosine;              /* 0x04 */
    f32 correctionRate;         /* 0x08 */
    f32 gravity;                /* 0x0C */
    f32 jitter;                 /* 0x10 */
    f32 length;                 /* 0x14 */
    bool drawsDebug;            /* 0x18: the same as animSimSpring_drawsDebug */
};
extern SpringDebugSettings animSimSpring_debugSettings;
extern bool animSimSpring_usesDebugSettings;
extern bool animSimSpring_drawsDebug;
}

struct DebugMenuEntries {
    void *items;

    DebugMenuEntries() { _ZN14DebugMenuItemsC1Ev(this); }
    ~DebugMenuEntries() { DebugMenuItems_destruct(this); }
};

/* matching device: the classes of the items set their tables by hand, as the tables belong to other sources. */
struct DebugMenuItem {
    int *methods;
    char *label;

    DebugMenuItem(int *itemMethods, char *itemLabel) : methods(itemMethods), label(itemLabel) {}
};

struct LabelledItem : DebugMenuItem {
    LabelledItem(char *itemLabel) : DebugMenuItem(&DebugMenuItem_vtable, itemLabel) {}
    LabelledItem(int *itemMethods, char *itemLabel) : DebugMenuItem(itemMethods, itemLabel) {}
    ~LabelledItem() { methods = &DebugMenuItem_vtable; }
};

struct SliderItem : LabelledItem {
    f32 *const target;
    f32 min, max, step;

    SliderItem(char *itemLabel, f32 *value) : LabelledItem(itemLabel), target(value)
    {
        methods = &DebugMenuItemFloat_vtable;
        min = 0.1f;
        max = 100.0f;
        step = 0.1f;
        /* matching device: write the table before the target. */
        asm("" : "+m"(methods));
    }
    SliderItem(char *itemLabel, f32 *value, f32 least, f32 most, f32 change)
        : LabelledItem(&DebugMenuItemFloat_vtable, itemLabel), target(value)
    {
        min = least;
        max = most;
        step = change;
    }
};

struct SwitchItem : LabelledItem {
    bool *const target;

    SwitchItem(char *itemLabel, bool *value) : LabelledItem(itemLabel), target(value) { methods = &DebugMenuItemBool_vtable; }
};

extern "C" {

/* Opens a debug menu with a slider for each setting of the springs. */
void animSimMenu_create()
{
    animSimSpring_usesDebugSettings = true;
    DebugMenuEntries items;
    /* matching device: the settings are reached by their distance from `length`; the link after five of them keeps its address
     * in one register. */
    f32 *length = &animSimSpring_debugSettings.length;
    DebugMenuItems_add(&items, SliderItem(D_006EA310, length));
    DebugMenuItems_add(&items, SliderItem(D_006EA318, length - 2, 10.0f, 1000.0f, 1.0f));    /* gravity */
    DebugMenuItems_add(&items, SliderItem(D_006EA320, length - 5, 0.0f, 1.0f, 0.01f));       /* damping */
    DebugMenuItems_add(&items, SliderItem(D_006EA330, length - 4, -1.0f, 1.0f, 0.1f));       /* minCosine */
    DebugMenuItems_add(&items, SliderItem(D_006EA340, length - 3, 0.0f, 1.0f, 0.01f));       /* correctionRate */
    asm("" : "+r"(length));
    DebugMenuItems_add(&items, SliderItem(D_006EA350, length - 1, 0.0f, 100.0f, 0.1f));      /* jitter */
    DebugMenuItems_add(&items, SwitchItem(D_006EA360, (bool *)(length + 1)));                /* drawsDebug */
    DebugMenu_open(debugMenu_get(), 10, 10, 160, 400, &items);
}

}

/* ---- The matrix of a node that points somewhere ---- */

/* The same as Matrix, with its last row as a vector of the vector unit. */
struct PlaceMatrix {
    s128 x, y, z;
    Floats origin;

    PlaceMatrix() { Matrix_construct(this); }
    PlaceMatrix(const PlaceMatrix &m) { x = m.x; y = m.y; z = m.z; origin = m.origin; }
};

static inline PlaceMatrix movedTo(s128 position)
{
    PlaceMatrix m;
    Floats origin;
    origin = __builtin_mips5900_vmove(7, (Floats)position, origin);
    origin = __builtin_mips5900_vmove(8, vf0, origin);
    Longs zero = (Longs)(__int128_t)0;
    Longs last = __builtin_mips5900_pcpyud(zero, (Longs)__builtin_mips5900_prot3w((Ints)vf0));
    Longs y = __builtin_mips5900_pcpyud(last, zero);
    Ints x = __builtin_mips5900_prot3w((Ints)y);
    Ints z = __builtin_mips5900_prot3w(x);
    m.origin = origin;
    m.x = (s128)x;
    m.y = (s128)y;
    m.z = (s128)z;
    return PlaceMatrix(m);
}

static inline Matrix turned(s128 quaternion)
{
    PlaceMatrix m;
    return Matrix(*Matrix_fromQuaternion((Matrix *)&m, quaternion));
}

static inline Matrix operator*(const PlaceMatrix &a, const Matrix &b)
{
    Matrix product;
    Matrix_multiply(&product, (const Matrix *)&a, &b);
    return product;
}

static inline Floats cross(Floats a, Floats b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* The parts of the quaternion for the shortest turn from one unit vector to another: returns w, sets the axis. */
static inline f32 shortestTurn(Floats from, Floats to, Floats &axis)
{
    axis = cross(from, to);
    f32 root = __builtin_sqrtf((dot(bits(from), bits(to)) + 1.0f) * 2.0f);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / root, axis);
    return root * 0.5f;
}

/* The same quaternion made in place and made by a call. */
static inline s128 turnBetween(Floats from, Floats to)
{
    Floats axis;
    f32 w = shortestTurn(from, to, axis);
    s128 zw = m2c_ee_ppacw_bits(w, (s128)axis);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), (s128)axis);
}

static inline s128 turnBetweenByCall(Floats from, Floats to)
{
    Floats axis;
    f32 w = shortestTurn(from, to, axis);
    return simd_withW((s128)axis, w);
}

extern "C" {

/*
 * A matrix at this position whose -z axis points in this direction, a unit vector. There is no shortest turn from -z to +z, so for
 * a direction close to +z it begins with +z and adds half a turn; the Japanese version does not do that yet. The third
 * parameter, (1, 1, 1, 0) in all calls and probably a scale, has no effect.
 */
Matrix makeFacingMatrix(s128 position, s128 direction, s128)
{
#ifdef VERSION_SCPS_15096
    return movedTo(position)
        * turned(turnBetween((Floats)m2c_ee_vec4_bits(0.0f, 0.0f, -1.0f, 0.0f), (Floats)direction));
#else
    Floats forward = (Floats)m2c_ee_vec4_bits(0.0f, 0.0f, -1.0f, 0.0f);
    if (dot(direction, bits(forward)) <= -0.995f) {
        return movedTo(position)
            * turned(turnBetween((Floats)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f), (Floats)direction))
            * turnY(3.1415927f);
    } else {
        return movedTo(position) * turned(turnBetweenByCall(forward, (Floats)direction));
    }
#endif
}

/* Closes the debug menu that is open, lets the game go on and opens the one of the springs. Nothing calls these three. */
void animSimMenu_open()
{
    DebugMenu_close(debugMenu_get());
    D_00635548 = false;
    animSimMenu_create();
}

void animSimMenu_unpause()
{
    D_00635548 = false;
}

s32 animSimMenu_isOpen()
{
    D_00635548 = false;
    return DebugMenu_isOpen(debugMenu_get()) != 0;
}

}

/* ---- AnimSim_create ---- */

/*
 * The strings and vectors of the C++ library, written out with the names of its functions. matching device: the headers of the
 * library do not compile with the options of this source.
 */
struct CharAllocator { CharAllocator() throw() {} char unused; } __attribute__((aligned(16)));
struct StringHeader;
struct String;
struct StringVector;

extern "C" {
extern const char D_0072BFB4;   /* 0, the end of a string */
void string_constructWithCString(String *self, const char *text, const CharAllocator *allocator) throw();     /* constructor */
void string_constructCopy(String *self, const String *other) throw();                                  /* copy constructor */
void string_Rep_M_dispose(StringHeader *self, const CharAllocator *allocator) throw();                 /* gives up one reference */
void string_Rep_M_destroy(StringHeader *self, const CharAllocator *allocator) throw();                 /* frees it */
void allocator_destruct_Char(CharAllocator *self) throw();                                                /* destructor */
void allocator_destruct_base_Char(String *self) throw();                                                       /* destructor of its pointer */
s32 string_compareCString(const String *self, const char *text) throw();                                /* compare */
void _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(StringVector *self, String *position, const String &value) throw();          /* insert */
void vector_pushBack_String(StringVector *self, const String &value) throw();                            /* push_back */
void vector_destroyPointers_String(String *first, String *last, s32) throw();                                   /* destructors */
void StringVector_free(String *first, s32 count) throw();                                           /* frees the array */
}

static inline s32 exchangeAndAdd(s32 *value, s32 change)
{
    s32 before = *value;
    *value += change;
    return before;
}

/* Lies in front of the characters. */
struct StringHeader {
    u32 length, capacity;
    s32 references;

    void giveUp(const CharAllocator *allocator)
    {
        if (exchangeAndAdd(&references, -1) <= 0)
            string_Rep_M_destroy(this, allocator);
    }
};

struct String {
    char *text;

    String() {}
    String(const String &other) { string_constructCopy(this, &other); }
    StringHeader *header() const { return &((StringHeader *)text)[-1]; }
    const char *c_str() const
    {
        text[((StringHeader *)text)[-1].length] = D_0072BFB4;
        return text;
    }
    bool operator==(const char *other) const { return string_compareCString(this, other) == 0; }
};

/* A string for one expression. Its destructor calls the function that gives up the characters... */
struct TemporaryString : String {
    TemporaryString(const char *from, const CharAllocator &allocator = CharAllocator()) { string_constructWithCString(this, from, &allocator); }
    ~TemporaryString()
    {
        CharAllocator allocator;
        string_Rep_M_dispose(header(), &allocator);
        allocator_destruct_Char(&allocator);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

/* ... or has it in place. */
struct TemporaryStringInline : String {
    TemporaryStringInline(const char *from, const CharAllocator &allocator = CharAllocator())
    {
        string_constructWithCString(this, from, &allocator);
    }
    ~TemporaryStringInline()
    {
        CharAllocator allocator;
        header()->giveUp(&allocator);
        allocator_destruct_Char(&allocator);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

inline void *operator new(unsigned int, void *place) throw() { return place; }

struct StringVector {
    String *first, *last, *limit;

    StringVector() : first(0), last(0), limit(0) {}
    StringVector(const StringVector &);
    ~StringVector()
    {
        vector_destroyPointers_String(first, last, 0);
        StringVector_free(first, limit - first);
    }
    u32 size() const { return last - first; }
    String &operator[](u32 i) { return first[i]; }
    void push_back(const String &value)
    {
        if (last != limit) {
            new (last) String(value);
            ++last;
        } else {
            _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(this, last, value);
        }
    }
};

/* The piece being collected. The bytes in front of it are never used. */
struct NamePiece {
    u8 unused[0x10];
    char text[0x100];
};

extern "C" {

/* The pieces between the '_' of a name. An empty piece at the end is left out. */
StringVector splitAtUnderscores(const char *name) throw();
StringVector splitAtUnderscores(const char *name)
{
    StringVector pieces;
    NamePiece piece;
    s32 length = 0;
    if (*name) {
        const char *next = name;
        do {
            s32 letter = *next;
            if (letter == '_') {
                /* matching device: form the text pointer before adding the index. */
                char *text = piece.text;
                text[length] = 0;
                pieces.push_back(TemporaryStringInline(piece.text));
                length = 0;
            } else {
                /* matching device: add the index to the address of the structure before the offset of the text. */
                ((NamePiece *)((char *)&piece + length))->text[0] = letter;
                ++length;
            }
            ++next;
        } while (*next);
    }
    if (length) {
        char *text = piece.text;
        text[length] = 0;
        vector_pushBack_String(&pieces, TemporaryString(piece.text));
    }
    return pieces;
}

}

/* ---- The three simulations ---- */

struct Exdb;                    /* a table of the game's data, loaded from a file with this ending */

extern "C" {
Exdb *configPool_findTable(const char *file, s32) throw();
s32 ExdbAnimSimSpring_getTypeName() throw();
void *ExdbAnimSimSpring_findRow(Exdb *table, const simd::Octaword *name) throw();   /* the row with this name, or 0 */
}

static inline void *findRow(Exdb *table, const simd::Octaword &name)
{
    return ExdbAnimSimSpring_findRow(table, &name);
}

/* A row of animsimSpring.exdb. */
struct SpringSettings {
    simd::Octaword name;        /* 0x00 */
    f32 gravity;                /* 0x20 */
    f32 length;                 /* 0x24 */
    f32 minCosine;              /* 0x28 */
    f32 jitter;                 /* 0x2C */
    f32 damping;                /* 0x30 */
    f32 correctionRate;         /* 0x34 */
};

/*
 * "prg_spring_<0: aimed>_<settings>": a part that hangs from its parent node and swings. A weight, the tip, is pulled along by the
 * node, falls and is slowed down; the node points to it with its -z axis.
 */
struct AnimSimSpring : AnimSim {
    Vector rest;                /* 0x40: the direction in which it stands without a motion, in the space of the parent */
    Vector pivot;               /* 0x50: where it hangs, in the space of the model */
    Vector anchor;              /* 0x60: the same in the world */
    Vector tip;                 /* 0x70: the weight, in the world */
    Vector direction;           /* 0x80: from the anchor to the tip, length 1 */
    Vector velocity;            /* 0x90: of the tip, for each second */
    Vector home;                /* 0xA0: `rest` in the world; its length is restLength */
    f32 restLength;             /* 0xB0: from the parent node to this one */
    f32 damping;                /* 0xB4: the velocity is multiplied by it in every frame */
    f32 minCosine;              /* 0xB8: of the angle between direction and home; beyond it the part is turned back */
    f32 correctionRate;         /* 0xBC: the share of the direction that stays when it is turned back; 1 = no correction */
    f32 gravity;                /* 0xC0 */
    f32 length;                 /* 0xC4: from the anchor to the tip */
    f32 jitter;                 /* 0xC8: the size of a random change of the velocity in every frame */
    bool aimed;                 /* 0xCC: rest is the direction from the parent to this node, otherwise -z of the parent */
    bool pending;               /* 0xCD: it has not been moved yet */

    AnimSimSpring(Animator *owner, const simd::Octaword &nodeName, const char *settingsName, bool isAimed);
    virtual void prepare();
    virtual void update();
};

/* "prg_piranha_<0: changesTurn>_<settings>": a part that moves in seven steps with a random tilt. The settings have no effect. */
struct AnimSimPiranha : AnimSim {
    s32 step;                   /* 0x38: 0 to 13; two frames for each row of animSimPiranha_steps */
    bool changesTurn;           /* 0x3C: the turn is multiplied by the first number of the row */

    AnimSimPiranha(Animator *owner, const simd::Octaword &nodeName, const char *settingsName, bool changesTurn);
    virtual void prepare() {}
    virtual void update();
};

/* A row of animsimWing.exdb. */
struct WingSettings {
    simd::Octaword name;        /* 0x00 */
    f32 amplitude;              /* 0x20 */
    f32 speed;                  /* 0x24 */
    u8 unknown_28[8];
    f32 offset;                 /* 0x30 */
};

/* "prg_wing_<not used>_<settings>_<L or R>": turns to and fro about its y axis like a wing. */
struct AnimSimWing : AnimSim {
    f32 phase;                  /* 0x38: radians */
    bool right;                 /* 0x3C: the two sides turn against each other */
    f32 speed;                  /* 0x40: radians for each frame */
    f32 amplitude;              /* 0x44: radians */
    f32 offset;                 /* 0x48: radians, about which it swings */

    AnimSimWing(Animator *owner, const simd::Octaword &nodeName, const char *settingsName, bool isRight);
    virtual void prepare() {}
    virtual void update();
};

extern "C" {

/* The name has at least four pieces: prg, the kind, "0" or something else, and the name of the settings.
 * "prg_bill..." asks for a billboard, which is not made here. */
AnimSim *AnimSim_create(Animator *animator, const char *nodeName)
{
    AnimSim *simulation = 0;
    if (strncmp(nodeName, "prg_", 4) == 0) {
        if (strncmp(nodeName, "prg_bill", 8) == 0)
            return 0;
        StringVector pieces = splitAtUnderscores(nodeName);
        if (pieces.size() < 4)
            return 0;

        const simd::Octaword &name = *(const simd::Octaword *)nodeName;
        bool flag = pieces[2] == "0";
        if (pieces[1] == "spring") {
            simulation = new AnimSimSpring(animator, name, pieces[3].c_str(), flag);
            Animator_addSimulation(animator, simulation);
        }
        if (pieces[1] == "piranha") {
            simulation = new AnimSimPiranha(animator, name, pieces[3].c_str(), flag);
            Animator_addSimulation(animator, simulation);
        }
        if (pieces[1] == "wing") {
            if (pieces[4] == "L")
                simulation = new AnimSimWing(animator, name, pieces[3].c_str(), false);
            if (pieces[4] == "R")
                simulation = new AnimSimWing(animator, name, pieces[3].c_str(), true);
            Animator_addSimulation(animator, simulation);
        }
    }
    return simulation;
}

/* The compiler makes these two for the start of the program: the first values of the settings in the debug menu. */
void animator_initializeStatics(int initialize, int priority) throw();
void animator_initializeStatics(int initialize, int priority)
{
    /* matching device: both tests are one. */
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        animSimSpring_debugSettings.damping = 0.85f;
        animSimSpring_debugSettings.length = 5.0f;
        animSimSpring_debugSettings.jitter = 5.0f;
        animSimSpring_debugSettings.minCosine = 0.5f;
        animSimSpring_debugSettings.correctionRate = 0.5f;
        animSimSpring_debugSettings.gravity = 500.0f;
    }
}

void animator_globalConstructor()
{
    animator_initializeStatics(1, 0xFFFF);
}

/* The posture has to be worked out again, and with it both kinds of matrices. */
void Animator_invalidatePosture(Animator *self)
{
    self->postureReady = 0;
    self->localReady = 0;
    self->modelReady = 0;
}

void Animator_invalidateLocalMtx(Animator *self)
{
    self->localReady = 0;
    self->modelReady = 0;
}

void Animator_invalidateModelMtx(Animator *self)
{
    self->modelReady = 0;
}

}

/* ---- The constructors of the simulations ---- */

inline AnimSimSpring::AnimSimSpring(Animator *owner, const simd::Octaword &nodeName, const char *settingsName, bool isAimed)
    : AnimSim(owner, nodeName)
{
    Exdb *table = configPool_findTable("animsimSpring.exdb", ExdbAnimSimSpring_getTypeName());
    SpringSettings *settings = (SpringSettings *)findRow(table, Octaword_fromText(settingsName));
    if (!settings)
        settings = (SpringSettings *)findRow(table, Octaword_fromText("chief"));

    node = Animator_lookUpNode(animator, &name, 0);
    parent = animator->nodeSet.getParent(node);
    if (!animator->nodeSet.localTransform)
        animator->nodeSet.createBasicLocalTransform();
    Matrix *locals = animator->nodeSet.localTransform;
    restLength = ::length(locals[node].row[3]);
    Matrix local = locals[node];
    Matrix parentLocal = locals[parent];

    if (isAimed == true) {
        Matrix space = parentLocal * local;
        Floats toNode = normalized(subtract(floats(space.row[3]), floats(parentLocal.row[3])));
        space = parentLocal;
        space.row[3] = makeVector(0.0f, 0.0f, 0.0f, 1.0f);
        space = inverse(space);
        rest = bits(transform(space, toNode));
    } else {
        rest = makeVector(0.0f, 0.0f, -1.0f, 0.0f);
    }
    aimed = isAimed;
    pending = true;
    length = settings->length;
    direction = rest;
    velocity = makeVector(0.0f, 0.0f, 0.0f, 0.0f);
    damping = settings->damping;
    gravity = settings->gravity;
    minCosine = settings->minCosine;
    correctionRate = settings->correctionRate;
    jitter = settings->jitter;
}

inline AnimSimPiranha::AnimSimPiranha(Animator *owner, const simd::Octaword &nodeName, const char *, bool doesChangeTurn)
    : AnimSim(owner, nodeName)
{
    node = Animator_lookUpNode(animator, &name, 0);
    parent = animator->nodeSet.getParent(node);
    if (!animator->nodeSet.localTransform)
        animator->nodeSet.createBasicLocalTransform();
    changesTurn = doesChangeTurn;
    step = 0;
}

inline AnimSimWing::AnimSimWing(Animator *owner, const simd::Octaword &nodeName, const char *settingsName, bool isRight)
    : AnimSim(owner, nodeName)
{
    simd::Octaword key = Octaword_fromText(settingsName);
    /* matching device: a name that is not used; it only takes its place on the stack. */
    simd::Octaword unused;
    Exdb *table = configPool_findTable("animsimWing.exdb", ExdbAnimSimSpring_getTypeName());
    WingSettings *settings = (WingSettings *)findRow(table, key);
    if (!settings)
        settings = (WingSettings *)findRow(table, Octaword_fromText("default"));
    speed = settings->speed;
    amplitude = settings->amplitude;
    offset = settings->offset;
    node = Animator_lookUpNode(animator, &name, 0);
    parent = animator->nodeSet.getParent(node);
    if (!animator->nodeSet.localTransform)
        animator->nodeSet.createBasicLocalTransform();
    right = isRight;
    phase = 0.0f;
}

/* ---- AnimSimSpring ---- */

void AnimSimSpring::prepare()
{
    if (animSimSpring_usesDebugSettings) {
        length = animSimSpring_debugSettings.length;
        gravity = animSimSpring_debugSettings.gravity;
        minCosine = animSimSpring_debugSettings.minCosine;
        damping = animSimSpring_debugSettings.damping;
        correctionRate = animSimSpring_debugSettings.correctionRate;
        jitter = animSimSpring_debugSettings.jitter;
    }
}

/* One element of a vector, named and then read or written. */
struct VectorElement {
    u128 *vector;
    s32 index;
    u8 unused[8];
};

static inline f32 readElement(const VectorElement &element)
{
    u128 t;
    /* matching device: select a word with the shift of the main processor. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(element.index * 4), "r"(*element.vector));
    return firstFloat(t);
}

static inline void setElement(VectorElement &element, u128 *vector, s32 index, f32 value)
{
    element.vector = vector;
    element.index = index;
    *vector = simd_Vector_with(*vector, index, value);
}

/* Draws lines for debugging. */
struct DebugDraw {
    u8 unknown_00[0x20];

    DebugDraw() { DbgDraw_construct(this); }
};

/* The one that all sources share. */
inline DebugDraw &GetD_0072C6E0()
{
    static DebugDraw s;
    return s;
}

/* Moves the tip by one frame and points the node to where it was before. A tip that is faster than 100 units per second is set
 * back to the direction of rest. In the first call it settles by ten steps. */
void AnimSimSpring::update()
{
    if (pending) {
        pending = false;
        for (s32 i = 0; i < 10; ++i)
            update();
    }
    Matrix *nodes = Animator_getModelMtxArray(animator);
    Matrix parentMtx = nodes[parent];
    u128 offset = bits(scaled(normalized(floats(rest)), restLength));
    VectorElement offsetW;
    setElement(offsetW, &offset, 3, 1.0f);
    pivot = bits(transform(parentMtx, floats(offset)));
    VectorElement pivotW;
    setElement(pivotW, &pivot.quad, 3, 1.0f);
    VectorElement directionW;
    setElement(directionW, &offset, 3, 0.0f);

    /* The place of the model in the world in the last frame, without its scale. */
    Matrix world = animator->lastWorld;
    {
        u128 axisX = makeVector(1.0f, 0.0f, 0.0f, 0.0f), axisY = makeVector(0.0f, 1.0f, 0.0f, 0.0f),
             axisZ = makeVector(0.0f, 0.0f, 1.0f, 0.0f);
        u128 x = bits(transform(world, floats(axisX)));
        x = bits(normalized(floats(x)));
        u128 y = bits(transform(world, floats(axisY)));
        y = bits(normalized(floats(y)));
        u128 z = bits(transform(world, floats(axisZ)));
        z = bits(normalized(floats(z)));
        world.row[0] = x;
        world.row[1] = y;
        world.row[2] = z;
    }
    home = bits(transform(world * parentMtx, floats(offset)));
    offset = direction;
    VectorElement aimW;
    setElement(aimW, &offset, 3, 0.0f);
    u128 aim = bits(normalized(transform(inverse(world), floats(offset))));
    /* matching device: a copy of the constant that lives until the debug draw. */
    f32 one = 1.0f;
    nodes[node] = makeFacingMatrix(pivot, aim, makeVector(one, one, one, 0.0f));

    anchor = bits(transform(world, floats(pivot)));
    u128 oldTip = tip;
    /* matching device: the index is set before the address of the velocity. */
    s32 axis = 1;
    direction = bits(normalized(subtract(floats(oldTip), floats(anchor))));
    tip = bits(add(add(floats(anchor), scaled(floats(direction), length)), scaled(floats(velocity), game_pictureTime)));
    velocity = bits(scaled(subtract(floats(tip), floats(oldTip)), 1.0f / game_pictureTime));
    u128 random = randomDirectionInSpace();
    velocity = bits(add(floats(velocity), scaled(floats(random), jitter)));
    VectorElement speedY, newSpeedY;
    speedY.vector = &velocity.quad;
    speedY.index = axis;
    setElement(newSpeedY, &velocity.quad, axis, readElement(speedY) - gravity * game_pictureTime);
    velocity = bits(scaled(floats(velocity), damping));
    if (::length(velocity) > 100.0f) {
        velocity = bits(normalized(floats(velocity)));
        direction = bits(normalized(floats(home)));
    }
    if (dot(home, direction) / (::length(home) * ::length(direction)) <= minCosine)
        direction = bits(normalized(add(scaled(floats(direction), correctionRate),
                                         scaled(normalized(floats(home)), 1.0f - correctionRate))));

    if (animSimSpring_drawsDebug) {
        DebugDraw &draw = GetD_0072C6E0();
        DbgDraw_setDepthWrite(&draw, 1);
        DbgDraw_setDepthTest(&draw, 0);
        DbgDraw_addMarker(&draw, anchor, D_00649110, 0.5f);
        DbgDraw_addMarker(&draw, tip, D_00649120, 0.5f);
        DbgDraw_addLine(&draw, anchor, D_00649110, bits(add(floats(anchor), scaled(floats(direction), length))), D_00649110);
        DbgDraw_addLine(&draw, anchor, D_00649230, bits(add(floats(anchor), scaled(floats(home), length))), D_00649230);
        Matrix m = makeFacingMatrix(anchor, direction, simd_Vector_make(one, one, one, 0.0f));
        DbgDraw_addAxes(&draw, &m);
    }
}

/* ---- AnimSimPiranha ---- */

/* The seven steps of the motion. */
struct PiranhaSteps {
    f32 rows[7][3];             /* PiranhaColumn */
};

enum PiranhaColumn {
    PIRANHA_FACTOR,             /* for the turn, with changesTurn */
    PIRANHA_TURN,               /* about y, radians */
    PIRANHA_TILT                /* the share of the random tilt about x */
};

extern "C" {
extern const PiranhaSteps animSimPiranha_steps;
extern s32 gameRandom;                          /* the state of the random numbers */
f32 Random_float(void *state, f32 least, f32 most) throw();
}

void AnimSimPiranha::update()
{
    Matrix *nodes = Animator_getModelMtxArray(animator);
    Matrix parentMtx = nodes[parent];
    Matrix local = animator->nodeSet.localTransform[node];
    PiranhaSteps steps = animSimPiranha_steps;
    s32 row = step / 2;
    f32 turn = steps.rows[row][PIRANHA_TURN];
    if (changesTurn)
        turn *= steps.rows[row][PIRANHA_FACTOR];
    f32 tilt = steps.rows[row][PIRANHA_TILT] * Random_float(&gameRandom, -2.0f, 1.5f) + 0.25f;
    f32 roll = Random_float(&gameRandom, -0.2f, 0.2f);
    nodes[node] = parentMtx * local * turnY(turn) * turnX(tilt) * turnZ(roll);
    step = (step + 1) % 14;
}

/* ---- AnimSimWing ---- */

void AnimSimWing::update()
{
    Matrix *nodes = Animator_getModelMtxArray(animator);
    Matrix parentMtx = nodes[parent];
    Matrix local = animator->nodeSet.localTransform[node];
    /* matching device: the fields are read into variables before the tests. */
    f32 *current = &phase;
    f32 change = speed;
    f32 before = *current;
    *current = right ? before + change : before - change;
    f32 middle = offset;
    f32 swing = fastSin(phase) * amplitude;
    f32 angle;
    if (right)
        angle = swing + middle;
    else
        angle = swing - middle;
    nodes[node] = parentMtx * local * turnY(angle);
}

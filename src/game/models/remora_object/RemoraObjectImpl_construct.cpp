/*
 * RemoraObjectImpl::RemoraObjectImpl(const simd::Octaword &type, Model *owner): a model of this type that hangs on owner.
 * The type has to be loaded. Nodes that the owner does not have are added to it, with the matrices of this model, so that
 * clothes can have nodes of their own. (In the executable owner is of the class Object, our Model.)
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

namespace simd {
/* matching device: with a constructor for copies. */
struct Octaword {
    u128 lo, hi;

    Octaword() {}
    Octaword(const Octaword &other) : lo(other.lo), hi(other.hi) {}
};
}
typedef simd::Octaword Name;
struct Model { u8 unknown[0xFC]; void *animator; };
struct NodeLink { s16 parent; };
struct NodeData { NodeLink *link; u8 unknown[12]; };
struct TreeData { u8 unknown[0x38]; NodeData *rows; };
struct Tables { u8 unknown[8]; TreeData *tree; };
struct ModelData { u8 unknown[0x10]; Tables tables; };
struct LoadedModel { s32 unknown_00; ModelData *data; u8 unknown[0x78]; };
struct Matrix { u128 row[4]; };

extern "C" {
extern char D_006ECE40[], D_006ECE58[], D_006ECDD8[];
extern Name D_006ECE20;
void ***i3rTable();
s32 I3rTable_find(void ***, const Name &);
void *_Znwj(unsigned);
void I3dModel_construct(LoadedModel *);
s32 I3rTable_getData(void ***, s32, s32);
s32 I3dModel_setData(LoadedModel *, s32, const Name &);
s32 I3dModel_getNodeCount(LoadedModel *);
s32 MemoryManager_allocate(s32, void *, void *);
s32 I3dModelData_getLocalMatrices(ModelData *, Matrix *);
const char *I3dModel_getNodeName(LoadedModel *, s32);
Name Octaword_fromText(const char *) throw();
s32 Animator_lookUpNode(void *, const Name &, s32);
void Animator_addNode(void *, const Name &, const Name &, Matrix *);
}

struct RemoraObjectImpl {
    Name name;
    Model *owner;
    LoadedModel *model;
    s32 next;
    Matrix *localMtx, *modelMtx;
    bool ready, shown;
    s32 capacity, nodes;
    RemoraObjectImpl(const Name &type, Model *owner);
};

RemoraObjectImpl::RemoraObjectImpl(const Name &type, Model *drawn)
{
    next = 0;
    owner = drawn;
    ready = false;
    shown = true;
    capacity = 0;
    nodes = 0;
    name = type;

    s32 id = I3rTable_find(i3rTable(), type);
    LoadedModel *a = (LoadedModel *)_Znwj(sizeof(LoadedModel));
    I3dModel_construct(a);
    model = a;
    I3dModel_setData(model, I3rTable_getData(i3rTable(), id, 0), type);
    localMtx = (Matrix *)MemoryManager_allocate(I3dModel_getNodeCount(model) * sizeof(Matrix), D_006ECE40, D_006ECDD8);
    modelMtx = (Matrix *)MemoryManager_allocate(I3dModel_getNodeCount(model) * sizeof(Matrix), D_006ECE58, D_006ECDD8);
    s32 count = I3dModel_getNodeCount(model);
    Matrix *matrices = localMtx;
    void *animator = drawn->animator;
    I3dModelData_getLocalMatrices(model->data, matrices);
    Tables *tables = &model->data->tables;
    for (s32 i = 0; i < count; ++i) {
        if (Animator_lookUpNode(animator, Octaword_fromText(I3dModel_getNodeName(model, i)), 0) < 0) {
            NodeData *row = (NodeData *)((s32)tables->tree->rows + (i << 4));
            NodeLink *link = row->link;
            Name nodeName = Octaword_fromText(I3dModel_getNodeName(model, i));
            s32 index = link->parent;
            Name parent = D_006ECE20;
            if (index > 0)
                parent = Octaword_fromText(I3dModel_getNodeName(model, index));
            Animator_addNode(animator, nodeName, parent, &localMtx[i]);
        }
    }
}

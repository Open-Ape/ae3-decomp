#include "common.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};
struct Model { u8 pad[0xFC]; void *skeleton; };
struct Joint { s16 parent; };
struct Record { Joint *joint; u8 pad[12]; };
struct JointTable { u8 pad[0x38]; Record *rows; };
struct Block { u8 pad[8]; JointTable *table; };
struct Data { u8 pad[0x10]; Block block; };
struct Asset { s32 state; Data *data; u8 pad[0x78]; };
struct Matrix { u128 row[4]; };

extern "C" {
extern char D_006ECE40[], D_006ECE58[], D_006ECDD8[];
extern Name D_006ECE20;
void ***i3rTable();
s32 I3rTable_find(void ***, const Name &);
void *_Znwj(unsigned);
void I3dModel_construct(Asset *);
s32 I3rTable_getData(void ***, s32, s32);
s32 I3dModel_setData(Asset *, s32, const Name &);
s32 I3dModel_getNodeCount(Asset *);
s32 MemoryManager_allocate(s32, void *, void *);
s32 I3dModelData_getLocalMatrices(Data *, Matrix *);
const char *I3dModel_getNodeName(Asset *, s32);
Name Octaword_fromText(const char *) throw();
s32 Animator_lookUpNode(void *, const Name &, s32);
void Animator_addNode(void *, const Name &, const Name &, Matrix *);
}

struct RemoraObjectImpl {
    Name key;
    Model *owner;
    Asset *asset;
    s32 state;
    Matrix *world, *local;
    bool dirty, active;
    s32 frame, flags;
    RemoraObjectImpl(const Name &, Model *);
};

RemoraObjectImpl::RemoraObjectImpl(const Name &input, Model *model)
{
    state = 0;
    owner = model;
    dirty = false;
    active = true;
    frame = 0;
    flags = 0;
    key = input;

    s32 id = I3rTable_find(i3rTable(), input);
    Asset *a = (Asset *)_Znwj(sizeof(Asset));
    I3dModel_construct(a);
    asset = a;
    I3dModel_setData(asset, I3rTable_getData(i3rTable(), id, 0), input);
    world = (Matrix *)MemoryManager_allocate(I3dModel_getNodeCount(asset) * sizeof(Matrix), D_006ECE40, D_006ECDD8);
    local = (Matrix *)MemoryManager_allocate(I3dModel_getNodeCount(asset) * sizeof(Matrix), D_006ECE58, D_006ECDD8);
    s32 count = I3dModel_getNodeCount(asset);
    Matrix *matrices = world;
    void *skeleton = model->skeleton;
    I3dModelData_getLocalMatrices(asset->data, matrices);
    Block *block = &asset->data->block;
    for (s32 i = 0; i < count; ++i) {
        if (Animator_lookUpNode(skeleton, Octaword_fromText(I3dModel_getNodeName(asset, i)), 0) < 0) {
            Record *row = (Record *)((s32)block->table->rows + (i << 4));
            Joint *joint = row->joint;
            Name name = Octaword_fromText(I3dModel_getNodeName(asset, i));
            s32 index = joint->parent;
            Name parent = D_006ECE20;
            if (index > 0)
                parent = Octaword_fromText(I3dModel_getNodeName(asset, index));
            Animator_addNode(skeleton, name, parent, &world[i]);
        }
    }
}

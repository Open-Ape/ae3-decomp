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
void ***func_00253074();
s32 func_00253260(void ***, const Name &);
void *_Znwj(unsigned);
void func_00253580(Asset *);
s32 func_00253390(void ***, s32, s32);
s32 func_002535D8(Asset *, s32, const Name &);
s32 func_00253680(Asset *);
s32 func_0036EDAC(s32, void *, void *);
s32 func_003AEEA8(Data *, Matrix *);
const char *func_00253698(Asset *, s32);
Name Octaword_fromText(const char *) throw();
s32 func_0023C194(void *, const Name &, s32);
void func_0023D17C(void *, const Name &, const Name &, Matrix *);
}

struct B_00268E7C {
    Name key;
    Model *owner;
    Asset *asset;
    s32 state;
    Matrix *world, *local;
    bool dirty, active;
    s32 frame, flags;
    B_00268E7C(const Name &, Model *);
};

B_00268E7C::B_00268E7C(const Name &input, Model *model)
{
    state = 0;
    owner = model;
    dirty = false;
    active = true;
    frame = 0;
    flags = 0;
    key = input;

    s32 id = func_00253260(func_00253074(), input);
    Asset *a = (Asset *)_Znwj(sizeof(Asset));
    func_00253580(a);
    asset = a;
    func_002535D8(asset, func_00253390(func_00253074(), id, 0), input);
    world = (Matrix *)func_0036EDAC(func_00253680(asset) * sizeof(Matrix), D_006ECE40, D_006ECDD8);
    local = (Matrix *)func_0036EDAC(func_00253680(asset) * sizeof(Matrix), D_006ECE58, D_006ECDD8);
    s32 count = func_00253680(asset);
    Matrix *matrices = world;
    void *skeleton = model->skeleton;
    func_003AEEA8(asset->data, matrices);
    Block *block = &asset->data->block;
    for (s32 i = 0; i < count; ++i) {
        if (func_0023C194(skeleton, Octaword_fromText(func_00253698(asset, i)), 0) < 0) {
            Record *row = (Record *)((s32)block->table->rows + (i << 4));
            Joint *joint = row->joint;
            Name name = Octaword_fromText(func_00253698(asset, i));
            s32 index = joint->parent;
            Name parent = D_006ECE20;
            if (index > 0)
                parent = Octaword_fromText(func_00253698(asset, index));
            func_0023D17C(skeleton, name, parent, &world[i]);
        }
    }
}

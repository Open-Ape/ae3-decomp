#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
struct Name { s128 a, b; };
struct Params_001A2440 {
    u8 pad[0x40];
    Name key;
    u8 pad60[0x60];
    char palette[0x60];
    u8 first[0x20], second[0x10C];
    s32 duration;
    s32 length;
    u8 pad254[4];
    s32 extra;
};
struct Table {
    u8 pad[0x38];
    u8 **entries;
    s32 count;
    u8 *get(s32 index) const { return index < count ? entries[index] : 0; }
};
struct Model_001A2440 {
    u8 pad[0x10];
    void *owner;
    u8 pad14[12];
    s32 resource;
    u8 pad24[0x5C];
    s128 position;
    bool flag90;
    u8 pad91[0x1B];
    bool flagAC;
    u8 padAD[15];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
};
struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *, bool, bool);
};
extern "C" {
Params_001A2440 *func_0018A028(const void *);
Table *func_0018A844(const Name *, u8);
Table *func_0018AADC(const Name *);
Model_001A2440 *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void func_00275460(Model_001A2440 *, void *, s128, s128, void *, const Name *);
void func_00275DD8(Model_001A2440 *, void *);
void func_00275E64(Model_001A2440 *, void *);
void func_00275EB8(Model_001A2440 *, s32);
void func_00275EA0(Model_001A2440 *, s32, f32, f32);
s32 func_0018A818();
const void *func_004A06CC();
s32 func_00277C40(Model_001A2440 *, const void *);
void func_00276DF4(Model_001A2440 *, u8 *, s32, s32);
void func_0017CFE8(ClutAnimation *, void *);
void func_0027735C(Model_001A2440 *, s32);
void func_0027738C(Model_001A2440 *, s32);
void *func_0021D898(void *, s128);
void func_00186E3C(void *, void *, const s128 *);
extern void *D_00647B84;
extern const Name D_006D32A0, D_006D32C0;
extern const char D_006D32E0[];
extern const u8 D_00733F90[];
extern const Name D_00733BF0, D_00733BD0;
s32 func_00276380(Model_001A2440 *, const Name *, s32);
struct Matrix_001A2440 { s128 rows[4]; };
Matrix_001A2440 *func_002764AC(Model_001A2440 *);
s32 func_00275E14(Model_001A2440 *);
}

struct Child_001A2440;
struct Link_001A2440 { Child_001A2440 *child; };

struct Child_001A2440 {
    struct Ops {
        u8 pad[0x48];
        s32 (*bind)(Child_001A2440 *, Link_001A2440 *);
    } *ops;
};
extern "C" void func_001A5AF4(Child_001A2440 *, void *, Name *, const void *,
                              const s128 *, const s128 *, const s128 *, s32, s32);

struct Actor_001A2440 {
    u8 pad0[0x4];
    void *parent;
    u8 pad8[0x4];
    Params_001A2440 *params;
    Model_001A2440 *model;
    s32 index;
    u8 pad18[0x48];
    s128 position;
    Table *clips, *palettes;
    u8 pad78[0x2E8];
    u8 attachment[0x60];
    void *base;
    u8 pad3C4[0xC];
    u8 origin[0x14];
    Model_001A2440 *m3E4;
    u8 pad3E8[0x8C];
    Model_001A2440 *m474;
    u8 pad478[0x8C];
    Model_001A2440 *m504;
    u8 data[0x48];
    Model_001A2440 *m550;
    u8 pad554[0x30];
    Model_001A2440 *m584;
    u8 pad588[0x138];
    f32 duration;
    f32 state;
    u8 pad6C8[0x4];
    s32 x, y, z;
    s32 left;
    s32 tick;
    s32 right;
    f32 angle;
    u8 pad6E8[0x8];
    Matrix_001A2440 leftMatrix;
    u8 pad730[0x40];
    Matrix_001A2440 rightMatrix;
    u8 pad7B0[0xD0];
    ClutAnimation primary;
    u8 pad8D8[0x8];
    Link_001A2440 link;
    u8 pad8E4[0xC];
    Child_001A2440 child;
};

extern "C" void func_001A2440(Actor_001A2440 *self, void *parent, s32, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    self->params = func_0018A028(key);
    self->position = *pos;
    self->clips = func_0018A844(&self->params->key, 1);
    Name name = D_006D32A0;
    self->palettes = func_0018AADC(&name);
    Model_001A2440 *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    func_00275460(m, parent, *a, *b, self->params->second, &name);
    m->position = *pos;
    self->model = m;
    m->flag11D = false;
    m->flagBC = true;
    func_00275DD8(m, self->params->first);
    if (self->params->extra)
        func_00275E64(self->model, self->params->second);
    func_00275EB8(self->model, 1);
    func_00275EA0(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = func_0018A818();
    self->model->flagAC = true;
    func_0027735C(self->model, 2);
    func_0027738C(self->model, 2);
    s32 index = func_00277C40(self->model, func_004A06CC());
    self->index = index < 0 ? 0 : index;
    void *target = func_0021D898(D_00647B84, *a);
    if (target) {
        self->base = self->origin;
        func_00186E3C(self->attachment, target, a);
    }
    Model_001A2440 *model = self->model;
    model->owner = self->data;
    self->m3E4 = model;
    self->m474 = model;
    self->m504 = model;
    self->m550 = model;
    self->m584 = model;
    func_00276DF4(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D32E0, false, true);
    u8 *entry = self->palettes->get(2);
    func_0017CFE8(&self->primary, (void *)((u32)entry + 16));
    Link_001A2440 *link = &self->link;
    name = D_006D32C0;
    s32 value = func_00275E14(self->model);
    func_001A5AF4(&self->child, parent, &name, D_00733F90, a, b, pos, value, self->params->length);
    link->child = &self->child;
    self->child.ops->bind(&self->child, link);
    self->duration = self->params->duration;
    self->state = 0.0f;
    self->left = func_00276380(self->model, &D_00733BF0, 0);
    self->right = func_00276380(self->model, &D_00733BD0, 0);
    Matrix_001A2440 *matrices = func_002764AC(self->model);
    self->leftMatrix = matrices[self->left];
    self->rightMatrix = matrices[self->right];
    self->angle = 3.1415927f;
    self->x = self->tick = self->z = self->y = 0;
}

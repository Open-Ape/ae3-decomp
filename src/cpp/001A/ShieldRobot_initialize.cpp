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
Params_001A2440 *enemy_System_findProfileOrDefault(const void *);
Table *enemy_System_acquireAnimSequences(const Name *, u8);
Table *enemy_System_acquireClutSequences(const Name *);
Model_001A2440 *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void Puppet_construct(Model_001A2440 *, void *, s128, s128, void *, const Name *);
void Puppet_addShapes(Model_001A2440 *, void *);
void Puppet_addCollision(Model_001A2440 *, void *);
void Puppet_setCulling(Model_001A2440 *, s32);
void Puppet_setDetailRange(Model_001A2440 *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
const void *enemy_getCenterMarkName();
s32 Puppet_findMark(Model_001A2440 *, const void *);
void Puppet_play(Model_001A2440 *, u8 *, s32, s32);
void ClutAnimation_setClip(ClutAnimation *, void *);
void Puppet_reserveSounds(Model_001A2440 *, s32);
void Puppet_reserveEffects(Model_001A2440 *, s32);
void *NavGraph_findTriangle(void *, s128);
void NavMover_start(void *, void *, const s128 *);
extern void *navGraph_enemies;
extern const Name D_006D32A0, D_006D32C0;
extern const char D_006D32E0[];
extern const u8 D_00733F90[];
extern const Name D_00733BF0, D_00733BD0;
s32 Puppet_findNode(Model_001A2440 *, const Name *, s32);
struct Matrix_001A2440 { s128 rows[4]; };
Matrix_001A2440 *Puppet_getLocalMatrices(Model_001A2440 *);
s32 Puppet_getShapeCount(Model_001A2440 *);
}

struct Child_001A2440;
struct Link_001A2440 { Child_001A2440 *child; };

struct Child_001A2440 {
    struct Ops {
        u8 pad[0x48];
        s32 (*bind)(Child_001A2440 *, Link_001A2440 *);
    } *ops;
};
extern "C" void enemy_Shield_initialize(Child_001A2440 *, void *, Name *, const void *,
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

/* Creates the robot and its shield, links their actions to the model and starts navigation if a triangle is found. */
extern "C" void ShieldRobot_initialize(Actor_001A2440 *self, void *parent, s32, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    self->params = enemy_System_findProfileOrDefault(key);
    self->position = *pos;
    self->clips = enemy_System_acquireAnimSequences(&self->params->key, 1);
    Name name = D_006D32A0;
    self->palettes = enemy_System_acquireClutSequences(&name);
    Model_001A2440 *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(m, parent, *a, *b, self->params->second, &name);
    m->position = *pos;
    self->model = m;
    m->flag11D = false;
    m->flagBC = true;
    Puppet_addShapes(m, self->params->first);
    if (self->params->extra)
        Puppet_addCollision(self->model, self->params->second);
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = enemy_System_getAnimAttributeTable();
    self->model->flagAC = true;
    Puppet_reserveSounds(self->model, 2);
    Puppet_reserveEffects(self->model, 2);
    s32 index = Puppet_findMark(self->model, enemy_getCenterMarkName());
    self->index = index < 0 ? 0 : index;
    void *target = NavGraph_findTriangle(navGraph_enemies, *a);
    if (target) {
        self->base = self->origin;
        NavMover_start(self->attachment, target, a);
    }
    Model_001A2440 *model = self->model;
    model->owner = self->data;
    self->m3E4 = model;
    self->m474 = model;
    self->m504 = model;
    self->m550 = model;
    self->m584 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D32E0, false, true);
    u8 *entry = self->palettes->get(2);
    ClutAnimation_setClip(&self->primary, (void *)((u32)entry + 16));
    Link_001A2440 *link = &self->link;
    name = D_006D32C0;
    s32 value = Puppet_getShapeCount(self->model);
    enemy_Shield_initialize(&self->child, parent, &name, D_00733F90, a, b, pos, value, self->params->length);
    link->child = &self->child;
    self->child.ops->bind(&self->child, link);
    self->duration = self->params->duration;
    self->state = 0.0f;
    self->left = Puppet_findNode(self->model, &D_00733BF0, 0);
    self->right = Puppet_findNode(self->model, &D_00733BD0, 0);
    Matrix_001A2440 *matrices = Puppet_getLocalMatrices(self->model);
    self->leftMatrix = matrices[self->left];
    self->rightMatrix = matrices[self->right];
    self->angle = 3.1415927f;
    self->x = self->tick = self->z = self->y = 0;
}

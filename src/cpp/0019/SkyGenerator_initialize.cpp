#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
struct Name { s128 a, b; };
struct Params_00196444 {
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
struct Model_00196444 {
    u8 pad[0x10];
    void *owner;
    u8 pad14[12];
    s32 resource;
    u8 pad24[0x5C];
    s128 position;
    bool flag90;
    u8 pad91[0x10];
    bool flagA1;
    u8 padA2[10];
    bool flagAC;
    u8 padAD[3];
    f32 first, second;
    u8 padB8[4];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
    u8 pad11E[0x58];
    bool flag176;
};
struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *, bool, bool);
};
extern "C" {
Params_00196444 *enemy_System_findProfileOrDefault(const void *);
Table *enemy_System_acquireAnimSequences(const Name *, u8);
Table *enemy_System_acquireClutSequences(const Name *);
Model_00196444 *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void Puppet_construct(Model_00196444 *, void *, s128, s128, void *, const Name *);
void Puppet_addShapes(Model_00196444 *, void *);
void Puppet_addCollision(Model_00196444 *, void *);
void Puppet_setCulling(Model_00196444 *, s32);
s32 enemy_System_getAnimAttributeTable();
void Puppet_play(Model_00196444 *, u8 *, s32, s32);
void ClutAnimation_setClip(ClutAnimation *, void *);
void Puppet_reserveEffects(Model_00196444 *, s32);
extern const Name D_006D1E80, D_006D1EA0, D_006D1EC0, D_006D1EE0;
extern const char D_006D1F00[], D_006D1F10[], D_006D1F20[];
void Puppet_attachModel(Model_00196444 *, const Name *);
void SkyGenerator_bindLooseParts(void *);
void *enemy_System_findPlaceGroup(const void *, void *);
void CurvePath_start(void *);
void SkyGeneratorPathSource_beginFirstSegment(void *);
s32 Puppet_findNode(Model_00196444 *, const Name *, s32);
struct Matrix_00196444 { s128 rows[4]; };
Matrix_00196444 *Puppet_getLocalMatrices(Model_00196444 *);
}

struct Actor_00196444 {
    u8 pad0[0x4];
    void *parent;
    u8 pad8[0x8];
    Params_00196444 *params;
    Model_00196444 *model;
    Table *clips, *palettes;
    u8 pad20[0x354];
    Model_00196444 *m374;
    u8 pad378[0x8C];
    Model_00196444 *m404;
    u8 data[0x48];
    Model_00196444 *m450;
    u8 pad454[0x6C];
    s128 position;
    u8 pad4D0[0x4];
    f32 duration;
    u8 pad4D8[0x1A8];
    ClutAnimation primary, secondary, third;
    u8 pad788[0xA4];
    s32 slots[16];
    void *handle;
    u8 pad870[0x4];
    u8 nameBuffer[12];
    u8 state[0x70];
    u8 substate[0x40];
    s128 history[6];
    u8 pad990[0x20];
    s32 index;
    f32 x, y, z;
    u8 pad9C0[0x4];
    s32 bone;
    u8 pad9C8[0x8];
    Matrix_00196444 transform;
    f32 u, v;
    u8 padA18[0x9];
    bool active;
};

/* Builds the flying machine that produces robots: model with two wings, animations, palettes, flight path if the stage
 * has one, and an empty list of 16 robots. */
extern "C" void SkyGenerator_initialize(Actor_00196444 *self, void *parent, const void *resource, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    self->position = *pos;
    self->params = enemy_System_findProfileOrDefault(key);
    self->clips = enemy_System_acquireAnimSequences(&self->params->key, 1);
    Name name = D_006D1E80;
    self->palettes = enemy_System_acquireClutSequences(&name);
    Model_00196444 *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(m, parent, *a, *b, self->params->second, &name);
    self->model = m;
    name = D_006D1EA0;
    Puppet_attachModel(m, &name);
    name = D_006D1EC0;
    Puppet_attachModel(self->model, &name);
    Model_00196444 *loaded = self->model;
    loaded->position = *pos;
    loaded->flag11D = false;
    loaded->flagBC = true;
    Puppet_addShapes(loaded, self->params->first);
    if (self->params->extra)
        Puppet_addCollision(self->model, self->params->second);
    Puppet_setCulling(self->model, 1);
    self->model->resource = enemy_System_getAnimAttributeTable();
    self->model->flagA1 = false;
    Puppet_reserveEffects(self->model, 2);
    Model_00196444 *updated = self->model;
    updated->flagAC = true;
    updated->first = 20.0f;
    updated->second = 200.0f;
    updated->flag176 = false;
    SkyGenerator_bindLooseParts(self);
    Model_00196444 *model = self->model;
    model->owner = self->data;
    self->m374 = model;
    self->m404 = model;
    self->m450 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D1F00, false, true);
    u8 *entry = self->palettes->get(2);
    ClutAnimation_setClip(&self->primary, (void *)((u32)entry + 16));
    self->secondary.initialize(D_006D1F10, false, false);
    ClutAnimation_setClip(&self->secondary, self->palettes->get(0));
    self->third.initialize(D_006D1F20, false, false);
    ClutAnimation_setClip(&self->third, self->palettes->get(3));
    self->duration = self->params->duration;
    for (s32 i = 0; i < 16; ++i)
        self->slots[i] = 0;
    self->handle = enemy_System_findPlaceGroup(resource, self->nameBuffer);
    if (self->handle) {
        CurvePath_start(self->state);
        SkyGeneratorPathSource_beginFirstSegment(self->substate);
    }
    name = D_006D1EE0;
    f32 zero = 0.0f;
    /* matching device: finish the name copy before clearing the position. */
    asm("" : "+f"(zero) : "m"(name));
    self->y = zero;
    self->z = self->x = zero;
    /* matching device: reload the model after clearing y. */
    asm("" : "+m"(self->model) : "m"(name.b), "m"(self->y));
    self->bone = Puppet_findNode(self->model, &name, 0);
    Matrix_00196444 *base = Puppet_getLocalMatrices(self->model);
    self->transform = base[self->bone];
    self->v = self->u = zero;
    self->index = 0;
    for (s32 i = 0; i < 6; ++i)
        self->history[i] = *a;
    self->active = false;
}

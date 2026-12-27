#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
struct Name { s128 a, b; };
struct Params_00194B50 {
    u8 pad[0x40];
    Name key;
    u8 pad60[0x60];
    char palette[0x60];
    u8 first[0x20], second[0x10C];
    s32 duration;
    u8 pad250[8];
    s32 extra;
};
struct Table {
    u8 pad[0x38];
    u8 **entries;
    s32 count;
    u8 *get(s32 index) const { return index < count ? entries[index] : 0; }
};
struct Model_00194B50 {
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
Params_00194B50 *enemy_System_findProfileOrDefault(const void *);
Table *enemy_System_acquireAnimSequences(const Name *, u8);
Table *enemy_System_acquireClutSequences(const Name *);
Model_00194B50 *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void Puppet_construct(Model_00194B50 *, void *, s128, s128, void *, const Name *);
void Puppet_addShapes(Model_00194B50 *, void *);
void Puppet_addCollision(Model_00194B50 *, void *);
void Puppet_setCulling(Model_00194B50 *, s32);
void Puppet_setDetailRange(Model_00194B50 *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
const void *enemy_getCenterMarkName();
s32 Puppet_findMark(Model_00194B50 *, const void *);
void Puppet_play(Model_00194B50 *, u8 *, s32, s32);
void ClutAnimation_setClip(ClutAnimation *, void *);
void *NavGraph_findTriangle(void *, s128);
void NavMover_start(void *, void *, const s128 *);
extern void *navGraph_enemies;
extern const Name D_006D1C80;
extern const char D_006D1CA0[], D_006D1CB0[];
}

struct Actor_00194B50 {
    u8 pad[4];
    void *parent;
    u8 pad8[8];
    Params_00194B50 *params;
    Model_00194B50 *model;
    s32 index;
    u8 pad1C[0x44];
    Table *clips, *palettes;
    u8 pad68[0x2E8];
    u8 attachment[0x74];
    Model_00194B50 *m3C4;
    u8 pad3C8[0x8C];
    Model_00194B50 *m454;
    u8 data[0x48];
    Model_00194B50 *m4A0;
    u8 pad4A4[0x68];
    f32 duration;
    u8 pad510[0x270];
    ClutAnimation primary, secondary;
    u8 pad830[0xA4];
    s32 slots[16];
};

/* Prepares the ground generator's model, animations, palettes and 16 empty enemy slots, attaching it to the navigation
 * mesh if a triangle is found. */
extern "C" void GroundGenerator_initialize(Actor_00194B50 *self, void *parent, s32, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    self->params = enemy_System_findProfileOrDefault(key);
    self->clips = enemy_System_acquireAnimSequences(&self->params->key, 1);
    Name name = D_006D1C80;
    self->palettes = enemy_System_acquireClutSequences(&name);
    Model_00194B50 *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(m, parent, *a, *b, self->params->second, &name);
    m->position = *pos;
    self->model = m;
    m->flag11D = false;
    m->flagBC = true;
    Puppet_addShapes(m, self->params->second);
    if (self->params->extra)
        Puppet_addCollision(self->model, self->params->second);
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = enemy_System_getAnimAttributeTable();
    s32 index = Puppet_findMark(self->model, enemy_getCenterMarkName());
    self->index = index < 0 ? 0 : index;
    void *target = NavGraph_findTriangle(navGraph_enemies, *a);
    if (target)
        NavMover_start(self->attachment, target, a);
    Model_00194B50 *model = self->model;
    model->owner = self->data;
    self->m3C4 = model;
    self->m454 = model;
    self->m4A0 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D1CA0, false, false);
    ClutAnimation_setClip(&self->primary, self->palettes->get(2));
    self->secondary.initialize(D_006D1CB0, false, false);
    ClutAnimation_setClip(&self->secondary, self->palettes->get(0));
    self->duration = self->params->duration;
    for (s32 i = 0; i < 16; ++i)
        self->slots[i] = 0;
}

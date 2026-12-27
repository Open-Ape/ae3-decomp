#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
struct Name { s128 a, b; };
struct Params_001AEB90 {
    u8 pad[0x40];
    Name key;
    Name key2, key3, key4;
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
struct Model_001AEB90 {
    u8 pad[0x10];
    void *owner;
    u8 pad14[4];
    void *target;
    u8 pad1C[4];
    s32 resource;
    u8 pad24[0x5C];
    s128 position;
    bool flag90;
    u8 pad91[0x11];
    bool flagA2;
    u8 padA3;
    s32 state;
    u8 padA8[4];
    bool flagAC;
    u8 padAD[3];
    f32 first, second;
    u8 padB8[4];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
};
struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *, bool, bool);
};
extern "C" {
Params_001AEB90 *enemy_System_findProfileOrDefault(const void *);
Table *enemy_System_acquireAnimSequences(const Name *, u8);
Table *enemy_System_acquireClutSequences(const Name *);
Model_001AEB90 *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void Puppet_construct(Model_001AEB90 *, void *, s128, s128, void *, const Name *);
void Puppet_addShapes(Model_001AEB90 *, void *);
void Puppet_addCollision(Model_001AEB90 *, void *);
void Puppet_setCulling(Model_001AEB90 *, s32);
void Puppet_setDetailRange(Model_001AEB90 *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
const void *enemy_getCenterMarkName();
s32 Puppet_findMark(Model_001AEB90 *, const void *);
void Puppet_play(Model_001AEB90 *, u8 *, s32, s32);
void ClutAnimation_setClip(ClutAnimation *, void *);
void Puppet_reserveSounds(Model_001AEB90 *, s32);
void Puppet_reserveEffects(Model_001AEB90 *, s32);
void *NavGraph_findTriangle(void *, s128);
void NavMover_start(void *, void *, const s128 *);
extern void *navGraph_enemies;
s32 stage_isSnakeGame();
s32 Puppet_replaceTexture(Model_001AEB90 *, const Name *, const Name *);
s32 Puppet_findNode(Model_001AEB90 *, const Name *, s32);
const char *stage_getAreaName();
s32 snprintf(char *, u32, const char *, ...);
void *getGameValues();
s32 Variables_getNumber(void *, const Name *);
void Puppet_show(Model_001AEB90 *, s32);
extern const Name D_006D4850, D_006D4870, D_006D4890, D_006D48B0;
extern const char D_006D4950[], D_006D4960[], D_006D4970[];
extern const Name D_006D48D0, D_006D48F0, D_006D4910, D_006D4930;
void enemy_MonkeyUfo_bindLooseParts(void *);
void enemy_MonkeyUfoLaser_initialize(void *, void *);
}

struct Child_001AEB90;
struct Link_001AEB90 { Child_001AEB90 *child; };
struct Child_001AEB90 {
    struct Ops {
        u8 pad[0x34];
        s32 (*bind)(Child_001AEB90 *, Link_001AEB90 *);
    } *ops;
};

struct Actor_001AEB90 {
    u8 pad0[0x4];
    void *parent;
    u8 pad8[0x14];
    s32 state;
    Params_001AEB90 *params;
    Model_001AEB90 *model;
    s32 index;
    u8 pad2C[0x44];
    Table *clips, *palettes;
    u8 pad78[0x2E8];
    u8 attachment[0x60];
    void *base;
    u8 pad3C4[0xC];
    u8 origin[0x14];
    Model_001AEB90 *m3E4;
    u8 pad3E8[0x8C];
    Model_001AEB90 *m474;
    u8 pad478[0x3C];
    Model_001AEB90 *m4B4;
    u8 pad4B8[0xAC];
    Model_001AEB90 *m564;
    u8 pad568[0x54];
    Model_001AEB90 *m5BC;
    u8 data[0x48];
    Model_001AEB90 *m608;
    u8 pad60C[0x5C];
    void *cursor;
    u8 pad66C[0x8];
    u8 buffer[4];
    u8 pad678[0x70];
    s32 x, y;
    u8 pad6F0[0x8];
    s32 tick;
    f32 duration;
    u8 pad700[0x2];
    bool enabled, active;
    u8 pad704[0xDC];
    ClutAnimation primary, secondary;
    u8 pad890[0x20];
    Link_001AEB90 link;
    u8 pad8B4[0xC];
    Child_001AEB90 child;
    u8 pad8C4[0x2FC];
    u8 effect[0x28];
    u8 padBE8[0xD68];
    Name name;
    s32 bones[4];
};

static inline Model_001AEB90 *modelAfterCopy(Actor_001AEB90 *self, const Name &key)
{
    /* matching device: finish copying the local name before reloading the model. */
    asm("" : "+m"(self->model) : "m"(key));
    return self->model;
}

/* Builds the small UFO of a monkey at its place: model, animations, palettes, laser and seat, with other textures in
 * the snake game. */
extern "C" void enemy_MonkeyUfo_initialize(Actor_001AEB90 *self, void *parent, const char *id, const void *key,
                              const s128 *a, const s128 *b, const s128 *)
{
    self->state = 0;
    self->parent = parent;
    self->params = enemy_System_findProfileOrDefault(key);
    self->clips = enemy_System_acquireAnimSequences(&self->params->key, 1);
    self->palettes = enemy_System_acquireClutSequences(&self->params->key4);
    Name name;
    Model_001AEB90 *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(m, parent, *a, *b, self->params->second, &name);
    self->model = m;
    m->flag11D = false;
    m->flagBC = true;
    Puppet_addShapes(m, self->params->first);
    union {
        Name other;
        char text[32];
    } temp;
    if (stage_isSnakeGame()) {
        Puppet_addCollision(self->model, self->params->second);
        name = D_006D4850;
        temp.other = D_006D4870;
        Puppet_replaceTexture(modelAfterCopy(self, name), &temp.other, &name);
        temp.other = D_006D4890;
        name = D_006D48B0;
        Puppet_replaceTexture(modelAfterCopy(self, temp.other), &name, &temp.other);
    }
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = enemy_System_getAnimAttributeTable();
    Model_001AEB90 *loaded = self->model;
    loaded->flagAC = true;
    loaded->second = 100.0f;
    loaded->first = 10.0f;
    Puppet_reserveSounds(self->model, 2);
    Puppet_reserveEffects(self->model, 2);
    enemy_MonkeyUfo_bindLooseParts(self);
    s32 index = Puppet_findMark(self->model, enemy_getCenterMarkName());
    self->index = index < 0 ? 0 : index;
    enemy_MonkeyUfoLaser_initialize(self->effect, self->model->target);
    void *target = NavGraph_findTriangle(navGraph_enemies, *a);
    if (target) {
        self->base = self->origin;
        NavMover_start(self->attachment, target, a);
    }
    Model_001AEB90 *model = self->model;
    model->owner = self->data;
    self->m3E4 = model;
    self->m474 = model;
    self->m4B4 = model;
    self->m564 = model;
    self->m5BC = model;
    self->m608 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D4950, false, true);
    u8 *entry = self->palettes->get(2);
    ClutAnimation_setClip(&self->primary, (void *)((u32)entry + 16));
    self->secondary.initialize(D_006D4960, false, false);
    ClutAnimation_setClip(&self->secondary, self->palettes->get(1));
    self->duration = self->params->duration;
    self->link.child = &self->child;
    self->child.ops->bind(&self->child, &self->link);
    temp.other = D_006D48D0;
    self->bones[0] = Puppet_findNode(self->model, &temp.other, 0);
    temp.other = D_006D48F0;
    self->bones[1] = Puppet_findNode(modelAfterCopy(self, temp.other), &temp.other, 0);
    temp.other = D_006D4910;
    self->bones[2] = Puppet_findNode(modelAfterCopy(self, temp.other), &temp.other, 0);
    temp.other = D_006D4930;
    self->bones[3] = Puppet_findNode(modelAfterCopy(self, temp.other), &temp.other, 0);
    self->cursor = self->buffer;
    self->tick = self->y = self->x = 0;
    self->active = false;
    snprintf(temp.text, sizeof(temp.text), D_006D4970, id, stage_getAreaName());
    Name *output = &name;
    /* matching device: set up the text argument before the output name. */
    asm("" : "+r"(output));
    Octaword_fromText(output, temp.text);
    self->name = name;
    if ((u8)Variables_getNumber(getGameValues(), &self->name)) {
        Puppet_show(self->model, 0);
        self->model->flagA2 = false;
        self->model->state = 0;
        self->enabled = false;
    }
}

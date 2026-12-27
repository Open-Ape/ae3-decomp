#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
typedef int Words __attribute__((vector_size(16)));
/* matching device: a word vector in the upper half orders that half's store after
   the actor store before it, while the lower half stays independent. */
struct Name { s128 a; Words b; };
struct Params {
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
struct Model {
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
Params *enemy_System_findProfileOrDefault(const void *);
Table *enemy_System_acquireAnimSequences(const Name *, u8);
Table *enemy_System_acquireClutSequences(const Name *);
Model *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
/* matching device: the last two arguments are pointers; the matched definition declares words. */
void Puppet_construct(Model *, void *, s128, s128, void *, const Name *);
/* matching device: the matched definition declares the second argument as a word. */
void Puppet_addShapes(Model *, void *);
/* matching device: the matched definition declares the second argument as a word. */
void Puppet_addCollision(Model *, void *);
void Puppet_setCulling(Model *, s32);
/* matching device: the matched definition names only the first argument. */
void Puppet_setDetailRange(Model *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
const void *enemy_getCenterMarkName();
s32 Puppet_findMark(Model *, const void *);
/* matching device: the matched definition declares the second argument as a word. */
void Puppet_play(Model *, u8 *, s32, s32);
void ClutAnimation_setClip(ClutAnimation *, void *);
/* matching device: the matched definition names only the first argument. */
void Puppet_reserveSounds(Model *, s32);
/* matching device: the matched definition names only the first argument. */
void Puppet_reserveEffects(Model *, s32);
void *NavGraph_findTriangle(void *, s128);
/* matching device: the matched definition declares the second argument as a word. */
void NavMover_start(void *, void *, const s128 *);
extern void *navGraph_enemies;
/* matching device: declared with a word result; the matched definition returns a byte. */
s32 stage_isSnakeGame();
/* matching device: the matched definition names only the first argument. */
s32 Puppet_replaceTexture(Model *, const Name *, const Name *);
s32 Puppet_findNode(Model *, const Name *, s32);
const char *stage_getAreaName();
s32 snprintf(char *, u32, const char *, ...);
void *getGameValues();
s32 Variables_getNumber(void *, const Name *);
void Puppet_show(Model *, s32);
extern const Name D_006D29C0, D_006D29E0, D_006D2A00, D_006D2A20;
extern const char D_006D2A40[], D_006D2A50[], D_006D2A68[];
extern const Name D_006D29A0, D_007335B0;
void PowerLoader_bindLooseParts(void *);
struct Matrix { s128 rows[4]; };
Matrix *Puppet_getLocalMatrices(Model *);
}

struct Child;
struct Link { Child *child; };
struct Child {
    struct Ops {
        u8 pad[0x34];
        s32 (*bind)(Child *, Link *);
    } *ops;
};

struct Actor {
    u8 pad0[0x4];
    void *parent;
    u8 pad8[0x10];
    s32 state;
    Params *params;
    Model *model;
    s32 index;
    u8 pad28[0x48];
    Table *first, *second, *clips, *palettes;
    u8 pad80[0x2E0];
    u8 attachment[0x60];
    void *base;
    u8 pad3C4[0xC];
    u8 origin[0x14];
    Model *m3E4;
    u8 pad3E8[0x8C];
    Model *m474;
    u8 pad478[0x8C];
    Model *m504;
    u8 data[0x48];
    Model *m550;
    u8 pad554[0x3C];
    Model *m590;
    u8 pad594[0xC8];
    void *cursor;
    u8 pad660[0x8];
    u8 buffer[4];
    u8 pad66C[0x78];
    f32 duration, timer;
    bool enabled, flagED, flagEE;
    u8 pad6EF[0x5];
    s32 x, y, bone;
    bool active;
    u8 pad701[0xF];
    Matrix transform;
    u8 pad750[0xD0];
    ClutAnimation primary, secondary;
    Link link;
    u8 pad8D4[0xC];
    Child child;
    u8 pad8E4[0x270C];
    Name name;
};

/* Prepares the power loader's model, two sets of animations and a shared palette sequence, hiding the model if its
 * saved flag is set. */
extern "C" void PowerLoader_initialize(Actor *self, void *parent, const char *id, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->state = 0;
    self->parent = parent;
    self->params = enemy_System_findProfileOrDefault(key);
    self->first = enemy_System_acquireAnimSequences(&self->params->key, 1);
    self->second = enemy_System_acquireAnimSequences(&self->params->key2, 1);
    self->clips = self->first;
    Name name;
    name.a = D_006D29A0.a;
    name.b = D_006D29A0.b;
    self->palettes = enemy_System_acquireClutSequences(&name);
    Model *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(m, parent, *a, *b, self->params->second, &name);
    m->position = *pos;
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
        name = D_006D29C0;
        temp.other = D_006D29E0;
        Puppet_replaceTexture(self->model, &temp.other, &name);
        temp.other = D_006D2A00;
        name = D_006D2A20;
        Puppet_replaceTexture(self->model, &name, &temp.other);
    }
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = enemy_System_getAnimAttributeTable();
    self->model->flagAC = true;
    Puppet_reserveSounds(self->model, 2);
    Puppet_reserveEffects(self->model, 2);
    PowerLoader_bindLooseParts(self);
    s32 index = Puppet_findMark(self->model, enemy_getCenterMarkName());
    self->index = index < 0 ? 0 : index;
    void *target = NavGraph_findTriangle(navGraph_enemies, *a);
    if (target) {
        self->base = self->origin;
        NavMover_start(self->attachment, target, a);
    }
    Model *model = self->model;
    model->owner = self->data;
    self->m3E4 = model;
    self->m474 = model;
    self->m504 = model;
    self->m550 = model;
    self->m590 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D2A40, false, true);
    u8 *entry = self->palettes->get(2);
    ClutAnimation_setClip(&self->primary, (void *)((u32)entry + 16));
    self->secondary.initialize(D_006D2A50, false, false);
    ClutAnimation_setClip(&self->secondary, self->palettes->get(1));
    self->duration = self->params->duration;
    self->timer = 0.0f;
    self->bone = Puppet_findNode(self->model, &D_007335B0, 0);
    Matrix *matrices = Puppet_getLocalMatrices(self->model);
    Matrix *src = (Matrix *)((self->bone * sizeof(Matrix)) + (u32)matrices);
    self->transform = *src;
    self->active = true;
    self->y = self->x = 0;
    self->flagED = self->flagEE = false;
    self->cursor = self->buffer;
    self->link.child = &self->child;
    self->child.ops->bind(&self->child, &self->link);
    snprintf(temp.text, sizeof(temp.text), D_006D2A68, id, stage_getAreaName());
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

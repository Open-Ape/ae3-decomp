#include "common.h"
#include "name_compare.h"

/* The packed comparison leaves one halfword mask per lane; all ones means equal. */
static inline s32 equalLow(s128 a, s128 b)
{
    s32 result;
    u64 n = nameDifference(a, b);
    /* matching device: test the 64-bit mask; volatile keeps it ahead of the flag clear. */
    asm volatile("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}
struct Name {
    union {
        struct { s128 lo, hi; };
        char text[32];
    };
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
    /* matching device: the first test clears its result in the branch delay slot. */
    bool lateClear(const Name &n) const
    {
        s32 first = equalLow(lo, n.lo);
        bool same = false;
        if (first)
            same = sameName(hi, n.hi);
        return same;
    }
};

/* matching device: -mvu0-use-vf1-vf31 allows subtraction of the model translation. */
typedef float Vec __attribute__((vector_size(16)));
typedef s128 OT;
struct Matrix { Vec row[4]; Matrix(); };

struct Params {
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
struct Model {
    u8 pad[0x10];
    void *owner;
    u8 pad14[12];
    s32 resource;
    u8 pad24[0x1C];
    Vec origin;
    u8 pad50[0x30];
    s128 position;
    bool flag90;
    u8 pad91[0x1B];
    bool flagAC;
    u8 padAD[15];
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
Params *enemy_System_findProfileOrDefault(const void *);
Table *enemy_System_acquireAnimSequences(const Name *, u8);
Table *enemy_System_acquireClutSequences(const Name *);
Model *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
/* matching device: both directions travel as quadwords and the last two arguments are pointers here. */
void Puppet_construct(Model *, void *, s128, s128, void *, const Name *);
/* matching device: the names are passed by address; the definition takes a word. */
void Puppet_addShapes(Model *, void *);
void Puppet_addCollision(Model *, void *);
void Puppet_setCulling(Model *, s32);
/* matching device: this caller also passes a mode and a range that the definition forwards without naming. */
void Puppet_setDetailRange(Model *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
const void *enemy_getCenterMarkName();
s32 Puppet_findMark(Model *, const void *);
void Puppet_play(Model *, u8 *, s32, s32);
void ClutAnimation_setClip(ClutAnimation *, void *);
/* matching device: this caller also passes the value that the next two definitions forward without naming. */
void Puppet_reserveSounds(Model *, s32);
void Puppet_reserveEffects(Model *, s32);
/* matching device: the result is unused here. */
void Puppet_getMarkMatrix(Model *, s32, Matrix *);
s32 Puppet_findNode(Model *, const Name *, s32);
s32 Puppet_getShapeCount(Model *);
extern const Name D_006D0C50, D_006D0C70, D_006D0C90, D_006D0CB0, D_006D0CD0;
extern const char D_006D0CF0[], D_006D0D00[];
extern const u8 D_00732AB0[];
extern u8 D_006D1538[], D_0063F2C0[], D_0063F2E0[], D_0063F300[];
}

struct Child;
struct Link { Child *child; };

struct Child {
    struct Ops {
        u8 pad[0x48];
        s32 (*bind)(Child *, Link *);
    } *ops;
};
extern "C" void enemy_Shield_initialize(Child *, void *, Name *, const void *,
                              const s128 *, const s128 *, const s128 *, s32, s32);

struct Actor {
    u8 pad[4];
    void *parent;
    u8 pad8[0x14];
    Params *params;
    Model *model;
    s32 bone, index;
    u8 pad2C[0x44];
    OT offset;
    s128 position;
    Table *clips, *palettes;
    u8 pad98[0x3BC];
    Model *m454;
    u8 pad458[0x8C];
    Model *m4E4;
    u8 pad4E8[0x3C];
    Model *m524;
    u8 pad528[0xA4];
    Model *m5CC;
    u8 data[0x48];
    Model *m618;
    u8 pad61C[0x38];
    Model *m654;
    u8 pad658[0x4C];
    Model *m6A4;
    u8 pad6A8[0x100];
    s32 type;
    u8 pad7AC[8];
    f32 duration, timer, phase;
    bool active;
    u8 pad7C1[0xDF];
    Link link;
    u8 pad8A4[0xC];
    Child child;
    u8 pad8B4[0x3BC];
    f32 length;
    u8 padC74[0x1C];
    ClutAnimation primary, secondary;
    u8 padD40[0x58];
    u8 *table;
};

/* Builds the Butanko robot at its place: chooses one of three kinds by its name, creates model, animations and
 * palettes and, for one kind, its shield. */
extern "C" void enemy_Butanko_initialize(Actor *self, void *parent, s32, const Name *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    Name first, name;
    self->parent = parent;
    first = D_006D0C50;
    if (key->lateClear(first)) {
        self->type = 1;
        self->table = D_0063F2E0;
    } else {
        name = D_006D0C70;
        if (*key == name) {
            self->type = 2;
            self->table = D_0063F300;
        } else {
            self->type = 0;
            self->table = D_0063F2C0;
        }
    }
    self->params = enemy_System_findProfileOrDefault(key);
    self->position = *pos;
    self->clips = enemy_System_acquireAnimSequences(&self->params->key, 1);
    name = D_006D0C90;
    self->palettes = enemy_System_acquireClutSequences(&name);
    Model *m = _Znwj(0x180);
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
    self->model->flag90 = true;
    s32 index = Puppet_findMark(self->model, enemy_getCenterMarkName());
    self->index = index < 0 ? 0 : index;
    name.lo = D_006D0CB0.lo;
    name.hi = D_006D0CB0.hi;
    self->bone = Puppet_findNode(self->model, &name, 0);
    self->model->flag176 = false;
    Matrix matrix;
    Puppet_getMarkMatrix(self->model, self->index, &matrix);
    Model *model = self->model;
    Vec v = matrix.row[3];
    v = __builtin_mips5900_vsub(15, v, model->origin, v);
    self->m454 = model;
    self->m4E4 = model;
    self->m524 = model;
    self->offset = (OT)v;
    model->flag176 = true;
    model->owner = self->data;
    self->m5CC = model;
    self->m618 = model;
    self->m654 = model;
    self->m6A4 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D0CF0, false, true);
    u8 *entry = self->palettes->get(2);
    ClutAnimation_setClip(&self->primary, (void *)((u32)entry + 16));
    self->secondary.initialize(D_006D0D00, false, false);
    ClutAnimation_setClip(&self->secondary, D_006D1538);
    self->duration = self->params->duration;
    self->timer = 0.0f;
    self->phase = 0.0f;
    self->active = false;
    if (self->type == 1) {
        Link *link = &self->link;
        name = D_006D0CD0;
        s32 value = Puppet_getShapeCount(self->model);
        enemy_Shield_initialize(&self->child, parent, &name, D_00732AB0, a, b, pos, value, self->params->length);
        link->child = &self->child;
        self->child.ops->bind(&self->child, link);
        self->length = self->params->length;
    }
}

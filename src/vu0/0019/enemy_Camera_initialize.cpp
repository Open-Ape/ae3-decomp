#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };
union NameBuffer {
    Name name;
    s128 half[2];
};

/* All ones in each of the low four halfwords whose word lane is equal. */
static inline s128 packedEquality(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)__builtin_mips5900_pceqw((Words)a, (Words)b));
}

static inline bool sameLow(s128 a, s128 b)
{
    s128 full = packedEquality(a, b);
    /* matching device: keep the first half's result in one register. */
    register u64 difference asm("t6");
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(full));
    register u64 wide asm("t6") = difference == 0;
    register s32 flag asm("t6");
    return flag;
}

static inline bool sameHigh(s128 a, s128 b)
{
    u64 bits = ~(u64)packedEquality(a, b);
    s32 result;
    /* matching device: keep the zero test separate from the bool conversion. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(bits));
    return result;
}

/* matching device: reading the key through the union orders the first store of the actor before the compare. */
static inline bool operator==(const NameBuffer &x, const NameBuffer &y)
{
    return sameLow(x.half[0], y.half[0]) && sameHigh(x.half[1], y.half[1]);
}

/* matching device: writing through the union keeps the name stores in order with the compare. */
static inline void setName(NameBuffer &out, const Name &in)
{
    out.half[0] = in.lo;
    out.half[1] = in.hi;
}

/* matching device: -mvu0-use-vf1-vf31 allows subtraction of the model translation. */
typedef float Vec __attribute__((vector_size(16)));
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
/* matching device: the last two arguments are pointers; the matched definition declares words. */
void Puppet_construct(Model *, void *, s128, s128, void *, const Name *);
/* matching device: the second argument is a pointer; the matched definition takes a word. */
void Puppet_addShapes(Model *, void *);
/* matching device: the second argument is a pointer; the matched definition takes a word. */
void Puppet_addCollision(Model *, void *);
void Puppet_setCulling(Model *, s32);
/* matching device: this call passes three values; the matched definition declares only the model. */
void Puppet_setDetailRange(Model *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
const void *enemy_getCenterMarkName();
s32 Puppet_findMark(Model *, const void *);
/* matching device: the second argument is a pointer; the matched definition takes a word. */
void Puppet_play(Model *, u8 *, s32, s32);
void ClutAnimation_setClip(ClutAnimation *, void *);
/* matching device: this call passes a second value; the matched definition declares only the model. */
void Puppet_reserveSounds(Model *, s32);
/* matching device: this call passes a second value; the matched definition declares only the model. */
void Puppet_reserveEffects(Model *, s32);
void Puppet_getMarkMatrix(Model *, s32, Matrix *);
void *NavGraph_findTriangle(void *, s128);
/* matching device: the second argument is a pointer; the matched definition takes a word. */
void NavMover_start(void *, void *, const s128 *);
extern void *navGraph_enemies;
extern const Name D_006D2570, D_006D2590;
extern const char D_006D25B0[];
const char *NavTriangle_getAreaName(void *);
struct Handler { const void *vt; };
extern const void *enemy_Camera_LookTarget_vtable;
extern Handler D_0072CD20;
extern s8 D_0072CB00;
}

struct Actor {
    u8 pad0[0x4];
    void *parent;
    u8 pad8[0x10];
    Params *params;
    Model *model;
    s32 index;
    u8 pad24[0x4C];
    s128 offset;
    s128 position;
    Table *clips, *palettes;
    u8 pad98[0x2E8];
    u8 attachment[0x60];
    void *base;
    u8 pad3E4[0xC];
    u8 origin[0x14];
    Model *m404;
    u8 pad408[0x8C];
    Model *m494;
    u8 pad498[0x3C];
    Model *m4D4;
    u8 pad4D8[0xA4];
    Model *m57C;
    u8 data[0x48];
    Model *m5C8;
    u8 pad5CC[0x98];
    Handler *handler;
    u8 pad668[0xE8];
    Handler local;
    u8 pad754[0x5C];
    Name name;
    u8 pad7D0[0x4];
    s32 type;
    u8 pad7D8[0x8];
    f32 duration;
    u8 pad7E4[0xDC];
    ClutAnimation primary;
};

/* Builds the actor: picks its type by name, creates and places the model, attaches clips and palettes. */
extern "C" void enemy_Camera_initialize(Actor *self, void *parent, s32, const Name *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    NameBuffer name;
    setName(name, D_006D2570);
    if (*(const NameBuffer *)key == name)
        self->type = 0;
    else
        self->type = 1;
    self->params = enemy_System_findProfileOrDefault(key);
    self->position = *pos;
    self->clips = enemy_System_acquireAnimSequences(&self->params->key, 1);
    name.name = D_006D2590;
    self->palettes = enemy_System_acquireClutSequences(&name.name);
    Model *m = _Znwj(0x180);
    Octaword_fromText(&name.name, 0);
    Puppet_construct(m, parent, *a, *b, self->params->second, &name.name);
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
    index = index < 0 ? 0 : index;
    self->model->flag176 = false;
    self->index = index;
    Matrix matrix;
    Puppet_getMarkMatrix(self->model, self->index, &matrix);
    Model *body = self->model;
    /* matching device: read the world pointer before the vector subtraction. */
    void *world = navGraph_enemies;
    Vec v = __builtin_mips5900_vsub(15, matrix.row[3], body->origin, matrix.row[3]);
    /* matching device: convert to a packed quadword first, so that the flag is stored before the offset. */
    s128 offset = (s128)v;
    body->flag176 = true;
    self->offset = offset;
    void *target = NavGraph_findTriangle(world, *a);
    if (target) {
        Octaword_fromText(&name.name, NavTriangle_getAreaName(target));
        self->name = name.name;
        self->base = self->origin;
        NavMover_start(self->attachment, target, a);
    }
    Model *model = self->model;
    model->owner = self->data;
    self->m404 = model;
    self->m494 = model;
    self->m4D4 = model;
    self->m57C = model;
    self->m5C8 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D25B0, false, true);
    u8 *entry = self->palettes->get(2);
    ClutAnimation_setClip(&self->primary, (void *)((u32)entry + 16));
    Handler *handler = &self->local;
    if (!D_0072CB00) {
        D_0072CD20.vt = &enemy_Camera_LookTarget_vtable;
        D_0072CB00 = 1;
    }
    self->handler = handler ? handler : &D_0072CD20;
    self->duration = self->params->duration;
}

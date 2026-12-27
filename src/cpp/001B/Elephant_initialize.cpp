#include "common.h"

/* Layouts are inferred from the setup calls; they agree with the turret and model setup code nearby. */
struct Name { s128 a, b; };
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s128 packedEquality(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)__builtin_mips5900_pceqw((v4si)a, (v4si)b));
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
union NameBuffer {
    Name name;
    char text[32];
    s128 half[2];
};

/* matching device: writing through the union keeps the name stores in order with the model accesses. */
static inline void setName(NameBuffer &out, const Name &in)
{
    out.half[0] = in.a;
    out.half[1] = in.b;
}
/* matching device: reading the key through the union orders the first store of the actor before the compare. */
static inline bool operator==(const NameBuffer &x, const NameBuffer &y)
{
    bool result = false;
    if (sameLow(x.half[0], y.half[0]))
        result = sameHigh(x.half[1], y.half[1]);
    return result;
}

/* matching device: pack both pairs of float lanes, x and y first. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    s128 q;
    Vec4(f32 x, f32 y, f32 z, f32 w) { q = pack(x, y, z, w); }
};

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
    u8 pad11E[0x4B];
    bool flag169;
    u8 pad16A[12];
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
/* matching device: passes a pointer where the matched definition takes a word. */
void Puppet_addShapes(Model *, void *);
/* matching device: passes a pointer where the matched definition takes a word. */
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
void *NavGraph_findTriangle(void *, s128);
/* matching device: the second argument is a pointer; the matched definition takes a word. */
void NavMover_start(void *, void *, const s128 *);
extern void *navGraph_enemies;
/* matching device: the result is tested as a word; the matched definition returns a byte. */
s32 stage_isSnakeGame();
/* matching device: this call passes two names; the matched definition declares only the first argument. */
s32 Puppet_replaceTexture(Model *, const Name *, const Name *);
s32 Puppet_findNode(Model *, const Name *, s32);
const char *stage_getAreaName();
s32 snprintf(char *, u32, const char *, ...);
void *getGameValues();
s32 Variables_getNumber(void *, const Name *);
void Puppet_show(Model *, s32);
extern const Name D_006D5440, D_006D5460, D_006D5480, D_006D54A0, D_006D54C0, D_006D54E0;
extern const Name D_006D5500, D_006D5520, D_006D5540;
extern const char D_006D5560[], D_006D5578[], D_006D5588[], D_006D55A0[];
struct Matrix { s128 rows[4]; };
Matrix *Puppet_getLocalMatrices(Model *);
struct Settings { u8 pad[0x60]; f32 value; };

/* matching device: the name is passed by address, as the matched by-value definition receives it. */
Settings *ExdbElephantProfile_findRow(void *, const Name *);
void *ExdbElephantProfile_getTypeName();
/* matching device: the table is a pointer here; the matched definition uses words. */
void *configPool_findTable(const char *, void *);
void Elephant_bindLooseParts(void *);
s32 Puppet_getShapeCount(Model *);
void Gunpod_initialize(void *, void *, const Name *, const s128 *, const s128 *, const s128 *, s32);
void ElephantIce_initialize(void *, const Vec4 &, const s128 *);
}

struct Actor {
    u8 pad[4];
    void *parent;
    u8 pad8[0x14];
    Settings *settings;
    Params *params;
    u8 pad24[4];
    Model *model;
    s32 index;
    u8 pad30[0x40];
    Table *clips, *palettes;
    u8 pad78[0x2E8];
    u8 attachment[0x74];
    Model *m3D4;
    u8 pad3D8[0x8C];
    Model *m464;
    u8 pad468[0x8C];
    Model *m4F4;
    u8 data[0x48];
    Model *m540;
    u8 pad544[0x10C];
    void *cursor;
    u8 pad654[8];
    u8 buffer[0x70];
    s32 type;
    u8 pad6D0[4];
    f32 value;
    s32 tick;
    bool enabled, running, ready;
    u8 pad6DF[5];
    s32 frame, bone, state;
    Matrix transform;
    u8 pad730[0x1E0];
    ClutAnimation primary, secondary;
    u8 child[0x10];
    Model *childModel;
    u8 pad9D4[0x604];
    u8 effect[0x10];
};

/* Builds the actor: picks its type by name, creates and places the model, attaches clips and palettes. */
extern "C" void Elephant_initialize(Actor *self, void *parent, s32, const Name *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    NameBuffer name;
    setName(name, D_006D5440);
    if (*(const NameBuffer *)key == name)
        self->type = 1;
    void *table = configPool_findTable(D_006D5560, ExdbElephantProfile_getTypeName());
    name.name = D_006D5460;
    self->settings = ExdbElephantProfile_findRow(table, &name.name);
    self->params = enemy_System_findProfileOrDefault(key);
    self->clips = enemy_System_acquireAnimSequences(&self->params->key, 1);
    self->palettes = enemy_System_acquireClutSequences(&self->params->key4);
    Model *m = _Znwj(0x180);
    Octaword_fromText(&name.name, 0);
    Puppet_construct(m, parent, *a, *b, self->params->second, &name.name);
    m->position = *pos;
    self->model = m;
    m->flag11D = false;
    m->flagBC = true;
    m->flag169 = false;
    Puppet_addShapes(m, self->params->first);
    if (self->params->extra)
        Puppet_addCollision(self->model, self->params->second);
    NameBuffer temp;
    if (stage_isSnakeGame()) {
        setName(name, D_006D5480);
        setName(temp, D_006D54A0);
        Puppet_replaceTexture(self->model, &temp.name, &name.name);
        setName(temp, D_006D54C0);
        setName(name, D_006D54E0);
        Puppet_replaceTexture(self->model, &name.name, &temp.name);
    }
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = enemy_System_getAnimAttributeTable();
    self->model->flagAC = false;
    Puppet_reserveSounds(self->model, 2);
    Puppet_reserveEffects(self->model, 2);
    self->model->flag176 = false;
    Elephant_bindLooseParts(self);
    s32 index = Puppet_findMark(self->model, enemy_getCenterMarkName());
    self->index = index < 0 ? 0 : index;
    setName(temp, D_006D5500);
    s32 bone = Puppet_findNode(self->model, &temp.name, 0);
    self->bone = bone < 0 ? 0 : bone;
    Matrix *matrices = Puppet_getLocalMatrices(self->model);
    self->transform = matrices[self->bone];
    void *target = NavGraph_findTriangle(navGraph_enemies, *a);
    if (target)
        NavMover_start(self->attachment, target, a);
    Model *model = self->model;
    model->owner = self->data;
    self->m3D4 = model;
    self->m464 = model;
    self->m4F4 = model;
    self->m540 = model;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D5578, false, true);
    u8 *entry = self->palettes->get(2);
    ClutAnimation_setClip(&self->primary, (void *)((u32)entry + 16));
    if (self->type == 1) {
        self->secondary.initialize(D_006D5588, false, false);
        ClutAnimation_setClip(&self->secondary, self->palettes->get(0));
    }
    if (self->type == 1)
        setName(temp, D_006D5520);
    else
        setName(temp, D_006D5540);
    Gunpod_initialize(self->child, parent, &temp.name, a, b, pos, Puppet_getShapeCount(self->model));
    self->cursor = self->buffer;
    self->value = self->settings->value;
    self->running = false;
    self->tick = 0;
    self->frame = 0;
    self->state = 0;
    snprintf(temp.text, sizeof(temp.text), D_006D55A0, stage_getAreaName());
    void *context = getGameValues();
    Octaword_fromText(&name.name, temp.text);
    if ((u8)Variables_getNumber(context, &name.name)) {
        Puppet_show(self->model, 0);
        self->model->state = 0;
        self->model->flagA2 = false;
        Model *child = self->childModel;
        Puppet_show(child, 0);
        child->flagA2 = false;
        child->state = 0;
        self->ready = true;
        self->enabled = false;
    } else if (self->type == 1 && !stage_isSnakeGame()) {
        ElephantIce_initialize(self->effect, Vec4(0, 0, -285.0f, 0), b);
    }
}

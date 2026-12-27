#include "common.h"
#include "name_compare.h"

typedef int Words __attribute__((vector_size(16)));

struct Name {
    Words lo, hi;
    /* matching device: keep the two halves as separate quadword transfers. */
    void copy(const Name &n) {
        *(s128 *)&lo = *(const s128 *)&n.lo;
        *(s128 *)&hi = *(const s128 *)&n.hi;
    }
};
struct Matrix { s128 row[4]; };
struct Record { u8 pad[0x3B8]; s32 index; };
struct Profile { u8 pad[0x200]; Name body, part[8]; };
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 count;
    void *get(s32 index) const { return index < count ? entries[index] : 0; }
};
struct Model {
    u8 pad[0x20];
    void *resource;
    u8 pad24[0x5C];
    s128 position;
    u8 pad90[0x11];
    bool flagA1;
    u8 padA2[6];
    s32 context;
    bool flagAC;
    u8 padAD[0xF];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
};
struct Actor {
    u8 pad[4];
    void *parent;
    Model *model;
    Table *clips;
    u8 pad10[0x2A0];
    Name key, extra;
    u8 effect[4];
};

extern "C" {
extern u8 playerStatus[];
extern const char D_006D0240[], D_006D0258[];
extern const Name D_006D01A0, D_006D01C0, D_006D01E0, D_006D0200, D_006D0220;
Record *monkeyProfile_find(const Name *);
s32 snprintf(char *, u32, const char *, ...);
void Octaword_fromText(Name *, const char *);
Table *enemy_System_acquireAnimSequences(const Name *, u8);
s32 ExdbMonkeyProfile_getTypeName();
void *configPool_findTable(const char *, s32);
Profile *ExdbMonkeyProfile_findRow(void *, const Name *);
Model *_Znwj(u32);
void Puppet_construct(Model *, void *, s128, s128, const Name *, const Name *);
void Puppet_play(Model *, void *, s32, s32);
void Puppet_addShapes(Model *, const Name *);
void Puppet_setCulling(Model *, s32);
void Puppet_setDetailRange(Model *, s32, f32, f32);
void *enemy_System_getAnimAttributeTable();
void Puppet_replay(Model *, void *, s32, s32);
void rider_attachModel(Model *, const Name *);
void Puppet_replaceTexture(Model *, const Name *, const Name *);
Matrix Puppet_markMatrixByName(Model *, const Name *);
void enemyEffect_playWithMatrix(void *, const Name *, Matrix *, s32);
}

static inline bool empty(const Words *lo, const Words *hi)
{
    return emptyName((u128)*lo) && emptyName((u128)*hi);
}

static inline void addPart(Actor *self, const Name &key)
{
    if (!empty(&key.lo, &key.hi))
        rider_attachModel(self->model, &key);
}

/* Records the rider's names and parent, returning zero for a captured monkey or building the mounted puppet and lamp
 * effect and returning one. */
extern "C" s32 enemy_MonkeyRider_initialize(Actor *self, void *parent, const Name *key, const Name *extra,
                             const s128 *a, const s128 *b, const s128 *pos, s32 context)
{
    char path[32];
    Name name, other;
    self->parent = parent;
    /* matching device: keep the parent store ahead of the two name copies. */
    asm("" : "+m"(self->parent));
    self->key.copy(*key);
    self->extra.copy(*extra);
    u8 skip = playerStatus[0xCC + monkeyProfile_find(key)->index];
    /* matching device: keep the skip byte and parent in s3 and s4 during setup. */
    asm("" : : "r"(skip), "r"(parent));
    if (skip)
        return 0;
    snprintf(path, sizeof(path), D_006D0240);
    Octaword_fromText(&name, path);
    self->clips = enemy_System_acquireAnimSequences(&name, 1);
    void *db = configPool_findTable(D_006D0258, ExdbMonkeyProfile_getTypeName());
    name = *key;
    Profile *profile = ExdbMonkeyProfile_findRow(db, &name);
    Model *model = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(model, parent, *a, *b, &profile->body, &name);
    model->position = *pos;
    self->model = model;
    model->flag11D = false;
    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->model->flagBC = true;
    name.lo = D_006D01A0.lo;
    name.hi = D_006D01A0.hi;
    Puppet_addShapes(self->model, &name);
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = enemy_System_getAnimAttributeTable();
    self->model->context = context;
    self->model->flagA1 = false;
    self->model->flagAC = false;
    Puppet_replay(self->model, self->clips->get(2), 0, 1);

    addPart(self, profile->part[0]);
    addPart(self, profile->part[1]);
    addPart(self, profile->part[2]);
    addPart(self, profile->part[3]);
    addPart(self, profile->part[4]);
    addPart(self, profile->part[5]);
    addPart(self, profile->part[7]);
    addPart(self, profile->part[6]);

    name = D_006D01C0;
    other = D_006D01E0;
    Puppet_replaceTexture(self->model, &other, &name);
    other = D_006D0200;
    Matrix matrix = Puppet_markMatrixByName(self->model, &other);
    name = D_006D0220;
    enemyEffect_playWithMatrix(self->effect, &name, &matrix, 1);
    return 1;
}

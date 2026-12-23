/* matching device: -mvu0-use-vf1-vf31 enables the vector difference. */
#include "common.h"
#include "mmi.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

struct Name { s128 lo, hi; };
struct Matrix { s128 row[4]; };

struct Model {
    u8 pad00[0x20];
    s32 layer;
    u8 pad24[0x40 - 0x24];
    s128 position;
    u8 pad50[0x90 - 0x50];
    bool flag90;
    u8 pad91[0xAC - 0x91];
    bool flagAC;
    u8 padAD[0xBC - 0xAD];
    bool flagBC;
    u8 padBD[0x11D - 0xBD];
    bool flag11D;
    u8 pad11E[0x176 - 0x11E];
    bool flag176;
    u8 pad177[0x180 - 0x177];
};
struct Entry;
struct Walls;
struct List { u8 pad00[0x38]; s32 *items; s32 count; };
struct Header {
    u8 pad00[0x20];
    Name name;
    bool same(const Name &n) const { return equalHalf(name.lo, n.lo) && equalHalf(name.hi, n.hi); }
    bool different(const Name &n) const { return !same(n); }
    u8 pad40[0x120 - 0x40];
    u8 look[0x258 - 0x120];
    s32 shadow;
};
struct Null { void *vt; };
struct Actor {
    u8 pad00[0x30];
    s128 position;
    u8 pad40[0xA0 - 0x40];
    u8 scale[0x20];
    s128 direction;
    u8 machine[0x10];
    Header *header;
    Model *model;
    List *list;
    u8 padEC[4];
    Name place;
    u8 pad110[8];
    /* matching device: the union access orders this store after the preceding quadword store. */
    union { Entry *entry; };
    Walls *walls;
    s128 record;
    u8 pad130[4];
    s32 kind;
    u8 pad138[0x144 - 0x138];
    u8 states[8];
    Null *link;
    u8 pad150[0x158 - 0x150];
    f32 height;
    u8 pad15C[0x186 - 0x15C];
    bool fixed;
    u8 pad187[0x1C0 - 0x187];
    Name group;
    u8 pad1E0[0x224 - 0x1E0];
    s32 *members;
    s32 memberCount;
    u8 pad22C[0x2C0 - 0x22C];
    s32 bone;
    u8 pad2C4[0x310 - 0x2C4];
    Vec offset;
    u8 pad320[0x9B0 - 0x320];
    u8 wallData[0xB04 - 0x9B0];
    Null null;
};
/* A name is empty when both halves are zero. */
static inline bool isEmpty(s128 lo, const s128 &hi)
{
    bool empty = false;
    if (EQ128_ZERO(lo))
        empty = EQ128_ZERO(hi);
    return empty;
}
struct Self { void *vt; Actor *actor; };

extern "C" {
void *_Znwj(u32);
void *_Znaj(u32);
void Octaword_fromText(Name *, const char *);
void func_00275460(Model *, Actor *, s128, s128, void *, Name *);
void func_00276DF4(Model *, s32, u32, s32);
void func_00275DD8(Model *, void *);
/* matching device: the definition types the second argument as a word. */
void func_00275E64(Model *, Header *);
void func_00275EB8(Model *, s32);
/* matching device: the definition declares only the model; the call also sets a flag and two floats. */
void func_00275EA0(Model *, s32, f32, f32);
s32 func_0018A818();
/* matching device: the definitions declare only the model; the calls also set a mode. */
void func_0027738C(Model *, s32);
void func_0027735C(Model *, s32);
const char *func_004A06CC();
s32 func_00277C40(Model *, const char *);
void func_00441F40(Matrix *);
void func_00277C70(Model *, s32, Matrix *);
Entry *func_0021D898(void *, s128);
void func_001863A0(void *, Entry *, s128 *, f32);
const char *func_0021B500(Entry *);
void *func_00271710();
void func_003714A0(Name *, void *, Name *);
void func_00179358(void *);
int func_0017C39C(void *, int);
s32 func_0018A69C(const s128 *);
void func_0018A6FC(s128 *, s32 *, s32);
void func_001794EC(void *);
extern void *D_00647B84;
extern u8 D_006A6AF0[];
extern const Name D_006CF930, D_006CF950;
extern Null D_0072CA00;
extern s64 D_0072CA80;
}

/* Build the actor's model, find the area entry it stands in, set up its states and collect its group. */
extern "C" void func_004B1AFC(Self *self)
{
    Name name;
    Matrix matrix;
    Name key;
    s128 point, group, group2;

    Model *model = (Model *)_Znwj(sizeof(Model));
    s128 position = self->actor->position;
    Octaword_fromText(&name, 0);
    Actor *a = self->actor;
    func_00275460(model, a, position, a->direction, a->scale, &name);
    List *list = self->actor->list;
    func_00276DF4(model, list->count > 0 ? list->items[0] : 0, 0, 1);
    model->flag11D = false;
    model->flagBC = true;
    func_00275DD8(model, self->actor->header->look);
    Header *header = self->actor->header;
    if (header->shadow)
        func_00275E64(model, header);
    func_00275EB8(model, 1);
    func_00275EA0(model, 0, 0.0f, 1000.0f);
    model->layer = func_0018A818();
    func_0027738C(model, 2);
    func_0027735C(model, 2);
    model->flag90 = true;
    model->flagAC = false;
    model->flag176 = false;
    self->actor->bone = func_00277C40(model, func_004A06CC());
    if (self->actor->bone < 0)
        self->actor->bone = 0;

    Entry *entry = 0;
    func_00441F40(&matrix);
    func_00277C70(model, self->actor->bone, &matrix);
    Vec base = (Vec)model->position;
    Vec offset = __builtin_mips5900_vsub(15, (Vec)matrix.row[3], base, (Vec)matrix.row[3]);
    Actor *b = self->actor;
    model->flag176 = true;
    b->model = model;
    b->offset = offset;
    if (!b->fixed)
        b->height = 0.0f;
    name = D_006CF930;
    /* matching device: a one-byte struct keeps the flag in byte mode. */
    struct { bool v; } lookup = { b->header->different(name) && b->kind != 2 };
    if (lookup.v) {
        entry = func_0021D898(D_00647B84, b->position);
        if (entry) {
            /* matching device: take the address before the copy. */
            s128 *target = &point;
            *target = self->actor->position;
            func_001863A0(self->actor->wallData, entry, target, 5.0f);
            Actor *c = self->actor;
            Octaword_fromText(&key, func_0021B500(entry));
            c->place = key;
        }
    }
    Actor *d = self->actor;
    void *table = func_00271710();
    key = D_006CF950;
    func_003714A0(&name, table, &key);
    d->record = name.lo;
    Actor *e = self->actor;
    e->walls = (Walls *)e->wallData;
    e->entry = entry;
    func_00179358(e->machine);
    Actor *f = self->actor;
    Null *link = &f->null;
    /* The guard of the shared null object is tested through its first byte. */
    if (!*(char *)&D_0072CA80) {
        D_0072CA00.vt = D_006A6AF0;
        *(char *)&D_0072CA80 = 1;
    }
    Null *target = link;
    if (!link)
        target = &D_0072CA00;
    f->link = target;
    func_0017C39C(self->actor->states, 16);
    Actor *g = self->actor;
    s128 lo = g->group.lo;
    if (!isEmpty(lo, g->group.hi)) {
        group = lo;
        g->memberCount = func_0018A69C(&group);
        Actor *h = self->actor;
        h->members = (s32 *)_Znaj(h->memberCount * 4);
        /* matching device: the vector read orders the member list store before it. */
        group2 = (s128)*(Words *)&self->actor->group.lo;
        func_0018A6FC(&group2, self->actor->members, 1);
    }
    func_001794EC(self->actor->machine);
}

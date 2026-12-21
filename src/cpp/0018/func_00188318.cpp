#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline bool emptyHalf(Words value)
{
    Words mask = __builtin_mips5900_pceqw(value, (Words)(s128)0);
    s32 result;
    /* matching device: reduce the packed masks and keep the final comparison out of v0 and t0. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask) : "v0", "t0");
    return result;
}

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
extern u8 D_00649910[];
extern const char D_006D0240[], D_006D0258[];
extern const Name D_006D01A0, D_006D01C0, D_006D01E0, D_006D0200, D_006D0220;
Record *func_003177D0(const Name *);
s32 snprintf(char *, u32, const char *, ...);
void func_0035AB88(Name *, const char *);
Table *func_0018A844(const Name *, u8);
s32 func_001CEC08();
void *func_00246F88(const char *, s32);
Profile *func_001CEBC4(void *, const Name *);
Model *_Znwj(u32);
void func_00275460(Model *, void *, s128, s128, const Name *, const Name *);
void func_00276DF4(Model *, void *, s32, s32);
void func_00275DD8(Model *, const Name *);
void func_00275EB8(Model *, s32);
void func_00275EA0(Model *, s32, f32, f32);
void *func_0018A818();
void func_00276EEC(Model *, void *, s32, s32);
void func_001881B0(Model *, const Name *);
void func_00277138(Model *, const Name *, const Name *);
void func_00277E6C(Matrix *, Model *, const Name *);
void func_0018BEDC(void *, const Name *, Matrix *, s32);
}

static inline bool empty(const Words *lo, const Words *hi)
{
    return emptyHalf(*lo) && emptyHalf(*hi);
}

static inline void addPart(Actor *self, const Name &key)
{
    if (!empty(&key.lo, &key.hi))
        func_001881B0(self->model, &key);
}

extern "C" s32 func_00188318(Actor *self, void *parent, const Name *key, const Name *extra,
                             const s128 *a, const s128 *b, const s128 *pos, s32 context)
{
    char path[32];
    Name name, other;
    Matrix matrix;
    self->parent = parent;
    /* matching device: keep the parent store ahead of the two name copies. */
    asm("" : "+m"(self->parent));
    self->key.copy(*key);
    self->extra.copy(*extra);
    u8 skip = D_00649910[0xCC + func_003177D0(key)->index];
    /* matching device: keep the skip byte and parent in s3 and s4 during setup. */
    asm("" : : "r"(skip), "r"(parent));
    if (skip)
        return 0;
    snprintf(path, sizeof(path), D_006D0240);
    func_0035AB88(&name, path);
    self->clips = func_0018A844(&name, 1);
    void *db = func_00246F88(D_006D0258, func_001CEC08());
    name = *key;
    Profile *profile = func_001CEBC4(db, &name);
    Model *model = _Znwj(0x180);
    func_0035AB88(&name, 0);
    func_00275460(model, parent, *a, *b, &profile->body, &name);
    model->position = *pos;
    self->model = model;
    model->flag11D = false;
    func_00276DF4(self->model, self->clips->get(0), 0, 1);
    self->model->flagBC = true;
    name.lo = D_006D01A0.lo;
    name.hi = D_006D01A0.hi;
    func_00275DD8(self->model, &name);
    func_00275EB8(self->model, 1);
    func_00275EA0(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = func_0018A818();
    self->model->context = context;
    self->model->flagA1 = false;
    self->model->flagAC = false;
    func_00276EEC(self->model, self->clips->get(2), 0, 1);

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
    func_00277138(self->model, &other, &name);
    other = D_006D0200;
    func_00277E6C(&matrix, self->model, &other);
    name = D_006D0220;
    func_0018BEDC(self->effect, &name, &matrix, 1);
    return 1;
}

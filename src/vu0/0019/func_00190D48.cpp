/* func_00190D48: sets up an actor's model, motion and two texture palettes for one of three kinds, chosen by the
   actor's name. Field names are guesses. */
/* matching device: -mvu0-use-vf1-vf31 for the subtraction of the model's position. */
#include "common.h"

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

/* matching device: the two halves are members of a union, so reading one keeps its order against the field stores
   around it. */
struct Name {
    union {
        struct { s128 lo, hi; };
        char text[32];
    };
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

struct Matrix {
    Vec row[4];
    Matrix();
};

struct Params {
    u8 pad[0x40];
    Name motionName;
    u8 pad60[0xC0];
    u8 bounds[0x20];
    Name attachment;
    u8 pad160[0xF8];
    s32 hasAttachment;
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
    u8 pad14[0xC];
    s32 resource;
    u8 pad24[0x1C];
    Vec origin;
    u8 pad50[0x30];
    s128 position;
    bool flag90;
    u8 pad91[0x1B];
    bool flagAC;
    u8 padAD[0xF];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
    u8 pad11E[0x58];
    bool flag176;
};

struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *name, bool loop, bool start);
};

struct Actor {
    u8 pad[4];
    void *parent;
    u8 pad8[0x20];
    Params *params;
    Model *model;
    s32 joint;
    u8 pad34[0x4C];
    s128 offset;
    s128 position;
    Table *motions, *palettes;
    u8 padA8[0x37C];
    Model *model424;
    u8 pad428[0x8C];
    Model *model4B4;
    u8 pad4B8[0x3C];
    Model *model4F4;
    u8 pad4F8[0xA4];
    Model *model59C;
    u8 modelOwner[0x48];
    Model *model5E8;
    u8 pad5EC[0x38];
    Model *model624;
    u8 pad628[0x110];
    s32 kind;
    u8 pad73C[8];
    f32 value;
    s32 timer;
    f32 limit;
    u8 pad750;
    bool active;
    u8 pad752[2];
    s32 count, length;
    u8 pad75C[0xD4];
    ClutAnimation primary, secondary;
};

extern "C" {
Params *func_0018A028(const void *);
Table *func_0018A844(const Name *, u8);
Table *func_0018AADC(const Name *);
Model *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void func_00275460(Model *, void *, s128, s128, const Name *, const Name *);
/* matching device: the definitions of the next two functions declare the pointer as s32. */
void func_00275DD8(Model *, void *);
void func_00275E64(Model *, void *);
void func_00275EB8(Model *, s32);
/* matching device: the definitions of the next three functions take only the model; this caller also passes the
   values that the retail code loads. */
void func_00275EA0(Model *, s32, f32, f32);
void func_0027735C(Model *, s32);
void func_0027738C(Model *, s32);
s32 func_0018A818();
const void *func_004A06CC();
s32 func_00277C40(Model *, const void *);
/* matching device: the definition declares the pointer as s32. */
void func_00276DF4(Model *, u8 *, s32, s32);
void func_0017CFE8(ClutAnimation *, void *);
s32 func_00277C70(Model *, s32, Matrix *);
extern const Name D_006D15B0, D_006D15D0, D_006D15F0, D_006D1610;
extern const Name D_006D1630, D_006D1650, D_006D1670, D_006D1690;
extern const char D_006D16B0[];
}

extern "C" void func_00190D48(Actor *self, void *parent, s32, const Name *key,
                              const s128 *a, const s128 *b, const s128 *position)
{
    Name motions, palette, first, second, name;
    self->parent = parent;
    self->params = func_0018A028(key);
    first = D_006D15B0;
    if (*key == first) {
        self->kind = 0;
        motions = D_006D15D0;
        self->length = 10;
        second = D_006D15F0;
        palette = second;
    } else {
        second = D_006D1610;
        if (*key == second) {
            self->kind = 1;
            motions = D_006D1630;
            /* matching device: copied half by half; a whole-struct copy moves past the store of length. */
            name.lo = D_006D1650.lo;
            name.hi = D_006D1650.hi;
            self->length = 10;
            palette = name;
        } else {
            /* matching device: as above. */
            name.lo = D_006D1690.lo;
            name.hi = D_006D1690.hi;
            self->kind = 2;
            motions = D_006D1670;
            palette = name;
            self->length = 0;
        }
    }

    self->position = *position;
    self->motions = func_0018A844(&self->params->motionName, 1);
    self->palettes = func_0018AADC(&motions);
    Model *created = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    func_00275460(created, parent, *a, *b, &self->params->attachment, &name);
    created->position = *position;
    self->model = created;
    created->flag11D = false;
    created->flagBC = true;
    func_00275DD8(created, self->params->bounds);
    if (self->params->hasAttachment)
        func_00275E64(self->model, &self->params->attachment);
    func_00275EB8(self->model, 1);
    func_00275EA0(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = func_0018A818();
    self->model->flagAC = true;
    func_0027735C(self->model, 2);
    func_0027738C(self->model, 2);
    self->model->flag90 = true;

    s32 joint = func_00277C40(self->model, func_004A06CC());
    self->joint = joint < 0 ? 0 : joint;
    self->model->flag176 = false;
    Matrix matrix;
    func_00277C70(self->model, self->joint, &matrix);
    Model *model = self->model;
    Vec offset = matrix.row[3];
    offset = __builtin_mips5900_vsub(15, offset, model->origin, offset);
    model->flag176 = true;
    model->owner = self->modelOwner;
    self->model424 = model;
    self->model4B4 = model;
    self->model4F4 = model;
    self->model624 = model;
    self->model59C = model;
    self->model5E8 = model;
    self->offset = (s128)offset;

    func_00276DF4(self->model, self->motions->get(0), 0, 1);
    self->primary.initialize(D_006D16B0, false, true);
    func_0017CFE8(&self->primary, self->palettes->get(2) + 16);
    self->secondary.initialize(palette.text, false, false);
    func_0017CFE8(&self->secondary, self->palettes->get(0));
    self->value = 1.0f;
    self->timer = 0;
    self->active = false;
    self->count = 0;
    self->limit = 100.0f;
}

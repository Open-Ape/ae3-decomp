#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
struct Name { s128 a, b; };
union NameBuffer {
    Name name;
    char text[32];
    s128 half[2];
};
struct Table {
    u8 pad[0x38];
    u8 **entries;
    s32 count;
    u8 *get(s32 index) const { return index < count ? entries[index] : 0; }
};
struct Model {
    u8 pad00[0x10];
    void *owner;
    u8 pad14[0xC];
    s32 resource;
    u8 pad24[0x5C];
    s128 position;
    u8 pad90[0x11];
    bool flagA1;
    u8 padA2[6];
    s32 valueA8;
    bool flagAC;
    u8 padAD[0xF];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
    u8 pad11E[0x58];
    bool flag176;
    u8 pad177[9];
};
struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *, bool, bool);
};
struct Turret {
    u8 pad000[4];
    void *parent;
    u8 pad008[8];
    Model *model;
    Table *clips, *palettes;
    u8 pad01C[0x298];
    Model *model2B4;
    u8 pad2B8[0x98];
    Model *model350;
    u8 pad354[0x30];
    Model *model384;
    u8 pad388[0x58];
    s32 mountBone, gunBone;
    f32 value3E8, value3EC;
    s32 variant;
    u8 pad3F4[0xDC];
    ClutAnimation palette;
    u8 owner[4];
};

extern "C" {
Table *func_0018A844(const Name *, u8);
Table *func_0018AADC(const Name *);
Model *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void func_00275460(Model *, void *, s128, s128, const Name *, const Name *);
/* matching device: the name is passed as a pointer where the matched definition takes a word. */
void func_00275DD8(Model *, const Name *);
void func_00275EB8(Model *, s32);
/* matching device: this call passes three values; the matched definition declares only the model. */
void func_00275EA0(Model *, s32, f32, f32);
s32 func_0018A818();
void func_00276DF4(Model *, u8 *, s32, s32);
void func_0017CFE8(ClutAnimation *, void *);
s32 func_00276380(Model *, const Name *, s32);
s32 snprintf(char *, u32, const char *, ...);
extern const Name D_006D5D60, D_006D5D80, D_006D5DA0, D_006D5DC0, D_006D5DE0;
extern const char D_006D5E00[], D_006D5E08[], D_006D5578[];
}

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
    register s32 flag asm("t6");
    asm("nor %0,$0,%1" : "=r"(flag) : "r"(full));
    flag = !flag;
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
static inline bool operator==(const Name &x, const Name &y)
{
    bool result = false;
    if (sameLow(x.a, y.a))
        result = sameHigh(x.b, y.b);
    return result;
}

/* matching device: writing through the union keeps earlier model stores before the name stores. */
static inline void setName(NameBuffer &out, const Name &in)
{
    out.half[0] = in.a;
    out.half[1] = in.b;
}
static inline Model *modelAfterCopy(Turret *self, const NameBuffer &name)
{
    /* matching device: finish copying the local name before reloading the model. */
    asm("" : "+m"(self->model) : "m"(name));
    return self->model;
}

/* Builds the turret model: picks the variant by name, attaches its animations and palettes and looks up two bones. */
extern "C" void func_001B8638(Turret *self, void *parent, const Name *key, const s128 *a, const s128 *b,
                              const s128 *position, s32 value)
{
    self->parent = parent;
    NameBuffer temp;
    temp.name = D_006D5D60;
    if (*key == temp.name)
        self->variant = 0;
    else
        self->variant = 1;
    snprintf(temp.text, sizeof(temp.text), D_006D5E00, D_006D5E08);
    NameBuffer name;
    Octaword_fromText(&name.name, temp.text);
    self->clips = func_0018A844(&name.name, 1);
    name.name = D_006D5D80;
    self->palettes = func_0018AADC(&name.name);
    Model *m = _Znwj(0x180);
    Octaword_fromText(&name.name, 0);
    s128 first = *a;
    /* matching device: lengthen the first vector pointer's live range by one instruction. */
    asm("" : "+r"(first));
    func_00275460(m, parent, first, *b, key, &name.name);
    m->position = *position;
    m->owner = self->owner;
    self->model = m;
    m->flag11D = false;
    func_00276DF4(self->model, self->clips->get(0), 0, 1);
    func_00276DF4(self->model, self->clips->get(2), 0, 0);
    self->model->flagBC = true;
    setName(name, D_006D5DA0);
    func_00275DD8(self->model, &name.name);
    func_00275EB8(self->model, 1);
    func_00275EA0(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = func_0018A818();
    Model *loaded = self->model;
    loaded->flagA1 = false;
    loaded->flagAC = false;
    loaded->flag176 = false;
    loaded->valueA8 = value;
    setName(name, D_006D5DC0);
    self->mountBone = func_00276380(self->model, &name.name, 0);
    name.name = D_006D5DE0;
    self->gunBone = func_00276380(modelAfterCopy(self, name), &name.name, 0);
    self->value3EC = self->value3E8 = 0.0f;
    self->palette.initialize(D_006D5578, false, true);
    func_0017CFE8(&self->palette, self->palettes->get(2) + 16);
    self->model384 = self->model350 = self->model2B4 = self->model;
}

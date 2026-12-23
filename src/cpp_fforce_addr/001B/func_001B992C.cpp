#include "common.h"
/* matching device: -fforce-addr keeps both name loads relative to the profile. */

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 zeroHalf(s128 v)
{
    Words mask = __builtin_mips5900_pceqw((Words)v, (Words)(s128)0);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = ~(u64)full;
    s32 result;
    /* matching device: reduce the low 64 bits of the packed mask to a flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(bits));
    return result;
}

struct Name {
    s128 lo, hi;
    bool empty() const { return zeroHalf(lo) && zeroHalf(hi); }
};

/* Layout and roles inferred from the profile lookup and model setup calls. */
struct Profile {
    u8 pad[0x200];
    Name model, parts[8];
};

struct ClipTable {
    u8 pad[0x38];
    void **entries;
    s32 count;

    void *get(s32 index) const { return index < count ? entries[index] : 0; }
};

struct Model_001B992C {
    u8 pad[0x20];
    void *resource;
    u8 pad24[0x5C];
    s128 position;
    u8 pad90[0x11];
    bool flagA1;
    u8 padA2[10];
    bool flagAC;
    u8 padAD[15];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
    u8 pad11E[0x62];
};

struct Actor_001B992C {
    void *vtable;
    s32 handle;
    Model_001B992C *model;
    ClipTable *clips;
    u8 pad10[0x10];
    Name key, name;
};

extern "C" {
extern const char D_006D5EE0[], D_006D5EF8[];
s32 snprintf(char *, u32, const char *, ...);
void Octaword_fromText(Name *, const char *);
ClipTable *func_0018A844(const Name *, u8);
s32 func_001CEC08();
s32 func_00246F88(const char *, s32);
Profile *func_001CEBC4(s32, const Name *);
void func_00275460(Model_001B992C *, s32, s128, s128, const Name *, const Name *);
void func_00276DF4(Model_001B992C *, void *, s32, s32);
void func_00275EB8(Model_001B992C *, s32);
void func_00275EA0(Model_001B992C *, s32, f32, f32);
s32 func_0018A818();
void func_00276EEC(Model_001B992C *, void *, s32, s32);
void func_001B97C4(Model_001B992C *, const Name *);
}

static inline void addPart(Actor_001B992C *self, const Name &part)
{
    if (!part.empty())
        func_001B97C4(self->model, &part);
}

extern "C" void func_001B992C(Actor_001B992C *self, s32 handle, const Name &key,
                              const Name &name, const s128 &a, const s128 &b, const s128 &position)
{
    char buffer[32];
    Name temp;

    self->handle = handle;
    self->key = key;
    self->name = name;
    snprintf(buffer, sizeof(buffer), D_006D5EE0);
    Octaword_fromText(&temp, buffer);
    self->clips = func_0018A844(&temp, 1);

    s32 table = func_00246F88(D_006D5EF8, func_001CEC08());
    temp = key;
    Profile *profile = func_001CEBC4(table, &temp);
    Model_001B992C *model = new Model_001B992C;
    Octaword_fromText(&temp, 0);
    func_00275460(model, handle, a, b, &profile->model, &temp);
    model->position = position;
    self->model = model;
    model->flag11D = false;

    func_00276DF4(self->model, self->clips->get(0), 0, 1);
    self->model->flagBC = true;
    func_00275EB8(self->model, 1);
    func_00275EA0(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = (void *)func_0018A818();
    self->model->flagA1 = false;
    self->model->flagAC = false;
    func_00276EEC(self->model, self->clips->get(2), 0, 1);

    addPart(self, profile->parts[0]);
    addPart(self, profile->parts[1]);
    addPart(self, profile->parts[2]);
    addPart(self, profile->parts[3]);
    addPart(self, profile->parts[4]);
    addPart(self, profile->parts[5]);
    addPart(self, profile->parts[7]);
    addPart(self, profile->parts[6]);
}

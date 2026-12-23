#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
struct Name { s128 a, b; };
struct Params_0016F97C {
    u8 pad[0x40];
    Name key;
    u8 pad60[0x60];
    char palette[0x60];
    u8 first[0x20], second[0x10C];
    s32 duration;
    u8 pad250[8];
    s32 extra;
};
struct Table {
    u8 pad[0x38];
    u8 **entries;
    s32 count;
    u8 *get(s32 index) const { return index < count ? entries[index] : 0; }
};
struct Model_0016F97C {
    u8 pad[0x10];
    void *owner;
    u8 pad14[12];
    s32 resource;
    u8 pad24[0x5C];
    s128 position;
    bool flag90;
    u8 pad91[0x1B];
    bool flagAC;
    u8 padAD[15];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
};
struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *, bool, bool);
};
extern "C" {
Params_0016F97C *func_0018A028(const void *);
Table *func_0018A844(const Name *, u8);
Table *func_0018AADC(const Name *);
Model_0016F97C *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void func_00275460(Model_0016F97C *, void *, s128, s128, void *, const Name *);
void func_00275DD8(Model_0016F97C *, void *);
void func_00275E64(Model_0016F97C *, void *);
void func_00275EB8(Model_0016F97C *, s32);
void func_00275EA0(Model_0016F97C *, s32, f32, f32);
s32 func_0018A818();
const void *func_004A06CC();
s32 func_00277C40(Model_0016F97C *, const void *);
void func_00276DF4(Model_0016F97C *, u8 *, s32, s32);
void func_0017CFE8(ClutAnimation *, void *);
void func_0027735C(Model_0016F97C *, s32);
void func_0027738C(Model_0016F97C *, s32);
extern const Name D_006CE1B0;
extern const char D_006CE1D0[];
}

struct Actor_0016F97C {
    u8 pad[4];
    void *parent;
    u8 pad8[0x28];
    Params_0016F97C *params;
    Model_0016F97C *model;
    s32 index;
    u8 pad3C[0x44];
    s128 position;
    Table *clips, *palettes;
    u8 pad98[0x42C];
    Model_0016F97C *m4C4;
    u8 pad4C8[0x8C];
    Model_0016F97C *m554;
    u8 pad558[0x3C];
    Model_0016F97C *m594;
    u8 pad598[0xA4];
    Model_0016F97C *m63C;
    u8 data[0x48];
    Model_0016F97C *m688;
    u8 pad68C[0x38];
    Model_0016F97C *m6C4;
    u8 pad6C8[0x4C];
    Model_0016F97C *m714;
    u8 pad718[0x10C];
    f32 limit;
    u8 pad828;
    bool flag;
    u8 pad82A[0xD6];
    ClutAnimation primary, secondary;
};

extern "C" void func_0016F97C(Actor_0016F97C *self, void *parent, s32, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    self->params = func_0018A028(key);
    self->position = *pos;
    self->clips = func_0018A844(&self->params->key, 1);
    Name name = D_006CE1B0;
    self->palettes = func_0018AADC(&name);
    Model_0016F97C *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    func_00275460(m, parent, *a, *b, self->params->second, &name);
    m->position = *pos;
    self->model = m;
    m->flag11D = false;
    m->flagBC = true;
    func_00275DD8(m, self->params->first);
    if (self->params->extra)
        func_00275E64(self->model, self->params->second);
    func_00275EB8(self->model, 1);
    func_00275EA0(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = func_0018A818();
    self->model->flagAC = true;
    func_0027735C(self->model, 2);
    func_0027738C(self->model, 2);
    self->model->flag90 = true;
    s32 index = func_00277C40(self->model, func_004A06CC());
    self->index = index < 0 ? 0 : index;
    Model_0016F97C *model = self->model;
    model->owner = self->data;
    self->m4C4 = model;
    self->m554 = model;
    self->m594 = model;
    self->m63C = model;
    self->m688 = model;
    self->m6C4 = model;
    self->m714 = model;
    func_00276DF4(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006CE1D0, false, true);
    u8 *entry = self->palettes->get(2);
    func_0017CFE8(&self->primary, (void *)((u32)entry + 16));
    self->secondary.initialize(self->params->palette, false, false);
    func_0017CFE8(&self->secondary, self->palettes->get(0));
    self->limit = 10000.0f;
    self->flag = false;
}

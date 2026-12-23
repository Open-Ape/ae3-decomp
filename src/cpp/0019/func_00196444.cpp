#include "common.h"

/* Layouts inferred from the model setup calls and the two animation tables. */
struct Name { s128 a, b; };
struct Params_00196444 {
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
struct Model_00196444 {
    u8 pad[0x10];
    void *owner;
    u8 pad14[12];
    s32 resource;
    u8 pad24[0x5C];
    s128 position;
    bool flag90;
    u8 pad91[0x10];
    bool flagA1;
    u8 padA2[10];
    bool flagAC;
    u8 padAD[3];
    f32 first, second;
    u8 padB8[4];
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
Params_00196444 *func_0018A028(const void *);
Table *func_0018A844(const Name *, u8);
Table *func_0018AADC(const Name *);
Model_00196444 *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void func_00275460(Model_00196444 *, void *, s128, s128, void *, const Name *);
void func_00275DD8(Model_00196444 *, void *);
void func_00275E64(Model_00196444 *, void *);
void func_00275EB8(Model_00196444 *, s32);
s32 func_0018A818();
void func_00276DF4(Model_00196444 *, u8 *, s32, s32);
void func_0017CFE8(ClutAnimation *, void *);
void func_0027738C(Model_00196444 *, s32);
extern const Name D_006D1E80, D_006D1EA0, D_006D1EC0, D_006D1EE0;
extern const char D_006D1F00[], D_006D1F10[], D_006D1F20[];
void func_00276780(Model_00196444 *, const Name *);
void func_001970F4(void *);
void *func_0018A774(const void *, void *);
void func_00187B04(void *);
void func_00196BA4(void *);
s32 func_00276380(Model_00196444 *, const Name *, s32);
struct Matrix_00196444 { s128 rows[4]; };
Matrix_00196444 *func_002764AC(Model_00196444 *);
}

struct Actor_00196444 {
    u8 pad0[0x4];
    void *parent;
    u8 pad8[0x8];
    Params_00196444 *params;
    Model_00196444 *model;
    Table *clips, *palettes;
    u8 pad20[0x354];
    Model_00196444 *m374;
    u8 pad378[0x8C];
    Model_00196444 *m404;
    u8 data[0x48];
    Model_00196444 *m450;
    u8 pad454[0x6C];
    s128 position;
    u8 pad4D0[0x4];
    f32 duration;
    u8 pad4D8[0x1A8];
    ClutAnimation primary, secondary, third;
    u8 pad788[0xA4];
    s32 slots[16];
    void *handle;
    u8 pad870[0x4];
    u8 nameBuffer[12];
    u8 state[0x70];
    u8 substate[0x40];
    s128 history[6];
    u8 pad990[0x20];
    s32 index;
    f32 x, y, z;
    u8 pad9C0[0x4];
    s32 bone;
    u8 pad9C8[0x8];
    Matrix_00196444 transform;
    f32 u, v;
    u8 padA18[0x9];
    bool active;
};

extern "C" void func_00196444(Actor_00196444 *self, void *parent, const void *resource, const void *key,
                              const s128 *a, const s128 *b, const s128 *pos)
{
    self->parent = parent;
    self->position = *pos;
    self->params = func_0018A028(key);
    self->clips = func_0018A844(&self->params->key, 1);
    Name name = D_006D1E80;
    self->palettes = func_0018AADC(&name);
    Model_00196444 *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    func_00275460(m, parent, *a, *b, self->params->second, &name);
    self->model = m;
    name = D_006D1EA0;
    func_00276780(m, &name);
    name = D_006D1EC0;
    func_00276780(self->model, &name);
    Model_00196444 *loaded = self->model;
    loaded->position = *pos;
    loaded->flag11D = false;
    loaded->flagBC = true;
    func_00275DD8(loaded, self->params->first);
    if (self->params->extra)
        func_00275E64(self->model, self->params->second);
    func_00275EB8(self->model, 1);
    self->model->resource = func_0018A818();
    self->model->flagA1 = false;
    func_0027738C(self->model, 2);
    Model_00196444 *updated = self->model;
    updated->flagAC = true;
    updated->first = 20.0f;
    updated->second = 200.0f;
    updated->flag176 = false;
    func_001970F4(self);
    Model_00196444 *model = self->model;
    model->owner = self->data;
    self->m374 = model;
    self->m404 = model;
    self->m450 = model;
    func_00276DF4(self->model, self->clips->get(0), 0, 1);
    self->primary.initialize(D_006D1F00, false, true);
    u8 *entry = self->palettes->get(2);
    func_0017CFE8(&self->primary, (void *)((u32)entry + 16));
    self->secondary.initialize(D_006D1F10, false, false);
    func_0017CFE8(&self->secondary, self->palettes->get(0));
    self->third.initialize(D_006D1F20, false, false);
    func_0017CFE8(&self->third, self->palettes->get(3));
    self->duration = self->params->duration;
    for (s32 i = 0; i < 16; ++i)
        self->slots[i] = 0;
    self->handle = func_0018A774(resource, self->nameBuffer);
    if (self->handle) {
        func_00187B04(self->state);
        func_00196BA4(self->substate);
    }
    name = D_006D1EE0;
    f32 zero = 0.0f;
    /* matching device: finish the name copy before clearing the position. */
    asm("" : "+f"(zero) : "m"(name));
    self->y = zero;
    self->z = self->x = zero;
    /* matching device: reload the model after clearing y. */
    asm("" : "+m"(self->model) : "m"(name.b), "m"(self->y));
    self->bone = func_00276380(self->model, &name, 0);
    Matrix_00196444 *base = func_002764AC(self->model);
    self->transform = base[self->bone];
    self->v = self->u = zero;
    self->index = 0;
    for (s32 i = 0; i < 6; ++i)
        self->history[i] = *a;
    self->active = false;
}

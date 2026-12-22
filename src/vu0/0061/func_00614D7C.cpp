/* matching device: -mvu0-use-vf1-vf31 for the vector builtins. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z, w; };
struct Record { bool valid; u8 pad[0x5F]; } __attribute__((aligned(16)));
struct Records { Record *first, *last, *end; };
struct Names { Name *first, *last, *end; };
struct Place { u8 pad[0x20]; s128 position; s128 rotation; };
struct Light {
    u8 pad[0x30];
    s128 position, target, direction;
};
struct Params {
    s32 recordCount, nameCount;
    Name name, place, image;
    Name records[4], names[4];
};
struct Self;
struct Listener { const char *vt; Self *owner; };
struct Fade { const char *vt; bool active; s32 from, to; f32 time; bool enabled; };
struct Self {
    const char *vt;
    u8 pad4[0x54];
    Light *light;
    bool f5C, f5D;
    Listener listener;
    Name image;
    s32 texture, width, height;
    s128 position;
    Records records;
    Names names;
    Fade fade;
};

extern "C" {
extern const char D_0071CC80[], D_006B6F18[], D_006B6F68[], D_006B6F50[];
extern void *D_00649D60;
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
Light *func_0028906C(const Name *);
Place *func_0027240C(void *, const Name &);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_003838AC(Record *, const Name *);
void func_00614FFC(Records *, const Record &);
void *func_0028A31C();
s32 func_0028A53C(void *, const Name &);
s32 func_0028A4B0(void *, s32);
void func_0028A554(void *, s32, s32 *, s32 *);
void func_00462E90(Names *, const Name &);
void *func_00281870();
void *func_00281994(void *);
void func_0027F834(void *, Listener *);
}

static inline Vec MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m.y, v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, m.z, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, a, m.w, v, 8, v);
}

/* Constructor. Sets up the light from the named place, then loads the records, the image and the names. */
extern "C" void func_00614D7C(Self *self, const Params *params)
{
    /* matching device: an unused name reserves the first stack slot. */
    Name spare;
    /* matching device: the zero is loaded once, before the first call. */
    f32 zero = 0.0f;
    func_0020AE70(self, D_0071CC80, sizeof(Self), &params->name, 5);
    self->vt = D_006B6F18;
    self->f5C = false;
    self->f5D = false;
    self->listener.vt = D_006B6F68;
    self->listener.owner = self;
    self->image = params->image;
    self->texture = 0;
    self->records.first = 0;
    self->records.last = 0;
    self->records.end = 0;
    self->names.first = 0;
    self->names.last = 0;
    self->names.end = 0;
    self->fade.vt = D_006B6F50;
    self->fade.active = true;
    self->fade.to = 9;
    self->fade.from = 9;
    self->fade.time = zero;
    self->fade.enabled = true;
    self->light = func_0028906C(&params->name);
    Place *place = func_0027240C(D_00649D60, params->place);
    self->light->position = place->position;
    /* matching device: offset and down are held as integer vectors to select the register order. */
    m2c_ee_v4si offset = (m2c_ee_v4si) MakeVec4(0.0f, 0.0f, -50.0f, 1.0f);
    Matrix m;
    func_00441F40(&m);
    func_00359E74(&m, place->rotation);
    Vec at = add((Vec)place->position, transform(m, (Vec)offset));
    m2c_ee_v4si down = (m2c_ee_v4si)MakeVec4(0.0f, -1.0f, 0.0f, 0.0f);
    Vec direction = transform(m, (Vec)down);
    Light *light = self->light;
    light->target = (s128)at;
    light->direction = (s128)direction;
    self->position = (s128)at;
    for (s32 i = 0; i < params->recordCount; i++) {
        Record record;
        func_003838AC(&record, &params->records[i]);
        if (record.valid)
            func_00614FFC(&self->records, record);
    }
    void *images = func_0028A31C();
    s32 id = func_0028A53C(images, params->image);
    if (id >= 0) {
        self->texture = func_0028A4B0(images, id);
        func_0028A554(images, id, &self->width, &self->height);
    }
    for (s32 i = 0; i < params->nameCount; i++)
        func_00462E90(&self->names, params->names[i]);
    func_0027F834(func_00281994(func_00281870()), &self->listener);
}

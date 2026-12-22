/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout and field names inferred from the parameter copies and calls. */
struct Name { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Matrix { u128 x, y, z, w; };
struct Handle { u16 index, generation; };
struct Model;
struct Params {
    u8 pad[0x60];
    Name first;
    u8 pad80[0x40];
    Name third;
    u8 padE0[0x40];
    Name second;
    u8 pad140[0x20];
    Name fourth;
    u8 pad180[8];
    f32 distance;
    u8 pad18C[4];
    f32 scale;
    f32 duration;
};
struct Point {
    s128 v;
    Point() {}
};
/* The empty element constructor still leaves its counting loop. */
struct Points {
    Point at[4];
    Points() {}
};
inline void *operator new(__SIZE_TYPE__, Points *p) { return p; }
struct Object {
    const void *vtable;
    u8 pad4[0x54];
    f32 rate; s32 time;
    s128 position;
    u8 pad70[0x10];
    u128 center, origin; s128 direction;
    f32 duration;
    u8 padB4[8];
    Params *params;
    void *owner;
    s32 state[5];
    Model *models[4];
    u8 padE8[8];
    Points points;
    f32 sizes[4];
    Handle handle;
    s32 effect;
    void *source;
    u8 pad14C[4];
    s64 serial;
};

extern "C" {
extern const char D_006E9C50[], D_006E9D60[], D_006E9D70[], D_006E9D88[];
extern const u8 D_006AE950[];
extern s64 D_006A2F28;
void func_0020AE70(Object *, const char *, s32, void *, s32);
s32 func_001D3A1C();
void *func_00246F88(const char *, s32);
void func_0035AB88(Name *, const char *);
/* matching device: the name is passed by address, the definition takes it by value. */
Params *func_001D39D8(void *, const Name *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00441F40(Matrix *);
/* matching device: the returned pointer is not used here. */
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: the result address is written as an explicit first argument. */
Matrix *func_00359EF8(Matrix *, s128, s128, s128);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_004585E0(Matrix *, s128);
void *func_00281870();
void *func_0028197C(void *, const Name *);
Model *func_0027F8CC(void *, const Name *, const Matrix *, s32);
/* matching device: the returned pointer is not used here. */
void func_00238C80(Handle *, Vec, const Name *, s128, f32);
s32 func_00238D48(Vec, const Name *);
}

static inline s64 nextSerial()
{
    s64 number = D_006A2F28;
    s64 result = number;
    ++number;
    /* matching device: one more use of the counter address orders the registers of the address and the result. */
    asm("" : "+r"(number) : "m"(D_006A2F28));
    D_006A2F28 = number;
    return result;
}

extern "C" void func_004F506C(Object *self, void *owner, const char *key, s128 position, s128 direction, void *source)
{
    Name name;
    Name *text;
    Point *point;
    Matrix matrix, view, inverse, scaling, scratch;
    Name last; Name limits;
    Handle handle;
    func_0020AE70(self, D_006E9D60, sizeof(Object), owner, 7);
    self->vtable = D_006AE950;
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    self->state[3] = 0;
    self->state[4] = 0;
    new (&self->points) Points;
    point = self->points.at;
    self->handle.generation = self->handle.index = 0xFFFF;
    self->source = source;
    self->serial = nextSerial();
    self->effect = 0;

    void *table = func_00246F88(D_006E9D70, func_001D3A1C());
    func_0035AB88(&name, key);
    Params *params = func_001D39D8(table, &name);
    self->params = params;
    self->owner = 0;
    self->center = (u128)position;
    self->position = position;
    self->origin = (u128)position;
    self->direction = direction;
    self->duration = params->duration;
    self->time = 0;
    self->rate = params->distance / params->duration;

    for (s32 i = 0; i < 4; i++) {
        /* matching device: keep the address of the name in a saved register. */
        asm("" : "=r"(text) : "0"(&limits));
        s128 from = point->v;
        point++;
        s128 to = (s128)__builtin_mips5900_vadd(15, (Vec)from, (Vec)self->direction, (Vec)from);
        s128 up = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
        func_00441F40(&inverse);
        view = *func_00359EF8(&inverse, from, to, up);
        func_00441F40(&scaling);
        inverse = *func_00359F44(&scaling, &view);
        f32 size = self->sizes[i];
        /* matching device: three more uses of the element address raise its register priority. */
        asm("" : "+f"(size) : "m"(self->sizes[i]), "m"(self->sizes[i]), "m"(self->sizes[i]));
        func_00441F40(&scratch);
        scaling = *func_004585E0(&scratch, func_0044BD3C(size, size, size, 0.0f));
        func_00441F40(&matrix);
        func_00441F70(&matrix, &inverse, &scaling);

        void *models = func_00281870();
        func_0035AB88(&name, D_006E9C50);
        void *group = func_0028197C(models, &name);
        /* matching device: save the group before the next name is prepared. */
        asm("" : "+r"(group), "+r"(text));
        Name *target = text;
        const char *label = D_006E9D88;
        /* matching device: load the label before the name address. */
        asm("" : "+r"(target) : "r"(label));
        func_0035AB88(target, label);
        Model *model = func_0027F8CC(group, text, &matrix, 0);
        /* matching device: three more uses of the point address raise its register priority. */
        asm("" : "+r"(model) : "r"(point), "r"(point), "r"(point));
        self->models[i] = model;
    }
    const s128 &up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
    limits = self->params->first;
    {
        Vec center = (Vec)self->center;
        func_00238C80(&handle, center, text, (s128)up, self->params->scale);
    }
    limits = self->params->second;
    func_00238D48((Vec)self->center, text);
    limits = self->params->third;
    func_00238C80(&handle, (Vec)self->center, text, (s128)up, self->params->scale);
    self->handle = handle;
    last = self->params->fourth;
    self->effect = func_00238D48((Vec)self->center, &last);
}

/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "game/entity/ParalyzerEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Matrix { u128 x, y, z, w; };
struct Handle { u16 index, generation; };
struct Model;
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

extern "C" {
extern const char D_006E9C50[], D_006E9D60[], D_006E9D70[], D_006E9D88[];
extern const u8 ParalyzerEntity_vtable[];
extern s64 D_006A2F28;
void Entity_construct_base(ParalyzerEntity *, const char *, s32, void *, s32);
s32 func_001D3A1C();
void *func_00246F88(const char *, s32);
void Octaword_fromText(Name *, const char *);
/* matching device: the name is passed by address, the definition takes it by value. */
ParalyzerEntityParams *func_001D39D8(void *, const Name *);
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

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void ParalyzerEntity_construct(ParalyzerEntity *self, void *owner, const char *key, s128 position,
                                          s128 direction, void *source)
{
    Name name;
    Name *text;
    Point *point;
    Matrix matrix, view, inverse, scaling, scratch;
    Name last; Name limits;
    Handle handle;
    Entity_construct_base(self, D_006E9D60, sizeof(ParalyzerEntity), owner, 7);
    *(const void **)self = ParalyzerEntity_vtable;
    self->link.shot = 0;
    self->link.params = 0;
    self->link.event = 0;
    self->link.target = 0;
    self->link.listener = 0;
    new ((Points *)self->points) Points;
    point = ((Points *)self->points)->at;
    ((Handle *)self->trail)->generation = ((Handle *)self->trail)->index = 0xFFFF;
    self->source = source;
    self->serial = nextSerial();
    self->sound = 0;

    void *table = func_00246F88(D_006E9D70, func_001D3A1C());
    Octaword_fromText(&name, key);
    ParalyzerEntityParams *params = func_001D39D8(table, &name);
    self->params = params;
    self->ownParams = 0;
    (u128 &)self->start = (u128)position;
    (s128 &)self->tip = position;
    (u128 &)self->f90 = (u128)position;
    (s128 &)self->direction = direction;
    self->speed = params->speed;
    (s32 &)self->time = 0;
    self->flightTime = params->distance / params->speed;

    for (s32 i = 0; i < 4; i++) {
        /* matching device: keep the address of the name in a saved register. */
        asm("" : "=r"(text) : "0"(&limits));
        s128 from = point->v;
        point++;
        s128 to = (s128)__builtin_mips5900_vadd(15, (Vec)from, self->direction, (Vec)from);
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
        Octaword_fromText(&name, D_006E9C50);
        void *group = func_0028197C(models, &name);
        /* matching device: save the group before the next name is prepared. */
        asm("" : "+r"(group), "+r"(text));
        Name *target = text;
        const char *label = D_006E9D88;
        /* matching device: load the label before the name address. */
        asm("" : "+r"(target) : "r"(label));
        Octaword_fromText(target, label);
        Model *model = func_0027F8CC(group, text, &matrix, 0);
        /* matching device: three more uses of the point address raise its register priority. */
        asm("" : "+r"(model) : "r"(point), "r"(point), "r"(point));
        self->models[i] = model;
    }
    const s128 &up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
    limits = (const Name &)self->params->startEffect;
    {
        Vec center = (Vec)(u128 &)self->start;
        func_00238C80(&handle, center, text, (s128)up, self->params->radius);
    }
    limits = (const Name &)self->params->startSound;
    func_00238D48(self->start, text);
    limits = (const Name &)self->params->trailEffect;
    func_00238C80(&handle, self->start, text, (s128)up, self->params->radius);
    *(Handle *)self->trail = handle;
    last = (const Name &)self->params->flySound;
    self->sound = func_00238D48((Vec)(u128 &)self->start, &last);
}

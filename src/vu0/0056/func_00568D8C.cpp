#include "common.h"

namespace {
/* Layouts inferred from the transform, the effect handle and the two state updates. Field names are guesses. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    /* matching device: the character view makes the copy's stores conflict with later loads. */
    union { s128 v[2]; char text[32]; };
    Name() {}
    /* matching device: read the source as plain quadwords so only the stores conflict. */
    Name &operator=(const Name &o)
    {
        const s128 *from = (const s128 *)&o;
        v[0] = from[0];
        v[1] = from[1];
        return *this;
    }
};
struct Matrix { Vec row[4]; };
/* The mixed member types order the record copy before every later load. */
struct Record { s128 velocity, spare; f32 power; s128 kind; s64 serial; };
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165494. */
struct Handle {
    u16 id, generation;
    Handle() {}
    Handle(const Handle &h) : id(h.id), generation(h.generation) {}
};
struct State { s32 first, second; };
struct Model { u8 pad[0x40]; Vec position; };
struct Owner { u8 pad[0x14]; Model *model; u8 pad18[8]; void *target; };
struct Params {
    u8 pad[0x60];
    Name motion;
    u8 pad80[0x20];
    Name joint;
    u8 padC0[0x28];
    f32 duration, scale;
};
struct Action {
    void *vt;
    Owner *owner;
    State state;
    u8 pad10[8];
    Params *params;
    Record record;
    u8 pad70[0x28];
    Handle effect;
    s32 sound;
    u8 padA0[8];
    f32 elapsed;
};

/* matching device: vf0 supplies the hardware zero vector and W of one. */
register Vec unit asm("vf0");

static inline Vec axisZ()
{
    Vec v;
    /* matching device: the two masked instructions below define all four lanes. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

static inline f32 magnitude(f32 v)
{
    /* matching device: keep the absolute value in the FPU. */
    asm("abs.s %0,%1" : "=f"(v) : "f"(v));
    return v;
}
}

/* matching device: placement new lets the effect call build its result straight in the local handle. */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

extern "C" {
extern f32 D_00635488;
extern s64 D_006A2F28;
extern const s128 D_00706F30;
extern const Name D_00706F40, D_00706F60;
extern const State D_00706F80, D_00706F88;
/* matching device: explicit result pointer instead of a returned structure. */
void func_00277E6C(Matrix *, Model *, const Name &);
s128 func_00468E24(Matrix *, s128);
void func_0048C3A4(Record *, s128, s128, s128, f32, s64);
s128 func_0044BD3C(f32, f32, f32, f32);
Handle func_00165494(const Name &, s128, s128, s128);
s32 func_0036252C(const Name &, s128, s32, s32, u8, s32, u8, f32);
/* matching device: integer force argument here. */
s32 func_00276B68(Model *, const Name &, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
s32 func_00316174(Action *, s32);
/* matching device: returns the memory-typed vector here. */
Vec func_003167D4(void *);
f32 func_00359E48(Vec);
f32 func_00276580(Model *);
f32 func_00312588(f32);
void func_00569670(Action *);

s32 func_00568D8C(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    Matrix matrix;
    Record record;
    Handle effect;
    Name name, sound;
    State state, copy;
    if (self->elapsed == 0.0f) {
        func_00277E6C(&matrix, owner->model, self->params->joint);
        s128 position = func_00468E24(&matrix, (s128)unit);
        Vec axis = axisZ();
        s128 direction = func_00468E24(&matrix, (s128)axis);
        func_0048C3A4(&record, D_00706F30, direction, position, 10.0f, D_006A2F28++);
        self->record = record;
        f32 scale = self->params->scale;
        sound = D_00706F40;
        name = sound;
        new (&effect) Handle(func_00165494(name, position, func_0044BD3C(scale, scale, scale, scale), direction));
        self->effect = effect;
        sound = D_00706F60;
        self->sound = func_0036252C(sound, position, 64, 64, 0, 0, 0, 1.0f);
    } else if (self->params->duration <= self->elapsed) {
        state = D_00706F80;
        self->state = state;
        copy = state;
        return func_00316174(self, flags);
    } else {
        Model *model = owner->model;
        /* matching device: subtract the model position from the target in vf1. */
        register Vec target asm("vf1") = func_003167D4(owner->target);
        f32 angle = func_00359E48(__builtin_mips5900_vsub(15, target, model->position, target));
        if (magnitude(func_00312588(angle - func_00276580(model))) > 0.1f) {
            copy = D_00706F88;
            self->state = copy;
            state = copy;
            return func_00316174(self, flags);
        }
    }
    Model *model = owner->model;
    if (func_00276B68(model, self->params->motion, 0, 0, 0.0f))
        func_002767F4(model);
    func_002773D4(model, 0, 0);
    self->elapsed += D_00635488;
    func_00569670(self);
    return 0;
}
}

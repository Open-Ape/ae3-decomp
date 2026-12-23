#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked vector moves. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register Vec unit asm("vf0");

struct Name { s128 part[2]; };
struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Model;
struct Node { u8 pad[0x30]; s128 position; };

/* The stage object holds two effects that sit on the switches. */
struct Stage { u8 pad[0x10A0]; u8 first[0xE0]; u8 second[0xE0]; };

/* Field names are inferred from the calls. */
struct boss_Red {
    u8 pad[0xE0];
    Model *model;
    u8 gapE4[12];
    u8 rotation[0x10];
    s128 scale;
    u8 gap110[0x96];
    u8 hidden;
    u8 gap1A7[0x3E9];
    Model *arena;
    u8 gap594[0x5C];
    Stage *stage;
    u8 gap5F4[0x1AC];
    s128 arenaPosition;
    u8 gap7B0[0x50];
    u8 field800[0x6F0];
    u8 fieldEF0[4];
};

extern "C" {
extern const char D_006BEAD8[], D_006BF050[], D_006BF068[], D_006BF080[];
void func_00246604(void *);
void func_0010E974(Model *);
void func_0010E794(Model *);
void func_002782D0(Model *);
void func_00441F40(Matrix *);
void func_00275F78(Model *, const Matrix *);
void func_00285E60(const Matrix *, f32, f32);
void func_00109514(void *);
void func_00276234(Model *, void *);
void func_00276538(Model *, s128);
s32 func_00112CC4();
void Octaword_fromText(Name *, const char *);
Node *entities_find_0020B130(const Name *);
void func_0010D080(void *, s128);
void *func_0010F894(Model *);
void func_00105710(Matrix *, void *, const char *);
void func_00108710(s128, const Name *);
void func_001087A0(s128, const Name *);
}

static inline Matrix translation(s128 position)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    Pair last = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = (u128)w;
    return Matrix(m);
}

static inline Matrix identity()
{
    Matrix m;
    func_00441F40(&m);
    Pair zero = (Pair)(__int128_t)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 y = (u128)__builtin_mips5900_pcpyud((Pair)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

extern "C" void boss_Red_doPreDraw(boss_Red *self)
{
    func_00246604(self->field800);
    if (self->arena) {
        func_0010E974(self->arena);
        func_0010E794(self->arena);
        func_002782D0(self->arena);
        {
            Matrix world = translation(self->arenaPosition);
            func_00275F78(self->arena, &world);
        }
        {
            Matrix world = identity();
            func_00285E60(&world, 4.0f, 1.0f);
        }
    }
    func_00109514(self->fieldEF0);
    if (self->model) {
        func_00276234(self->model, self->rotation);
        func_00276538(self->model, self->scale);
    }
    if (func_00112CC4() == 1) {
        Name second, first;
        Octaword_fromText(&first, D_006BF050);
        s128 position = entities_find_0020B130(&first)->position;
        Octaword_fromText(&second, D_006BF068);
        s128 next = entities_find_0020B130(&second)->position;
        func_0010D080(self->stage->first, position);
        func_0010D080(self->stage->second, next);
    }
#ifdef VERSION_SCPS_15096
    if (self->model && self->hidden == 1) {
        Matrix center;
        func_00105710(&center, func_0010F894(self->model), D_006BEAD8);
        s128 position = center.w;
        Name name;
        Octaword_fromText(&name, D_006BF080);
        func_00108710(position, &name);
    }
#else
    if (self->model) {
        Matrix center;
        func_00105710(&center, func_0010F894(self->model), D_006BEAD8);
        s128 position = center.w;
        if (!self->hidden) {
            Name name;
            Octaword_fromText(&name, D_006BF080);
            func_00108710(position, &name);
        } else {
            s128 offset = m2c_ee_vec4_bits(0.0f, 60.0f, 0.0f, 0.0f);
            Name name;
            Octaword_fromText(&name, D_006BF080);
            func_001087A0(offset, &name);
        }
    }
#endif
}

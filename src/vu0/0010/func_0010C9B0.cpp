/* Returns the matrix an effect is attached to: identity, a position, or a node of its owner. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU moves. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" void func_00441F40(Matrix *);

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

struct Name { u128 lo, hi; };
struct Skeleton;
struct Part { u8 pad[0xFC]; Skeleton *skeleton; };
struct Model;

struct Owner {
    struct Methods {
        void *unk00[11];
        Matrix (*matrix)(Owner *);
    } *methods;
    u8 pad04[0x2C];
    Vec position;
    u8 pad40[0xDC - 0x40];
    Part *part;
    Model *model;
};

struct Attachment {
    void *vtable;
    char node[0x20];
    s32 unk24, unk28;
    Owner *owner;
    s32 kind;
};

extern "C" {
Name Octaword_fromText(const char *);
s32 func_0023C194(Skeleton *, const Name &, s32);
Matrix *func_0023CE90(Skeleton *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Part *func_0010F894(Model *);
Matrix func_001092E0(Part *, const char *);
Matrix func_00105710(Part *, const char *);
}

static inline Matrix Identity()
{
    Matrix m;
    Pair zero = (Pair)(__int128_t)0;
    /* matching device: the rows are held as quadwords, which orders the row stores as in the game. */
    u128 r3 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    u128 r0 = (u128)__builtin_mips5900_prot3w((Words)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((Words)r0);
    m.w = r3;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

static inline Matrix Translate(Vec t)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    /* matching device: the rows are held as quadwords, which orders the row stores as in the game. */
    u128 r3 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    u128 r0 = (u128)__builtin_mips5900_prot3w((Words)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((Words)r0);
    m.w = (u128)w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" Matrix func_0010C9B0(Attachment *self)
{
    Matrix out;
    switch (self->kind) {
    case 0:
        out = Identity();
        break;
    case 1:
        out = Translate(self->owner->position);
        break;
    case 2:
    case 3:
    case 4:
        out = self->owner->methods->matrix(self->owner);
        break;
    case 5: {
        out = self->owner->methods->matrix(self->owner);
        Skeleton *skeleton = self->owner->part->skeleton;
        Name name = Octaword_fromText(self->node);
        s32 index = func_0023C194(skeleton, name, 0);
        out = out * func_0023CE90(skeleton)[index];
        break;
    }
    case 6:
        if (self->owner->model)
            out = func_001092E0(func_0010F894(self->owner->model), self->node);
        break;
    case 7:
        out = func_00105710(self->owner->part, self->node);
        break;
    case 8:
        if (self->owner->model)
            out = func_00105710(func_0010F894(self->owner->model), self->node);
        break;
    }
    return out;
}

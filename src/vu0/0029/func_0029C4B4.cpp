/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Name {
    s128 lo, hi;
};

struct Matrix {
    v4sf row[4];
    Matrix();
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

/* One entry of a parsed placement list; names are inferred from the field accesses. */
struct Placement {
    u8 pad0[8];
    u32 element;
    s32 kind;
    s32 column;
    f32 value;
    u8 pad18[8];
    s128 position;
    s128 v30;
    s128 v40;
    s128 v50;
    v4sf direction;
    s128 rotation;
    Name name;
};

extern "C" {
char *strncpy(char *, const char *, u32);
s32 strcmp(const char *, const char *);
f32 atoff(const char *);
Name Octaword_fromText(const char *) throw();
Matrix *func_00359E74(Matrix *, s128);
/* matching device: the callers pass the value although the definition takes no arguments. */
s32 func_0029C2D0(s128 *);
s128 func_0029C30C(Placement *, const char *);
extern const char D_006F2680[], D_006F2690[];
}

static inline v4sf UnitZ()
{
    v4sf v;
    v = __builtin_mips5900_vsub(11, vz, vz, v);
    v = __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
    return v;
}

static inline Matrix Rotation(s128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline v4sf Transform(const Matrix &m, v4sf v)
{
    v4sf r = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m.row[3], v, 8, r);
}

extern "C" void func_0029C4B4(Placement *self, const char *s, s32 len)
{
    char text[len + 1];
    strncpy(text, s, len);
    text[len] = 0;
    char *p = text;
    while (*p == ' ' || *p == '\t' || *p == '\n')
        p++;
    if (!*p)
        return;
    switch (self->element) {
    case 0:
        if (strcmp(D_006F2680, p) == 0) {
            self->kind = 0;
        } else if (strcmp(D_006F2690, p) == 0) {
            self->kind = 1;
            self->name = Octaword_fromText(0);
        } else {
            self->kind = -1;
        }
        self->column = 0;
        break;
    case 1:
        if (self->kind == 0) {
            self->position = func_0029C30C(self, p);
            func_0029C2D0(&self->position);
        } else if (self->kind == 1) {
            self->v40 = func_0029C30C(self, p);
        }
        break;
    case 2:
        if (self->kind == 1) {
            self->rotation = func_0029C30C(self, p);
            self->direction = Transform(Rotation(self->rotation), UnitZ());
            s128 scale = func_0029C30C(self, p);
            func_0029C2D0(&scale);
        }
        break;
    case 3:
        if (self->kind == 0)
            self->v30 = func_0029C30C(self, p);
        else if (self->kind == 1)
            self->v50 = func_0029C30C(self, p);
        break;
    case 4:
        if (self->kind == 0) {
            if (self->column == 1)
                self->value = atoff(p);
        } else if (self->kind == 1) {
            if (self->column == 2)
                self->name = Octaword_fromText(p);
        }
        self->column++;
        break;
    }
}

/*
 * Copies of one model at the places of a file ("ops"), for example the same lamp in many places of a stage.
 *
 * matching device: the matrices have a type of their own here; with the one of game/models/i3d.h two registers of the
 * scale are the other way round.
 */

#include "game/types.h"

typedef float Floats __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Longs __attribute__((vector_size(16)));

/* The constant vector (0, 0, 0, 1) of the vector unit. */
register Floats vf0 asm("vf0");

struct Name { s128 lo, hi; };

/* The start of Model of game/models/scene_model.h. */
struct Model {
    Name name;
    u8 unknown_20[0x12];
    u8 canBeHidden;         /* 0x32 */
    u8 isLit;               /* 0x33 */
};

struct Scene;

struct Matrix {
    Words x, y, z;
    Floats w;

    Matrix() throw();
    Matrix(const Matrix &other) { x = other.x; y = other.y; z = other.z; w = other.w; }
    Matrix(Floats a, Floats b, Floats c, Floats d) { (Floats &)x = a; (Floats &)y = b; (Floats &)z = c; w = d; }
    void operator=(const Matrix &other)
    {
        (s128 &)x = (const s128 &)other.x;
        (s128 &)y = (const s128 &)other.y;
        (s128 &)z = (const s128 &)other.z;
        (s128 &)w = (const s128 &)other.w;
    }
};

/* The contents of the file. */
struct ModelPlaces {
    u32 tag;                /* the lower three bytes are "OPS" */
    s32 unknown_04, unknown_08;
    s32 count;

    struct Entry {
        Name name;
        s128 position, rotation, scale;
    } entries[1];
};

extern "C" {
Matrix *Matrix_fromQuaternion(Matrix *self, s128 rotation);                             /* the matrix of a rotation */
Matrix *Matrix_multiply(Matrix *self, const Matrix *a, const Matrix *b);          /* a * b */
Model *Scene_createModel(Scene *self, const Name &type, const Matrix &matrix, s32 isBackground);
s32 Model_createBillboards(Model *model);                                                /* after the matrix was changed */
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

static inline Matrix translation(s128 position)
{
    Matrix m;
    Floats w;
    w = __builtin_mips5900_vmove(7, (Floats)position, w);
    w = __builtin_mips5900_vmove(8, vf0, w);
    Longs zero = (Longs)(s128)0;
    Longs one = __builtin_mips5900_pcpyud(zero, (Longs)__builtin_mips5900_prot3w((Words)vf0));
    Longs y = __builtin_mips5900_pcpyud(one, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = (Words)y;
    m.z = z;
    return Matrix(m);
}

static inline Matrix scaling(s128 scale)
{
    Matrix m;
    Floats y = (Floats)scale;
    Floats z = __builtin_mips5900_vsub(11, y, y, y);
    Floats x = __builtin_mips5900_vsub(14, y, y, y);
    y = __builtin_mips5900_vsub(13, y, y, y);
    Floats w = vf0;
    (Floats &)m.x = x;
    (Floats &)m.y = y;
    (Floats &)m.z = z;
    m.w = w;
    return Matrix((Floats)m.x, (Floats)m.y, (Floats)m.z, m.w);
}

/* Makes a model of this type at each place of the file; -1 if the data is something else. The copies get the names of the
 * file, are not drawn when something hides them, and get plain white light. */
extern "C" s32 Scene_placeModels(Scene *self, const Name &type, const ModelPlaces *places)
{
    if ((places->tag & 0xFFFFFF) != 0x53504F)
        return -1;
    const ModelPlaces::Entry *entry = places->entries;
    for (s32 i = 0; i < places->count; ++i, ++entry) {
        Matrix rotation, matrix;
        Matrix_fromQuaternion(&rotation, entry->rotation);
        matrix = translation(entry->position) * rotation * scaling(entry->scale);
        Model *model = Scene_createModel(self, type, matrix, 0);
        model->name = entry->name;
        model->canBeHidden = 1;
        model->isLit = 0;
        Model_createBillboards(model);
    }
    return 0;
}

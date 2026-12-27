/*
 * One function of object_shapes.cpp.
 * matching device: its last constant stands at the end of the constants of the file, where the zeros of the alignment would count
 * as a part of it.
 */
#include "game/collision/object_shapes.h"

extern "C" {
s32 Animator_findNode(ShapedModel *model, const simd::Octaword *bone);  /* the number of a bone, or -1 */
Matrix *Animator_getModelMtxArray(ShapedModel *model);              /* the matrices of its bones */
void Matrix_splitScale(Matrix *turn, simd::Vector *size, const Matrix *m);  /* takes a matrix apart */
}

struct Rows {
    Vec row[4];
};

struct ScaleRows {
    Vec row[4];

    ScaleRows() {}
    void set(Vec size)
    {
        Vec z = __builtin_mips5900_vsub(11, size, size, size);
        Vec x = __builtin_mips5900_vsub(14, size, size, size);
        size = __builtin_mips5900_vsub(13, size, size, size);
        row[1] = size;
        row[0] = x;
        row[2] = z;
        row[3] = vecUnit;
    }
};

/* The matrix that makes everything larger by this factor. matching device: two types keep the matrix and its copy apart. */
static inline Rows scaling(f32 factor)
{
    ScaleRows made;
    Rows result;
    Matrix_construct(&made);
    u128 size = simd_Vector_make(factor, factor, factor, 0.0f);
    result.row[3] = vecUnit;
    made.set((Vec)size);
    result.row[0] = made.row[0];
    result.row[1] = made.row[1];
    result.row[2] = made.row[2];
    return result;
}

static inline Matrix operator*(const Matrix &a, const Rows &b) { return a * *(const Matrix *)&b; }

void ModelBox::draw(ShapedModel *model, s32 what)
{
    if (boneNumber < 0) {
        s32 found = Animator_findNode(model, &bone);
        boneNumber = found < 0 ? 0 : found;
    }
    Matrix &moved = Animator_getModelMtxArray(model)[boneNumber];
    Matrix world = model->world * moved * place;
    if (what & 2) {
        u128 cyan = makeVec(0.0f, 1.0f, 1.0f, 1.0f);
        Matrix m = world * scaling(1.1f);
        DbgDraw_addBox(&debugDraw(), &m, cyan, 0);
    }
    if ((u8)(what & 1)) {
        u128 magenta = makeVec(1.0f, 0.0f, 1.0f, 1.0f);
        Matrix m = world * scaling(1.05f);
        DbgDraw_addBox(&debugDraw(), &m, magenta, 0);
    }
}

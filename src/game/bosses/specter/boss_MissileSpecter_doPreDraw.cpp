/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/specter.h"
#include "game/bosses/specter_local.h"

/* A matrix as the result of a function. */
struct MarkMatrix {
    u128 x, y, z, w;
    MarkMatrix() { Matrix_construct(this); }
};

/* The matrix that makes a mark larger or smaller. */
struct MarkScale {
    Vec x, y, z, w;
};

/* Its rows while they are worked out. */
struct ScaleRows {
    Vec row[4];
    ScaleRows() {}
    ScaleRows &set(Vec scale)
    {
        Vec z = __builtin_mips5900_vsub(11, scale, scale, scale);
        Vec x = __builtin_mips5900_vsub(14, scale, scale, scale);
        scale = __builtin_mips5900_vsub(13, scale, scale, scale);
        row[1] = scale;
        row[0] = x;
        row[2] = z;
        row[3] = vuUnitW;
        return *this;
    }
};

extern "C" {
s32 Model_setMatrix(SceneryModel *model, const MarkMatrix *matrix); /* puts it there */
MarkMatrix *Matrix_makeTranslation(MarkMatrix *out, u128 position);
void boss_MissileSpecter_doPreDraw(boss_MissileSpecter *self);
}

static inline MarkMatrix translation(u128 position)
{
    MarkMatrix m;
    return *Matrix_makeTranslation(&m, position);
}

static inline MarkMatrix operator*(const MarkMatrix &a, const MarkMatrix &b)
{
    MarkMatrix product;
    /* matching device: the addresses of the two factors come before that of the product. */
    register const MarkMatrix *left asm("a1") = &a;
    register const MarkMatrix *right asm("a2") = &b;
    register MarkMatrix *out asm("a0") = &product;
    asm("" : "+r"(left), "+r"(right), "+r"(out));
    Matrix_multiply(out, left, right);
    return product;
}

static inline MarkMatrix operator*(const MarkMatrix &a, const MarkScale &b)
{
    MarkMatrix product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* The rotation about Y. */
static inline MarkMatrix rotationY(f32 radians)
{
    MarkMatrix m;
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vectorMixed(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return MarkMatrix(m);
}

static inline MarkScale scaling(u128 scale)
{
    ScaleRows rows;
    MarkScale m;
    Matrix_construct(&rows);
    m.w = vuUnitW;
    rows.set((Vec)scale);
    m.x = rows.row[0];
    m.y = rows.row[1];
    m.z = rows.row[2];
    return m;
}

/* Puts the two marks on the floor where the missile will hit: they turn against each other, and the outer one becomes smaller.
 * Called in every frame before the missile is drawn. */
void boss_MissileSpecter_doPreDraw(boss_MissileSpecter *self)
{
    {
        MarkMatrix place = translation(withHeight(self->target, 0.1f)) * rotationY(self->markAngle)
                           * scaling(vectorMixed(self->markSize, 1.0f, self->markSize, 0.0f));
        Model_setMatrix(self->outerMark, &place);
    }
    {
        MarkMatrix place = translation(withHeight(self->target, 0.1f)) * rotationY(-self->markAngle)
                           * scaling(vectorMixed(4.0f, 1.0f, 4.0f, 0.0f));
        Model_setMatrix(self->innerMark, &place);
    }
}

/*
 * The matrix with which a model is drawn: Model::matrix, with its three axes longer by Model::drawScale if usesDrawScale is
 * set. The place stays.
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

extern "C" void Matrix_construct(void *matrix);

/* matching device: rows go through three access types with separate alias sets, which decides the store order. */
struct OutRow { u128 q; };
struct LocalRow { u128 q; };

struct Matrix {
    u128 row[4];
    Matrix() { Matrix_construct(this); }
};

struct Model {
    u8 unknown_00[0x38];
    f32 drawScale;
    u8 unknown_3C[0x14];
    Matrix matrix;
};

static inline void setRow(u128 *row, Vec v) { *row = (u128)v; }

static inline void setOutRow(u128 *row, Vec v)
{
    OutRow t;
    t.q = (u128)v;
    *(OutRow *)row = t;
}

static inline void setLocalRow(u128 *row, Vec v)
{
    LocalRow t;
    t.q = (u128)v;
    *(LocalRow *)row = t;
}

extern "C" Matrix *Model_getDrawMatrix(Matrix *out, const Model *self, bool usesDrawScale)
{
    if (!usesDrawScale) {
        *out = self->matrix;
        return out;
    }
    Matrix local;
    f32 size = self->drawScale;
    Vec x = (Vec)self->matrix.row[0];
    Vec y = (Vec)self->matrix.row[1];
    Vec z = (Vec)self->matrix.row[2];
    Vec sx = __builtin_mips5900_vmulf(15, x, size, x);
    Vec position = (Vec)self->matrix.row[3];
    setLocalRow(&local.row[3], position);
    setRow(&local.row[0], sx);
    Vec sy = __builtin_mips5900_vmulf(15, y, size, y);
    /* matching device: empty links on the last local row set the priorities of the scale and of the first product. */
    asm("" : "+m"(local.row[3]) : "j"(size));
    setRow(&local.row[1], sy);
    Vec sz = __builtin_mips5900_vmulf(15, z, size, z);
    setRow(&local.row[2], sz);
    setOutRow(&out->row[0], sx);
    setOutRow(&out->row[1], sy);
    setRow(&out->row[2], sz);
    setOutRow(&out->row[3], position);
    asm("" : "+m"(local.row[3]) : "j"(sx));
    return out;
}

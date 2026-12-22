/* matching device: -fno-strict-aliasing schedules the model load before the key copy. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };
/* The output takes its translation from the fourth row of a local matrix. */
struct Matrix {
    u128 row[4];
    Matrix() {}
    Matrix(const Matrix &m) {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};
struct Output { u8 pad[0x20]; u128 first, second, field40, velocity, position; };
struct MatrixOwner {
    u8 pad[0x6F4];
    u32 flags;
#ifdef VERSION_SCPS_15096
    u8 pad6F8[0x60];
#else
    u8 pad6F8[0x68];
#endif
    void *model;
};

extern "C" {
extern const Name D_006F8E90, D_006F8EB0;
Output *func_002BD32C(s32);
void func_00441F40(Matrix *);
void *func_00268AA4(void *);
void func_002564AC(void *, const Name &, Matrix *);
void func_00277D0C(MatrixOwner *, const Name &, Matrix *);
}

extern "C" void func_002BC154(MatrixOwner *self, s32 index)
{
    Output *out = func_002BD32C(index);
    Matrix matrix;
    func_00441F40(&matrix);
    Name key;
    if (self->flags & 0x2000) {
        key = D_006F8E90;
        func_002564AC(func_00268AA4(self->model), key, &matrix);
    } else {
        key = D_006F8EB0;
        func_00277D0C(self, key, &matrix);
    }

    /* matching device: bind the zero and upper pair to t6 and t5 for the two packs. */
    register s32 zero asm("t6") = 0;
    v4si pair;
    register v4si upper asm("t5");
    v4si origin;
    /* matching device: build the two lane pairs from scalar operands. */
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(zero));
    asm("ppacw %0,%1,%2" : "=r"(upper) : "r"(1.0f), "r"(zero));
    origin = __builtin_mips5900_ppacw(pair, pair);
    out->velocity = (u128)origin;
    out->position = matrix.row[3];
    u128 unit = (u128)__builtin_mips5900_ppacw(upper, pair);
    out->second = unit;
    out->first = unit;
}

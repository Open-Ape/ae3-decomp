// func_00240C14 and func_00240D1C: copy constructor (base-object and complete-object copies) of a small matrix
// palette: a header, two 16-bit entries and an owned array of 4x4 matrices. (placeholder class names; see
// tools/cpp_dtors.py)
#include "common.h"
typedef unsigned int size_t;

void *operator new[](size_t);

struct Vec4 {
    u128 v;
    Vec4() {}
    Vec4 &operator=(const Vec4 &o)
    {
        v = o.v;
        return *this;
    }
};

struct Matrix {
    Vec4 x, y, z, w;
    Matrix() throw();
};

struct MatrixArray {
    Matrix *p;
    MatrixArray() {}
    void operator=(Matrix *q) { p = q; }
};

struct B_00240C14 {
    s32 f00;
    u16 ids[2];
    s32 f08;
    s32 count;
    MatrixArray matrices;
    B_00240C14(const B_00240C14 &o);
};

B_00240C14::B_00240C14(const B_00240C14 &o) : f00(o.f00), f08(o.f08), count(o.count)
{
    matrices = new Matrix[count];
    for (s32 i = 0; i < count; i++) {
        Matrix *dst = (Matrix *)((i << 6) + (s32)matrices.p);
        const Matrix *src = (const Matrix *)((i << 6) + (s32)o.matrices.p);
        *dst = *src;
        ids[i] = o.ids[i];
    }
}

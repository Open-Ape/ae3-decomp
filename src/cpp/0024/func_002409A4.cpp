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

extern "C" {
s32 func_003A7D08(char *);
u16 func_003A8140(char *);
int func_003A8240(u8 *, const char *);
}


struct B_002409A4 {
    char *source;
    s16 ids[2];
    s32 wall;
    s32 count;
    MatrixArray matrices;
    B_002409A4(char *p, const Matrix &m);
};

B_002409A4::B_002409A4(char *p, const Matrix &m) : source(p)
{
    func_003A7D08(p);
    count = func_003A8140(p);
    matrices = new Matrix[count];
    for (int i = 0; i < count; ++i)
        matrices.p[i] = m;
    for (int i = 0; i < count; ++i)
        ids[i] = 0;
    wall = func_003A8240((u8 *)p, "coll_wall");
}

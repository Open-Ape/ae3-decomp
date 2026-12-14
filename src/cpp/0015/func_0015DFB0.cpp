// Constructor of a matrix-based object from three vectors: keeps the third and builds the rest in func_0015E104.
// Retail keeps both constructor copies: the base-object one (C2) at 0x0015DFB0 and the complete-object one (C1) at
// 0x0015E008.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Matrix {
    v4si r[4];
    Matrix();
};

struct B_0015DFB0;
extern "C" {
void func_0015E104(B_0015DFB0 *, v4si, v4si);
}

struct B_0015DFB0 {
    Matrix matrix;
    v4si f40;
    B_0015DFB0(v4si a, v4si b, v4si c);
};

B_0015DFB0::B_0015DFB0(v4si a, v4si b, v4si c)
{
    f40 = c;
    func_0015E104(this, b, a);
}

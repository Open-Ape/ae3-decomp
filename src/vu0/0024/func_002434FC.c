/* matching device: use -Os -G0 -mvu0-use-vf1-vf31 to reproduce the instruction schedule. */
#include "common.h"

/* The matrix, point and option layouts follow the aligned loads and query arguments. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 row[4]; } Matrix;
typedef struct { u8 pad[0x20]; Matrix matrix; } Object;
typedef struct {
    f32 value;
    u8 pad[4];
    u8 first, second;
    u8 padA[0x16];
    s128 origin, axis;
    Vec left, right;
} Options;
typedef union { Vec point; f32 value[4]; } Point;
extern u8 D_006490E4;
s128 func_0044BD3C(f32, f32, f32, f32);
void func_002426A8(void *, Object *, Options *);
int func_003BFE60(void *, void *, void *);

s32 func_002434FC(Object *self, u8 *params)
{
    Matrix matrix;
    u8 tree[0x30];
    Point query[2];
    Options options;
    f32 zero = 0.0f;
    matrix.row[0] = self->matrix.row[0];
    /* matching device: complete the first row before scheduling the rest of the matrix. */
    asm("" : "+m"(matrix.row[0]));
    matrix.row[1] = self->matrix.row[1];
    matrix.row[2] = self->matrix.row[2];
    matrix.row[3] = self->matrix.row[3];
    options.value = zero;
    options.first = params[0x28];
    options.second = params[0x29];
    options.origin = func_0044BD3C(zero, zero, zero, 1.0f);
    options.axis = func_0044BD3C(1.0f, zero, zero, 1.0f);
    func_002426A8(tree, self, &options);

    /* matching device: keep the binding in a0 across the vector setup. */
    register u8 *node asm("a0") = tree;
    Vec start = *(Vec *)params;
    query[0].point = start;
    Vec end = *(Vec *)(params + 0x10);
    /* matching device: set the binding before issuing the point store. */
    asm("" : "+r"(node));
    /* matching device: store the starting point before setting the matrix argument. */
    asm("" : "+m"(query[0]));
    Vec delta = __builtin_mips5900_vsub(15, end, start, end);
    D_006490E4 = 0;
    options.left = delta;
    options.right = delta;
    query[1].point = delta;
    query[0].value[3] = *(f32 *)(params + 0x20);
    func_003BFE60(node, query, &matrix);
    return D_006490E4;
}

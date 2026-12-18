#include "common.h"

/* The matrix and query layouts follow the quadword accesses in this handler. */
typedef struct { s128 row[4]; } Matrix;
typedef struct { u8 pad[0x20]; Matrix matrix; u8 pad60[0x14]; } Object;
typedef struct {
    f32 value;
    u8 pad[4];
    u8 first, second;
    u8 padA[0x16];
    s128 origin, axis;
    s128 left, right;
} Options;
typedef union { s128 point; f32 value[4]; } Point;
extern u8 D_006490E4;
s128 func_0044BD3C(f32, f32, f32, f32);
void func_002426A8(void *, Object *, Options *);
int func_003BFDE8(void *, void *, void *);

s32 func_002432EC(Object *self, u8 *params)
{
    Matrix matrix;
    u8 tree[0x30];
    Point query[2];
    Options options;
    f32 zero = 0.0f;

    /* matching device: fix the row registers during the matrix copy. */
    register s128 r0 asm("t4") = self->matrix.row[0];
    register s128 r1 asm("t6") = self->matrix.row[1];
    register s128 r2 asm("t5") = self->matrix.row[2];
    s128 r3 = self->matrix.row[3];
    matrix.row[0] = r0;
    matrix.row[1] = r1;
    matrix.row[2] = r2;
    matrix.row[3] = r3;
    options.value = zero;
    options.first = params[0x18];
    options.second = params[0x18];
    options.origin = func_0044BD3C(zero, zero, zero, 1.0f);
    options.axis = func_0044BD3C(1.0f, zero, zero, 1.0f);
    func_002426A8(tree, self, &options);

    f32 radius = *(f32 *)(params + 0x10);
    /* matching device: finish the radius load before clearing the hit flag. */
    asm("" : "+f"(radius) :: "memory");
    D_006490E4 = 0;
    s128 center = *(s128 *)params;
    query[0].point = center;
    options.left = center;
    options.right = center;
    query[0].value[3] = radius;
    func_003BFDE8(tree, query, &matrix);
    return D_006490E4;
}

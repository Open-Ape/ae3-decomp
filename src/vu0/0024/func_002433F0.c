#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 keeps the segment calculation in VU0. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 row[4]; } Matrix;

/* Partial layouts inferred from the matrix copy and query setup. */
typedef struct { u8 pad[0x20]; Matrix matrix; } Object;
typedef struct { Vec start, end; u8 pad[4]; u8 first, second; } Segment;
typedef struct {
    f32 value;
    u8 pad[4];
    u8 first, second;
    u8 padA[0x16];
    s128 origin, axis;
    Vec left, right;
} Options;

extern u8 D_006490E4;
s128 func_0044BD3C(f32, f32, f32, f32);
void func_002426A8(void *, Object *, Options *);
int func_003BFE60(void *, Vec *, Matrix *);

s32 func_002433F0(Object *self, const Segment *params)
{
    Matrix matrix;
    u8 tree[0x30];
    Vec query[2];
    Options options;
    f32 zero = 0.0f;

    matrix.row[0] = self->matrix.row[0];
    /* matching device: retain the first row store ahead of the other three. */
    asm("" : "+m"(matrix.row[0]));
    matrix.row[1] = self->matrix.row[1];
    matrix.row[2] = self->matrix.row[2];
    matrix.row[3] = self->matrix.row[3];

    options.value = zero;
    options.first = params->first;
    options.second = params->second;
    options.origin = func_0044BD3C(zero, zero, zero, 1.0f);
    options.axis = func_0044BD3C(1.0f, zero, zero, 1.0f);
    func_002426A8(tree, self, &options);

    /* matching device: interleave the argument copies with the two vector loads. */
    register u8 *node asm("a0") = tree;
    register Vec *q asm("a1") = query;
    Vec start = params->start;
    asm("" : "+j"(start));
    Vec end = params->end;

    /* matching device: clear the result and set up the matrix argument before vsub. */
    D_006490E4 = 0;
    Matrix *ptr = &matrix;
    asm volatile("" : "+r"(ptr));
    asm("" : "+j"(end) : "r"(ptr));
    Vec delta = __builtin_mips5900_vsub(15, end, start, end);
    query[0] = start;
    options.left = delta;
    options.right = delta;
    query[1] = delta;

    func_003BFE60(node, q, ptr);
    return D_006490E4;
}

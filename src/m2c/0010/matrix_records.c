#include "common.h"

typedef struct { s128 data[4]; } Matrix;
extern Matrix D_0072DD10;

Matrix *boss_Goliac2_getWorldMatrix(Matrix *out) {
    *out = D_0072DD10;
    return out;
}

typedef struct {
    int a, unused, b, c;
    s128 x, pad, y;
    Matrix matrix;
    int state;
} Record;

void func_00109644(Record *out, int a, s128 x, Matrix *matrix, s128 y, int b, int c) {
    out->a = a;
    out->x = x;
    out->matrix = *matrix;
    out->y = y;
    out->b = b;
    out->c = c;
    out->state = 0;
}

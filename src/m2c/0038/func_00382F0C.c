#include "common.h"

/* The four quadword rows and virtual slot are inferred from the matrix calls. */
typedef struct { s128 row[4]; } Matrix;
typedef struct { void *pad[3]; s32 (*get)(void *, s128, Matrix *); } Vtable;
typedef struct { s32 *state; Vtable **object; } Owner;

extern s128 D_0071C950;
s32 func_00383324(void);
void func_00441F40(void *);
void func_00382E6C(Owner *, Matrix *);
Matrix *func_00359F44(Matrix *, Matrix *);
Matrix *func_00441F70(Matrix *, Matrix *, Matrix *);

s32 func_00382F0C(Owner *owner, Matrix *out)
{
    Matrix m[5];
    s32 *state = owner->state;
    state[1] = 0;
    state[0] = 0;
    s32 result;
    s32 active = func_00383324();
    result = 0;
    if (active) {
        func_00441F40(&m[0]);
        func_00382E6C(owner, &m[0]);
        func_00441F40(&m[1]);
        Vtable **obj = owner->object;
        (*obj)->get(obj, D_0071C950, &m[1]);
        func_00441F40(&m[4]);
        Matrix *src = func_00359F44(&m[4], &m[0]);
        m[3].row[0] = src->row[0];
        m[3].row[1] = src->row[1];
        m[3].row[2] = src->row[2];
        m[3].row[3] = src->row[3];
        func_00441F40(&m[2]);
        func_00441F70(&m[2], &m[1], &m[3]);
        result = 1;
        out->row[0] = m[2].row[0];
        out->row[1] = m[2].row[1];
        out->row[2] = m[2].row[2];
        out->row[3] = m[2].row[3];
    }
    return result;
}

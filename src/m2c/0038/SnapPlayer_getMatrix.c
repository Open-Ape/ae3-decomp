#include "common.h"

/* The four quadword rows and virtual slot are inferred from the matrix calls. */
typedef struct { s128 row[4]; } Matrix;
typedef struct { void *pad[3]; s32 (*get)(void *, s128, Matrix *); } Vtable;
typedef struct { s32 *state; Vtable **object; } Owner;

extern s128 D_0071C950;
s32 snapPlayer_isReady(void);
void Matrix_construct(void *);
void snapPlayer_getPlayerBase(Owner *, Matrix *);
Matrix *Matrix_invert(Matrix *, Matrix *);
Matrix *Matrix_multiply(Matrix *, Matrix *, Matrix *);

/* Gives the movement that brings the player onto the snap place of a platform or range switch; as long as it is asked
 * for, the hold goes on. */
s32 SnapPlayer_getMatrix(Owner *owner, Matrix *out)
{
    Matrix m[5];
    s32 *state = owner->state;
    state[1] = 0;
    state[0] = 0;
    s32 result;
    s32 active = snapPlayer_isReady();
    result = 0;
    if (active) {
        Matrix_construct(&m[0]);
        snapPlayer_getPlayerBase(owner, &m[0]);
        Matrix_construct(&m[1]);
        Vtable **obj = owner->object;
        (*obj)->get(obj, D_0071C950, &m[1]);
        Matrix_construct(&m[4]);
        Matrix *src = Matrix_invert(&m[4], &m[0]);
        m[3].row[0] = src->row[0];
        m[3].row[1] = src->row[1];
        m[3].row[2] = src->row[2];
        m[3].row[3] = src->row[3];
        Matrix_construct(&m[2]);
        Matrix_multiply(&m[2], &m[1], &m[3]);
        result = 1;
        out->row[0] = m[2].row[0];
        out->row[1] = m[2].row[1];
        out->row[2] = m[2].row[2];
        out->row[3] = m[2].row[3];
    }
    return result;
}

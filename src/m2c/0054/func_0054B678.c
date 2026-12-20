#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u128 rows[4]; } Matrix;
/* The state follows a four-row transform and an unaligned four-byte handle. */
typedef struct { u8 bytes[4]; } Handle;
typedef struct { Matrix matrix; Handle handle; s32 state; } Effect;

void func_0015DF6C(void *, Effect *);
void func_00165220(Handle *);
void *func_001652A8(Handle *);
u8 *func_001652F0(Handle *);
Handle *func_0016563C(Handle *, const Name *, Effect *);
u8 func_0026AFD8(void *, Name *, Name *);
void *func_00268AA4(void *);
void func_00441F40(Matrix *);
s32 func_002564AC(void *, Name *, Matrix *);
extern Name D_006FB850;
extern Name D_006FB870;
extern Name D_006FB890;
extern Name D_006FB8B0;
extern Name D_006FB8D0;
extern Name D_006FB8F0;
extern Name D_006FB910;
extern Name D_006FB930;

void func_0054B678(Effect *self, void *obj, s32 state)
{
    Name first, second, key;
    /* matching device: take both name addresses before the state-specific copies. */
    Name *outName = &second;
    Name *namePtr = &key;
    Matrix m;
    Handle h;
    Name copy;
    Handle *slot;

    if (self->state != state) {
        self->state = state;
        if (state == 0) {
            const Name *p = &D_006FB850;
            first = *p;
            *namePtr = D_006FB870;
            *outName = *namePtr;
        } else if (state == 1) {
            const Name *p = &D_006FB890;
            first = *p;
            *namePtr = D_006FB8B0;
            *outName = *namePtr;
        } else {
            const Name *p = &D_006FB8D0;
            first = *p;
            *namePtr = D_006FB8F0;
            *outName = *namePtr;
        }
        slot = &self->handle;
        key = D_006FB910;
        func_0026AFD8(obj, &key, outName);
        func_00165220(slot);
        key = D_006FB930;
        void *model = func_00268AA4(obj);
        func_00441F40(&m);
        func_002564AC(model, &key, &m);
        self->matrix = m;
        copy = first;
        func_0016563C(&h, &copy, self);
        *slot = h;
        func_001652F0(slot)[1] = 1;
        func_0015DF6C(func_001652A8(slot), self);
    }
}

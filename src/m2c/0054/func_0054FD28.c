#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u128 rows[4]; } Matrix;
/* The state follows a four-row transform and a pair of 16-bit handle fields. */
typedef struct { u16 index, generation; } Handle;
typedef struct { Matrix matrix; Handle handle; s32 state; } Effect;

void func_0015DF6C(void *, Effect *);
s32 func_001651E4(Handle *);
void func_00165220(Handle *);
void *func_001652A8(Handle *);
u8 *func_001652F0(Handle *);
Handle *func_0016563C(Handle *, const Name *, Effect *);
s32 func_00277138(void *, Name *, Name *);
Matrix func_00277E6C(void *, const Name *);
extern Name D_00700420;
extern Name D_00700440;
extern Name D_00700460;
extern Name D_00700480;
extern Name D_007004A0;
extern Name D_007004C0;
extern Name D_007004E0;
extern Name D_00700500;

void func_0054FD28(Effect *self, void *obj, s32 state)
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
            const Name *p = &D_00700420;
            first = *p;
            *namePtr = D_00700440;
            *outName = *namePtr;
        } else if (state == 1) {
            const Name *p = &D_00700460;
            first = *p;
            *namePtr = D_00700480;
            *outName = *namePtr;
        } else {
            const Name *p = &D_007004A0;
            first = *p;
            *namePtr = D_007004C0;
            *outName = *namePtr;
        }
        slot = &self->handle;
        key = D_007004E0;
        func_00277138(obj, &key, outName);
        if (func_001651E4(slot))
            func_00165220(slot);
        key = D_00700500;
        m = func_00277E6C(obj, &key);
        self->matrix = m;
        copy = first;
        func_0016563C(&h, &copy, self);
        *slot = h;
        func_001652F0(slot)[1] = 1;
        func_0015DF6C(func_001652A8(slot), self);
    }
}

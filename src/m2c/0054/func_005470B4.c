#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u128 rows[4]; } Matrix;
/* The state follows a four-row transform and a pair of 16-bit handle fields. */
typedef struct { u16 index, generation; } Handle;
typedef struct { Matrix matrix; Handle handle; s32 state; } Effect;

void func_0015DF6C(void *, Effect *);
void func_00165220(Handle *);
void *func_001652A8(Handle *);
u8 *func_001652F0(Handle *);
Handle *func_0016563C(Handle *, const Name *, Effect *);
s32 func_00277138(void *, Name *, Name *);
Matrix func_00277E6C(void *, const Name *);
extern Name D_006FA530;
extern Name D_006FA550;
extern Name D_006FA570;
extern Name D_006FA590;
extern Name D_006FA5B0;
extern Name D_006FA5D0;
extern Name D_006FA5F0;
extern Name D_006FA610;

void func_005470B4(Effect *self, void *obj, s32 state)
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
            const Name *p = &D_006FA530;
            first = *p;
            *namePtr = D_006FA550;
            *outName = *namePtr;
        } else if (state == 1) {
            const Name *p = &D_006FA570;
            first = *p;
            *namePtr = D_006FA590;
            *outName = *namePtr;
        } else {
            const Name *p = &D_006FA5B0;
            first = *p;
            *namePtr = D_006FA5D0;
            *outName = *namePtr;
        }
        slot = &self->handle;
        key = D_006FA5F0;
        func_00277138(obj, &key, outName);
        func_00165220(slot);
        key = D_006FA610;
        m = func_00277E6C(obj, &key);
        self->matrix = m;
        copy = first;
        func_0016563C(&h, &copy, self);
        *slot = h;
        func_001652F0(slot)[1] = 1;
        func_0015DF6C(func_001652A8(slot), self);
    }
}

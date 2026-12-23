/* The lookup key is two quadwords. Each matrix spans four quadwords at a 64-byte stride. */
#include "common.h"
#include "m2c_macros.h"
/* matching device: single packed name comparison on the EE. */
#include "mmi.h"

typedef struct { s128 a, b; } Name;
typedef struct { s128 a, b, c, d; } Matrix;
extern s128 D_0071DE20;
s32 func_00276380(void *, const Name *, s32);
Matrix *func_00275FF8(void *);
s32 func_002764E4(void *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, Matrix *, Matrix *);

s32 TravelDemoManagerEntity_006B7198_getMatrix(void *self, s128 key, Matrix *out) {
    Name name;
    Matrix m;
    s32 result;
    if (EQ128(key, D_0071DE20)) {
        name.a = key;
        name.b = 0;
        s32 index = func_00276380(M2C_FIELD(self, void **, 0x98), &name, 0);
        result = 0;
        if (index >= 0) {
            Matrix *base = func_00275FF8(M2C_FIELD(self, void **, 0x98));
            Matrix *entry = (Matrix *)func_002764E4(M2C_FIELD(self, void **, 0x98)) + index;
            func_00441F40(&m);
            func_00441F70(&m, base, entry);
            *out = m;
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

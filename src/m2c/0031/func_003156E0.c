#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a, b; } Name;
typedef struct { s128 row[4]; } Matrix;

s32 func_00267F8C(void *, void *);
Matrix func_00277E6C(void *, const Name *);
void *func_0027F8CC(s32, const Name *, Matrix *, s32);
void ***func_00281870(void);
s32 func_0028197C(void ***, const s128 *);
Name func_003153E4(s32);
extern const Name D_00707C90;
extern const Name D_00707CB0;

void func_003156E0(void *self)
{
    Matrix matrix;
    Name key;
    void *source = M2C_FIELD(self, void **, 4);
    if (source) {
        void *object;
        key = D_00707C90;
        matrix = func_00277E6C(source, &key);
        object = M2C_FIELD(self, void **, 8);
        if (object) {
            func_00267F8C(object, &matrix);
        } else {
            s32 id;
            key = D_00707CB0;
            id = func_0028197C(func_00281870(), &key.a);
            key = func_003153E4(M2C_FIELD(self, s32 *, 0));
            void *created = func_0027F8CC(id, &key, &matrix, 0);
            M2C_FIELD(self, void **, 8) = created;
            M2C_FIELD(created, s64 *, 0x20) = 8;
        }
    }
}

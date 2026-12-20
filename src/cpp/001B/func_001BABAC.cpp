#include "common.h"

/* The matrix stride is 64 bytes. Each name is copied as two quadwords.
 * EmitterModel and owner fields are inferred from the loads and stores. */
typedef int Words __attribute__((vector_size(16)));
struct Name { Words lo, hi; };
struct Effect { u128 lo, hi; };
struct Matrix { u128 rows[4]; Matrix(); };
struct Handle { s16 index, serial; };
struct EmitterModel {
    u8 pad[0x40];
    u128 position;
};
struct EmitterOwner {
    u8 pad[0x38];
    EmitterModel *model;
};

extern "C" {
extern u8 D_00698E48[];
extern Name D_007353E0;
extern Effect D_006D6350;
Matrix *func_002764E4(EmitterModel *);
s32 func_00276370(EmitterModel *);
Matrix *func_00275FF8(EmitterModel *);
s32 func_0036F508(void *, s32, s32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Handle *func_0016563C(Handle *, Name *, const Matrix *);
void func_001B35E4(Effect *, u128, f32);

void func_001BABAC(s32 arg0, s32 arg1, EmitterOwner *self)
{
    EmitterModel *model = self->model;
    Matrix *matrices = func_002764E4(model);
    s32 count = func_00276370(model);
    Handle result;
    Name name = D_007353E0;
    Matrix *base = func_00275FF8(model);
    Matrix *chosen = matrices + func_0036F508(D_00698E48, 0, count);
    Matrix matrix;
    func_00441F70(&matrix, base, chosen);
    func_0016563C(&result, &name, &matrix);

    f32 scale = 1.0f;
    u128 pos = self->model->position;
    Effect effect = D_006D6350;
    func_001B35E4(&effect, pos, scale);
}
}

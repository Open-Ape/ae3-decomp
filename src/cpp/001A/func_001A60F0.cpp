#include "common.h"

/* The matrix stride is 64 bytes. Each name is copied as two quadwords.
 * EffectModel and owner fields are inferred from the loads and stores. */
typedef int Words __attribute__((vector_size(16)));
struct Name { Words lo, hi; };
struct Matrix { u128 rows[4]; Matrix(); };
struct Handle { s16 index, serial; };
struct EffectModel {
    u8 pad[0x40];
    u128 position;
    u8 pad50[0xA2 - 0x50];
    u8 active;
    s32 state;
};
struct EffectOwner {
    u8 pad[0x1C];
    EffectModel *model;
    u8 pad20[0x3AC - 0x20];
    s32 flag;
    u8 pad3B0[0x24];
    u8 active;
};

extern "C" {
extern u8 D_00698E48[];
extern Name D_007340D0;
extern Name D_006D39B0;
Matrix *func_002764E4(EffectModel *);
s32 func_00276370(EffectModel *);
Matrix *func_00275FF8(EffectModel *);
s32 func_0036F508(void *, s32, s32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Handle *func_0016563C(Handle *, Name *, const Matrix *);
void func_001A5940(Name *, u128, f32);
void func_0027651C(EffectModel *, s32);

void func_001A60F0(s32 arg0, s32 arg1, EffectOwner *self)
{
    EffectModel *model = self->model;
    Matrix *matrices = func_002764E4(model);
    s32 count = func_00276370(model);
    Handle result;
    Name name = D_007340D0;
    Matrix *base = func_00275FF8(model);
    Matrix *chosen = matrices + func_0036F508(D_00698E48, 0, count);
    Matrix matrix;
    func_00441F70(&matrix, base, chosen);
    func_0016563C(&result, &name, &matrix);

    if (!self->flag) {
        f32 scale = 1.0f;
        u128 pos = self->model->position;
        Name effect = D_006D39B0;
        func_001A5940(&effect, pos, scale);
        func_0027651C(model, 0);
        model->state = 0;
        model->active = 0;
        self->active = 0;
    }
}
}

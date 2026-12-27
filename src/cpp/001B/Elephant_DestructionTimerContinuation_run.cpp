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
extern u8 gameRandom[];
extern Name D_007353E0;
extern Effect D_006D6350;
Matrix *Puppet_getNodeMatrices(EmitterModel *);
s32 Puppet_getNodeCount(EmitterModel *);
Matrix *Puppet_getMatrix(EmitterModel *);
s32 Random_int(void *, s32, s32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Handle *effects_playWithMatrix(Handle *, Name *, const Matrix *);
void elephant_playSound(Effect *, u128, f32);

/* Every 0.2 seconds during the breakdown, plays an explosion at a random joint and the break sound at the elephant's
 * position. */
void Elephant_DestructionTimerContinuation_run(s32 arg0, s32 arg1, EmitterOwner *self)
{
    EmitterModel *model = self->model;
    Matrix *matrices = Puppet_getNodeMatrices(model);
    s32 count = Puppet_getNodeCount(model);
    Handle result;
    Name name = D_007353E0;
    Matrix *base = Puppet_getMatrix(model);
    Matrix *chosen = matrices + Random_int(gameRandom, 0, count);
    Matrix matrix;
    Matrix_multiply(&matrix, base, chosen);
    effects_playWithMatrix(&result, &name, &matrix);

    f32 scale = 1.0f;
    u128 pos = self->model->position;
    Effect effect = D_006D6350;
    elephant_playSound(&effect, pos, scale);
}
}

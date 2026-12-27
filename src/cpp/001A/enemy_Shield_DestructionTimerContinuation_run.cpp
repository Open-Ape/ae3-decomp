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
extern u8 gameRandom[];
extern Name D_007340D0;
extern Name D_006D39B0;
Matrix *Puppet_getNodeMatrices(EffectModel *);
s32 Puppet_getNodeCount(EffectModel *);
Matrix *Puppet_getMatrix(EffectModel *);
s32 Random_int(void *, s32, s32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Handle *effects_playWithMatrix(Handle *, Name *, const Matrix *);
void shi_shield_playSound(Name *, u128, f32);
void Puppet_show(EffectModel *, s32);

/* Plays a break effect at a random node and, once no timer repeats remain, sounds the explosion, hides the puppet and
 * disables the shield. */
void enemy_Shield_DestructionTimerContinuation_run(s32 arg0, s32 arg1, EffectOwner *self)
{
    EffectModel *model = self->model;
    Matrix *matrices = Puppet_getNodeMatrices(model);
    s32 count = Puppet_getNodeCount(model);
    Handle result;
    Name name = D_007340D0;
    Matrix *base = Puppet_getMatrix(model);
    Matrix *chosen = matrices + Random_int(gameRandom, 0, count);
    Matrix matrix;
    Matrix_multiply(&matrix, base, chosen);
    effects_playWithMatrix(&result, &name, &matrix);

    if (!self->flag) {
        f32 scale = 1.0f;
        u128 pos = self->model->position;
        Name effect = D_006D39B0;
        shi_shield_playSound(&effect, pos, scale);
        Puppet_show(model, 0);
        model->state = 0;
        model->active = 0;
        self->active = 0;
    }
}
}

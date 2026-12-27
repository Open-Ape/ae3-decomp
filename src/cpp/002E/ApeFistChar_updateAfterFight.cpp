/* Update the attached model: play at the given speed (and queue its named motion) while the timer runs,
 * otherwise stop; then step the model. */
#include "common.h"

struct Name {
    u128 a, b;
};

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Model {
    u8 pad0[0xF0];
    u8 playing;
};

struct Self {
    u8 pad0[0x240];
    f32 timer;
    u8 pad244[0xC];
    Model *model;
    u8 pad254[0x298 - 0x254];
    u8 queue[4];
};

extern "C" {
extern const Name D_00701DB0;
void Puppet_setRate(Model *m, s32 a, f32 speed);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void *EffectHandle_placement(void *q);
void EffectPlacement_setMatrix(void *q, const Matrix_00277E6C &m);
void Puppet_preDraw(Model *m);
void Puppet_draw(Model *m);
void Puppet_update(Model *m);
void Puppet_updateSimulations(Model *m);
void ApeFistChar_updateAfterFight(Self *self, f32 speed);
}

void ApeFistChar_updateAfterFight(Self *self, f32 speed)
{
    if (self->timer > 0.0f) {
        Puppet_setRate(self->model, 0, speed);
        Model *md = self->model;
        md->playing = 1;
        Matrix_00277E6C m = Puppet_markMatrixByName(md, Name(D_00701DB0));
        EffectPlacement_setMatrix(EffectHandle_placement(self->queue), m);
    } else {
        Puppet_setRate(self->model, 0, 0.0f);
        self->model->playing = 0;
    }
    Puppet_preDraw(self->model);
    Puppet_draw(self->model);
    Puppet_update(self->model);
    Puppet_updateSimulations(self->model);
}

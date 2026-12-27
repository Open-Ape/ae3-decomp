#include "game/entity/MGSHostageEntity.h"

struct Name {
    u128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

extern Name D_006FA630;
extern "C" {
void Puppet_preDraw(void *) throw();
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void *EffectHandle_placement(void *) throw();
void EffectPlacement_setMatrix(void *, const Matrix_00277E6C &) throw();
}

extern "C" void MGSHostageEntity_preDraw(MGSHostageEntity *self)
{
    Puppet_preDraw(self->model);
    *(Matrix_00277E6C *)self->effect.matrix = Puppet_markMatrixByName(self->model, Name(D_006FA630));
    EffectPlacement_setMatrix(EffectHandle_placement(&self->effect.id), *(Matrix_00277E6C *)self->effect.matrix);
}

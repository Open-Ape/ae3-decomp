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
void func_00278014(void *) throw();
Matrix_00277E6C func_00277E6C(void *, const Name &);
void *func_001652A8(void *) throw();
void func_0015DF6C(void *, const Matrix_00277E6C &) throw();
}

extern "C" void MGSHostageEntity_preDraw(MGSHostageEntity *self)
{
    func_00278014(self->model);
    *(Matrix_00277E6C *)self->effect.matrix = func_00277E6C(self->model, Name(D_006FA630));
    func_0015DF6C(func_001652A8(&self->effect.id), *(Matrix_00277E6C *)self->effect.matrix);
}

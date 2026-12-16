#include "common.h"

struct Name {
    u128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Obj_00547328 {
    u8 pad0[0x60];
    Matrix_00277E6C m60;
    u8 handleA0[0x74];
    void *model;
};

extern Name D_006FA630;
extern "C" {
void func_00278014(void *) throw();
Matrix_00277E6C func_00277E6C(void *, const Name &);
void *func_001652A8(void *) throw();
void func_0015DF6C(void *, const Matrix_00277E6C &) throw();
}

extern "C" void func_00547328(Obj_00547328 *self)
{
    func_00278014(self->model);
    self->m60 = func_00277E6C(self->model, Name(D_006FA630));
    func_0015DF6C(func_001652A8(self->handleA0), self->m60);
}

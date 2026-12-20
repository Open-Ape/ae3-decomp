#include "common.h"

/* Inferred from the by-value matrix copy and the allocation of four rows. */
typedef int Words __attribute__((vector_size(16)));
struct Matrix { Words rows[4]; Matrix() throw(); };
struct Part {
    u8 pad[0x24];
    Matrix *matrix;
    u8 pad28[0x10];
    bool active;
};
struct PartOwner {
    u8 pad[0x10];
    Part part;
};

extern "C" {
extern char D_006B9BA0[];
void func_0010D13C(Part *, void *, const char *, s32, s32);
void func_0010D1AC(Part *, void *);
void func_0010CEF4(Part *, s32);

void func_0010AF28(PartOwner *self, void *arg, void *data, Matrix matrix)
{
    Part *p = &self->part;
    func_0010D13C(p, arg, D_006B9BA0, 8, 1);
    func_0010D1AC(p, data);
    func_0010CEF4(p, 1);
    Matrix copy = matrix;
    self->part.active = true;
    if (!self->part.matrix)
        self->part.matrix = new Matrix;
    *p->matrix = copy;
}
}

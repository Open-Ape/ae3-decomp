#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};
struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Model { u8 pad[0x18]; void *node; };
struct Actor {
    u8 pad[0xE4];
    Model *model;
    u8 gap[0x22C - 0xE8];
    void *item;
    void *ref;
};
struct Self { s32 field; Actor *actor; };
extern "C" {
extern Name D_006CF980;
extern char D_006CF9A0[];
void *EntityHandle_assign(void *, void *) throw();
Name Octaword_fromText(const char *) throw();
Matrix_00277E6C func_00277E6C(void *, const Name &);
void *func_0027F8CC(void *, const Name &, s128 *, int) throw();
void **func_0023F4A0() throw();
void func_0023F6C4(void **, const Name &, void *) throw();
}

extern "C" void func_004B2128(Self *self, void *arg)
{
    EntityHandle_assign(&self->actor->ref, arg);
    Model *model = self->actor->model;
    Name name = Octaword_fromText(D_006CF9A0);
    Actor *actor = self->actor;
    Matrix_00277E6C matrix = func_00277E6C(model, Name(D_006CF980));
    actor->item = func_0027F8CC(model->node, name, matrix.r, 0);
    func_0023F6C4(func_0023F4A0(), name, self->actor->item);
}

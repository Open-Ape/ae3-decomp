#include "common.h"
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
void *func_0020B3F4(void *, void *) throw();
Name func_0035AB88(const char *) throw();
s128 *func_00277E6C(s128 *, Model *, Name) throw();
void *func_0027F8CC(void *, const Name &, s128 *, int) throw();
void **func_0023F4A0() throw();
void func_0023F6C4(void **, const Name &, void *) throw();
}

extern "C" void func_004B2128(Self *self, void *arg)
{
    func_0020B3F4(&self->actor->ref, arg);
    Model *model = self->actor->model;
    Name name = func_0035AB88(D_006CF9A0);
    Actor *actor = self->actor;
    s128 matrix[4];
    func_00277E6C(matrix, model, D_006CF980);
    actor->item = func_0027F8CC(model->node, name, matrix, 0);
    func_0023F6C4(func_0023F4A0(), name, self->actor->item);
}

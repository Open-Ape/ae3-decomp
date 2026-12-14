#include "common.h"

struct Node {
    u8 data[0x28];
};

struct Owner {
    u8 pad[0x14];
    Node *node;
};

extern "C" {
extern const char D_00714638[];
void *_Znwj(unsigned int) throw();
void func_0036B1CC(void *arg0) throw();
Node *func_001EF4CC(Owner *self, Node *n) throw();
s32 func_003704E8(s32 a0) throw();
void func_001EF664(void *self, const char *str) throw();
}

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

extern "C" void func_005B6B70(Owner *self)
{
    Scope scope;
    Node *node = (Node *)_Znwj(sizeof(Node));

    func_0036B1CC(node);
    self->node = func_001EF4CC(self, node);
    func_001EF664((void *)func_003704E8((s32)self->node), D_00714638);
}

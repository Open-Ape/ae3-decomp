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
void SoundTester_construct(void *arg0) throw();
Node *CTask_AddTask(Owner *self, Node *n) throw();
s32 SHandle_h2p(s32 a0) throw();
void CTask_setName(void *self, const char *str) throw();
}

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

/* Runs before the first update of the sound task: adds the task SoundTester with the tests of the developers below it. */
extern "C" void CSoundTask_begin(Owner *self)
{
    Scope scope;
    Node *node = (Node *)_Znwj(sizeof(Node));

    SoundTester_construct(node);
    self->node = CTask_AddTask(self, node);
    CTask_setName((void *)SHandle_h2p((s32)self->node), D_00714638);
}

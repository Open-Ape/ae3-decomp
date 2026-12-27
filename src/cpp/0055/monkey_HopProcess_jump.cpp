#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct X {
    int unk0;
    void *owner;
    u8 pad[8];
    Obj *task;
    u8 pad2[0xC];
    u128 q;
    int a30;
    int pad34;
    int a38;
};
extern "C" void monkey_JumpProcess_construct(void *, void *, u128, int, int);
extern "C" int monkeyProcess_update(Obj *, int);

/* Second step of a hop: lets the monkey jump to the point, and ends together with the jump. */
extern "C" int monkey_HopProcess_jump(X *self, int arg)
{
    void *owner = self->owner;
    if (self->task == 0) {
        Obj *n = (Obj *)operator new(0x80);
        monkey_JumpProcess_construct(n, owner, self->q, self->a30, self->a38);
        delete self->task;
        self->task = n;
    }
    return monkeyProcess_update(self->task, arg);
}

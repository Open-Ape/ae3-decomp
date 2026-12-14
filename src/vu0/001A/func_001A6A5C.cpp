#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Task {
    virtual void start();
    virtual void update();
    virtual void finish();
};
struct State {
    void *table, *actor;
    Task *task;
};
extern "C" void func_0027655C(void *, u128);

extern "C" int func_001A6A5C(State *self)
{
    if (self->task)
        self->task->finish();
    Vec up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    func_0027655C(self->actor, (u128)up);
    return 1;
}

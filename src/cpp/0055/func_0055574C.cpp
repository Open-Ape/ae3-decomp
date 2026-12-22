#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Owner {
    int fields[2];
    u8 state[16];
    void *target;
};

extern "C" {
extern Name D_00702E50, D_00702E70;
s32 func_0025B980(void *);
s32 func_0020C378(Name, Name);
void *func_00208BF4(s32);
void func_0015A7C0(void *);
void func_0015A8A0(void *);
void func_0015A910(void *);
void func_0015A980(void *);
void func_0015A9F0(void *);
void func_0015A830(void *);

void *func_0055574C(Owner *self)
{
    if (!func_0025B980(self->target))
#ifdef VERSION_SCPS_15096
        return (void *)func_0020C378(D_00702E70, D_00702E50);
#else
        return func_00208BF4(func_0020C378(D_00702E50, D_00702E70));
#endif
    func_0015A7C0(self->state);
    func_0015A8A0(self->state);
    func_0015A910(self->state);
    func_0015A980(self->state);
    func_0015A9F0(self->state);
    func_0015A830(self->state);
    return 0;
}
}

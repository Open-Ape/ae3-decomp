#include "common.h"

struct State {
    s32 w[0x1A];
};

struct Data {
    u8 pad[0x204];
    State saved;
    State current;
};

struct Source {
    virtual Data *Get();
};

extern "C" Source *func_0032161C(void);

extern "C" void func_00321378(void)
{
    Data *d = func_0032161C()->Get();
    d->saved = d->current;
}

#include "common.h"

extern "C" void func_0057FBC8(void *);
inline void *operator new(unsigned int, void *p)  { return p; }

struct Base {
    u8 pad[0x2C0];
    Base() { func_0057FBC8(this); }
};
struct Entry {
    u8 storage[16];
    Entry() {}
};
struct State : Base {
    Entry e[2];
    u8 flag;
    State() { flag = 0; }
};

extern "C" void func_0057FB78(State *self)
{
    new (self) State;
}

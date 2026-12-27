#include "common.h"

extern "C" void CameraTracks_construct(void *);
inline void *operator new(unsigned int, void *p)  { return p; }

struct Base {
    u8 pad[0x2C0];
    Base() { CameraTracks_construct(this); }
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

/* Initializes the camera's tracking state and disables the optional point that would override the target's heading
 * during a turn. */
extern "C" void FollowCamera_construct(State *self)
{
    new (self) State;
}

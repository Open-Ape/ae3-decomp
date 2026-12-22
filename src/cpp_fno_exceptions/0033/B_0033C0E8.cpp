/* Destructor of the base class whose vtable is at 0x006B3328: frees its listener, its controller with the two parts
   that one owns, the object at +0x08 and its state. (placeholder class names; see tools/cpp_dtors.py)
   matching device: -fno-exceptions keeps the address of the parts in a second register across their loop. */
#include "common.h"

void operator delete(void *) throw();

struct Part;
struct State;
struct B_0033C0E8;

extern "C" {
extern void *D_006B3330[];
void func_0033B204(Part *) throw();
void func_0033A1D0(State *) throw();
/* Frees the object at +0x08. */
void func_0033C314(B_0033C0E8 *) throw();
}

struct Part {
    ~Part() { func_0033B204(this); }
};

struct State {
    ~State() { func_0033A1D0(this); }
};

template <class T> struct Owned {
    T *object;
    ~Owned() { delete object; }
};

struct Parts {
    Part *item[2];
    /* matching device: always_inline; the compiler otherwise emits this as a separate function. */
    __attribute__((always_inline)) ~Parts()
    {
        for (u32 left = 2; left != 0; --left) {
            u32 i = left - 1;
            if (item[i]) {
                delete item[i];
                item[i] = 0;
            }
        }
    }
};

struct Controller {
    u8 pad00[0x20];
    Parts parts;
};

struct Listener {
    void *vtable;
    B_0033C0E8 *owner;
};

struct B_0033C0E8 {
    void **vtable;
    Owned<State> state;
    void *object08;
    Controller *controller;
    Listener *listener;
    ~B_0033C0E8();
};

B_0033C0E8::~B_0033C0E8()
{
    vtable = D_006B3330;
    delete listener;
    delete controller;
    func_0033C314(this);
}

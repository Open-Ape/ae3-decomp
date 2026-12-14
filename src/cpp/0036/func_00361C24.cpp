// Constructor: reports to the (empty) debug print func_00370560, then keeps its owner and its packed name.
// Retail keeps both constructor copies: the base-object one (C2) at 0x00361C24 and the complete-object one (C1)
// at 0x00361C88. The name is passed by value (the callee makes the stack copy).
#include "common.h"
struct Name {
    u128 a, b;
};
extern "C" void func_00370560(void *, const char *);
struct B_00361C24 {
    Name name;
    u8 pad20[0x34];
    void *owner;
    B_00361C24(void *o, Name n);
};

B_00361C24::B_00361C24(void *o, Name n)
{
    owner = 0;
    func_00370560(o, "");
    owner = o;
    name = n;
}

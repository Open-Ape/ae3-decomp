// Destructor of an object that starts with two 24-byte handles: shuts the object down, then destroys the handles
// in reverse order. Retail keeps both destructor copies: the base-object one (D2) at 0x001ACAA0 and the
// complete-object one (D1) at 0x001ACAEC.
#include "common.h"

struct Handle_001ACAA0;
struct B_001ACAA0;
extern "C" {
void func_001ACB4C(B_001ACAA0 *) throw();
void func_0031986C(Handle_001ACAA0 *) throw();
}

struct Handle_001ACAA0 {
    u8 pad[0x18];
    ~Handle_001ACAA0() { func_0031986C(this); }
};

struct B_001ACAA0 {
    Handle_001ACAA0 handles[2];
    ~B_001ACAA0();
};

B_001ACAA0::~B_001ACAA0()
{
    func_001ACB4C(this);
}

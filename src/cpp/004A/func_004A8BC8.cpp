#include "common.h"

/* Virtual slot 5 of the class with vtable D_006A7B38: forwards to the member at 0x70 with this as its
   base at 0x60. */
struct Base_006A7B38 { u8 bytes[16]; };
struct Data_006A7B38 { u8 bytes[16]; };
extern "C" void func_001AF27C(Data_006A7B38 *, Base_006A7B38 *, void *, int, int, const u128 &);

struct C_006A7B38_Head { u8 pad[0x60]; };
struct C_006A7B38_State : C_006A7B38_Head, Base_006A7B38 { Data_006A7B38 data; };
struct C_006A7B38 : C_006A7B38_State {
    void vf5(void *ctx, int a, int b, u128 value);
};

void C_006A7B38::vf5(void *ctx, int a, int b, u128 value)
{
    Base_006A7B38 *base = this;
    func_001AF27C(&data, base, ctx, a, b, value);
}
